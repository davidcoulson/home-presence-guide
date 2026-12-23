/* Pet tag: one iBeacon from a fixed address that always says how the tag is moving.
 * Minor = battery percent (high byte), motion state (low byte: 1 still, 2 moving, 3 fast;
 * 0 only while the motion sensor doesn't answer). The last byte, normally the power at 1 m,
 * is the strongest movement of the last 10 s in steps of 8 mg.
 * It sends more often while moving.
 */
#include <math.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/sys/util.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/drivers/regulator.h>
#include <zephyr/bluetooth/bluetooth.h>
#include "motion.h"

/* LSM6DS3TR-C registers */
#define WHO_AM_I  0x0F
#define CTRL1_XL  0x10
#define CTRL3_C   0x12
#define CTRL6_C   0x15
#define OUTX_L_A  0x28
#define G_PER_LSB 0.000122f /* at +-4 g */

#define SAMPLE_MS          80      /* the sensor gives a new value every 80 ms */
#define BATTERY_MS         (3 * 3600 * 1000) /* read the battery every 3 hours */
#define IMU_RETRY_MS       (5 * 60 * 1000)   /* if the IMU didn't answer, try again every 5 minutes */

/* Advertising intervals. Trackers here decide every 3-4 s and miss most packets: stay under 2 s. */
#ifndef STILL_ADV_MS
#define STILL_ADV_MS       400 /* about 1000 suits keys or a bag */
#endif
#ifndef MOVING_ADV_MS
#define MOVING_ADV_MS      200
#endif

static const struct i2c_dt_spec imu = I2C_DT_SPEC_GET(DT_ALIAS(imu0));
static const struct adc_dt_spec vbat = ADC_DT_SPEC_GET(DT_PATH(zephyr_user));
static const struct device *vbat_sw = DEVICE_DT_GET(DT_NODELABEL(vbat_pwr));

/* iBeacon payload: Apple id, type, length, UUID, major, minor, movement peak */
static uint8_t beacon[25] = {
	0x4c, 0x00, 0x02, 0x15,
	/* UUID: made up; any value works, trackers that match on address ignore it */
	0xca, 0x77, 0xa6, 0x00, 0x54, 0x15, 0x4c, 0x15,
	0x90, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
	0x2a, 0x12, /* major: 10770 */
	0x00, 0x00, /* minor: battery percent, motion state */
	0x00,       /* movement peak, 8 mg a step */
};
#define BATTERY 22
#define SLOT    23
#define PEAK    24

static const struct bt_data ad[] = {
	BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR),
	BT_DATA(BT_DATA_MANUFACTURER_DATA, beacon, sizeof(beacon)),
};

/* 0.625 ms units. USE_IDENTITY keeps the address fixed, which is what trackers match on. */
#define ADV_PARAM(ms) BT_LE_ADV_PARAM(BT_LE_ADV_OPT_USE_IDENTITY, (ms) * 8 / 5, (ms) * 8 / 5, NULL)

static struct bt_le_ext_adv *adv;

/* Put `beacon` on air; the controller keeps its own copy. A new interval needs a stop and start. */
static int send(bool new_interval)
{
	const struct bt_le_adv_param *param =
		beacon[SLOT] > SLOT_STILL ? ADV_PARAM(MOVING_ADV_MS) : ADV_PARAM(STILL_ADV_MS);
	int err = 0;

	if (new_interval) {
		err = bt_le_ext_adv_stop(adv);
		err = err ? err : bt_le_ext_adv_update_param(adv, param);
	}
	err = err ? err : bt_le_ext_adv_set_data(adv, ad, ARRAY_SIZE(ad), NULL, 0);
	if (new_interval) {
		/* Also after a failure: the old beacon is better than none. */
		int started = bt_le_ext_adv_start(adv, BT_LE_EXT_ADV_START_DEFAULT);

		err = err ? err : started;
	}
	return err;
}

static bool imu_init(void)
{
	uint8_t id = 0;

	return device_is_ready(imu.bus) &&
	       i2c_reg_read_byte_dt(&imu, WHO_AM_I, &id) == 0 && id == 0x6a &&
	       i2c_reg_write_byte_dt(&imu, CTRL3_C, 0x44) == 0 && /* never mix two samples in one read */
	       i2c_reg_write_byte_dt(&imu, CTRL6_C, 0x10) == 0 && /* accelerometer low-power mode */
	       i2c_reg_write_byte_dt(&imu, CTRL1_XL, 0x18) == 0;  /* 12.5 Hz, +-4 g; gyro stays off */
}

/* Movement since the previous sample, in g: the size of the change in the acceleration
 * vector. Steady gravity cancels out whichever way the tag hangs. -1 if the IMU didn't answer.
 */
static float movement_g(void)
{
	static float last[3];
	static bool have_last;
	uint8_t raw[6];
	float sum = 0;

	if (i2c_burst_read_dt(&imu, OUTX_L_A, raw, sizeof(raw))) {
		have_last = false;
		return -1;
	}
	for (int i = 0; i < 3; i++) {
		float a = (int16_t)sys_get_le16(&raw[2 * i]) * G_PER_LSB;
		float d = a - last[i];

		last[i] = a;
		sum += d * d;
	}
	if (!have_last) {
		have_last = true;
		return 0;
	}
	return sqrtf(sum);
}

/* Battery voltage in mV, or -1. The sense divider is only powered while reading. */
static int battery_mv(void)
{
	int16_t raw = 0;
	int32_t mv;
	struct adc_sequence seq = { .buffer = &raw, .buffer_size = sizeof(raw) };

	adc_sequence_init_dt(&vbat, &seq);
	if (regulator_enable(vbat_sw)) {
		return -1;
	}
	k_msleep(10);
	int err = adc_read_dt(&vbat, &seq);

	regulator_disable(vbat_sw);
	mv = raw;
	if (err || adc_raw_to_millivolts_dt(&vbat, &mv)) {
		return -1;
	}
	return mv * 2; /* board divides the battery voltage by two */
}

int main(void)
{
	bt_addr_le_t addr;
	size_t count = 1;
	char mac[BT_ADDR_LE_STR_LEN];
	uint8_t on_air[sizeof(beacon)];
	struct motion motion = {0};
	int64_t battery_at = 0, imu_at = 0;     /* when to read or try next */
	bool imu_ok = false;

	k_msleep(50); /* IMU boots after its power switch turns on */
	adc_channel_setup_dt(&vbat);

	if (bt_enable(NULL) ||
	    bt_le_ext_adv_create(ADV_PARAM(STILL_ADV_MS), NULL, &adv) ||
	    bt_le_ext_adv_set_data(adv, ad, ARRAY_SIZE(ad), NULL, 0) ||
	    bt_le_ext_adv_start(adv, BT_LE_EXT_ADV_START_DEFAULT)) {
		printk("BLE: failed to start advertising\n");
		return 0;
	}
	memcpy(on_air, beacon, sizeof(beacon));
	bt_id_get(&addr, &count);
	bt_addr_le_to_str(&addr, mac, sizeof(mac));
	printk("BLE: advertising as %s\n", mac);

	for (;; k_msleep(SAMPLE_MS)) { /* the kernel sleeps the CPU here */
		int64_t now = k_uptime_get();

		if (now >= battery_at) {
			int mv = battery_mv();

			if (mv >= 0) { /* a failed read keeps the last percent, not 0% */
				/* shortcut: straight line 3.3 V = 0%, 4.2 V = 100%; use a LiPo curve if it reads oddly */
				beacon[BATTERY] = CLAMP((mv - 3300) * 100 / 900, 0, 100);
			}
			printk("battery %d mV, %u%%\n", mv, beacon[BATTERY]);
			battery_at = now + BATTERY_MS;
		}

		if (!imu_ok && now >= imu_at) {
			imu_ok = imu_init();
			imu_at = now + IMU_RETRY_MS;
			k_msleep(2 * SAMPLE_MS); /* its first values are zeros, which would read as a jump */
			printk("IMU: %s\n", imu_ok ? "ok" : "no answer, advertising without a motion state");
		}
		if (imu_ok) {
			float g = movement_g();

			if (g < 0) {
				imu_ok = false; /* never call a dead sensor "still" */
			} else {
				motion_add(&motion, g, now);
			}
		}
		beacon[SLOT] = imu_ok ? motion_slot(&motion, now) : SLOT_NONE;
		beacon[PEAK] = imu_ok ? motion_peak(&motion) : 0;

		/* A failed update leaves on_air as it was, so the next sample tries again. */
		if (memcmp(on_air, beacon, sizeof(beacon)) != 0) {
			bool new_state = beacon[SLOT] != on_air[SLOT];
			bool new_interval = (beacon[SLOT] > SLOT_STILL) != (on_air[SLOT] > SLOT_STILL);

			if (send(new_interval) == 0) {
				memcpy(on_air, beacon, sizeof(beacon));
				if (new_state) {
					printk("state %u (battery %u%%, peak %u mg)\n",
					       beacon[SLOT], beacon[BATTERY], beacon[PEAK] * 8);
				}
			}
		}
	}
}
