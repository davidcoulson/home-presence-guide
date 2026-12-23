/* Pet tag: two iBeacons from one address. The resting beacon is always on air with
 * activity level 0. After movement a second beacon joins it for 20 s with level 1 or 2.
 * Minor = battery percent (high byte), activity level (low byte).
 */
#include <math.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/sys/util.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/drivers/regulator.h>
#include <zephyr/bluetooth/bluetooth.h>

/* LSM6DS3TR-C registers */
#define WHO_AM_I  0x0F
#define CTRL1_XL  0x10
#define CTRL3_C   0x12
#define CTRL6_C   0x15
#define OUTX_L_A  0x28
#define G_PER_LSB 0.000122f /* at +-4 g */

#define SAMPLES_PER_WINDOW 6   /* x 80 ms = about half a second */
#define MOVE_MS            20000 /* the movement beacon stays on air this long after the last movement */
#define BATTERY_WINDOWS    22500 /* read the battery about every 3 hours */
#define IMU_RETRY_WINDOWS  600   /* if the IMU didn't answer, try again about every 5 minutes */

static const struct i2c_dt_spec imu = I2C_DT_SPEC_GET(DT_ALIAS(imu0));
static const struct adc_dt_spec vbat = ADC_DT_SPEC_GET(DT_PATH(zephyr_user));
static const struct device *vbat_sw = DEVICE_DT_GET(DT_NODELABEL(vbat_pwr));

/* iBeacon payload: Apple id, type, length, UUID, major, minor, power at 1 m */
static uint8_t beacon[25] = {
	0x4c, 0x00, 0x02, 0x15,
	/* UUID: made up; any value works, trackers that match on address ignore it */
	0xca, 0x77, 0xa6, 0x00, 0x54, 0x15, 0x4c, 0x15,
	0x90, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
	0x2a, 0x12, /* major: 10770 */
	0x00, 0x00, /* minor: battery percent, activity level; filled in by send() */
	0xc5,
};
#define MINOR_MSB 22
#define MINOR_LSB 23

static const struct bt_data ad[] = {
	BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR),
	BT_DATA(BT_DATA_MANUFACTURER_DATA, beacon, sizeof(beacon)),
};

/* Load one beacon with its minor. The controller keeps its own copy of the payload. */
static int send(struct bt_le_ext_adv *adv, uint8_t pct, uint8_t level)
{
	beacon[MINOR_MSB] = pct;
	beacon[MINOR_LSB] = level;
	return bt_le_ext_adv_set_data(adv, ad, ARRAY_SIZE(ad), NULL, 0);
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
 * vector. Steady gravity cancels out whichever way the tag hangs.
 */
static float movement_g(void)
{
	static float last[3];
	static bool have_last;
	uint8_t raw[6];
	float sum = 0;

	if (i2c_burst_read_dt(&imu, OUTX_L_A, raw, sizeof(raw))) {
		have_last = false;
		return 0;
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
	/* 800 x 0.625 ms = 500 ms advertising interval for both beacons.
	 * USE_IDENTITY keeps the address fixed, which is what trackers match on.
	 */
	const struct bt_le_adv_param *param =
		BT_LE_ADV_PARAM(BT_LE_ADV_OPT_USE_IDENTITY, 800, 800, NULL);
	struct bt_le_ext_adv *rest, *move;
	bt_addr_le_t addr;
	size_t count = 1;
	char mac[BT_ADDR_LE_STR_LEN];
	uint8_t pct = 0;
	uint8_t rest_pct = 0;                   /* what the resting beacon carries */
	uint8_t move_pct = 0, move_level = 0;   /* what the movement beacon carries */
	uint8_t burst = 0;                      /* highest level in the current burst; 0 = resting */
	int64_t burst_end = 0;
	bool moving = false;                    /* movement beacon on air */
	bool imu_ok;

	k_msleep(50); /* IMU boots after its power switch turns on */
	imu_ok = imu_init();
	printk("IMU: %s\n", imu_ok ? "ok" : "no answer, advertising without activity levels");
	adc_channel_setup_dt(&vbat);

	if (bt_enable(NULL) ||
	    bt_le_ext_adv_create(param, NULL, &rest) ||
	    bt_le_ext_adv_create(param, NULL, &move) ||
	    send(rest, 0, 0) ||
	    bt_le_ext_adv_start(rest, BT_LE_EXT_ADV_START_DEFAULT)) {
		printk("BLE: failed to start advertising\n");
		return 0;
	}
	bt_id_get(&addr, &count);
	bt_addr_le_to_str(&addr, mac, sizeof(mac));
	printk("BLE: advertising as %s\n", mac);

	for (uint32_t n = 0;; n++) {
		float peak = 0;

		if (n % BATTERY_WINDOWS == 0) {
			int mv = battery_mv();

			if (mv >= 0) { /* a failed read keeps the last percent, not 0% */
				/* shortcut: straight line 3.3 V = 0%, 4.2 V = 100%; use a LiPo curve if it reads oddly */
				pct = CLAMP((mv - 3300) * 100 / 900, 0, 100);
			}
			printk("battery %d mV, %u%%\n", mv, pct);
		}
		if (!imu_ok && n % IMU_RETRY_WINDOWS == 0) {
			imu_ok = imu_init();
		}

		for (int i = 0; i < SAMPLES_PER_WINDOW; i++) {
			if (imu_ok) {
				peak = MAX(peak, movement_g());
			}
			k_msleep(80); /* the kernel sleeps the CPU here */
		}

		/* Holy-IoT levels: 0 below 168 mg (5 x 33.6), 1 below 1680 mg (5 x 336), else 2 */
		uint8_t now = peak < 0.168f ? 0 : peak < 1.68f ? 1 : 2;

		if (now > 0) {
			burst = MAX(burst, now);
			burst_end = k_uptime_get() + MOVE_MS;
		} else if (burst && k_uptime_get() >= burst_end) {
			burst = 0;
		}

		/* A failed update leaves the old values in place, so the next window tries again. */
		if (pct != rest_pct && send(rest, pct, 0) == 0) {
			rest_pct = pct;
		}
		if (burst && (burst != move_level || pct != move_pct) && send(move, pct, burst) == 0) {
			move_level = burst;
			move_pct = pct;
		}
		if (burst && !moving && move_level == burst &&
		    bt_le_ext_adv_start(move, BT_LE_EXT_ADV_START_DEFAULT) == 0) {
			moving = true;
			printk("moving: minor %u (battery %u%%, level %u)\n", pct << 8 | burst, pct, burst);
		} else if (!burst && moving && bt_le_ext_adv_stop(move) == 0) {
			moving = false;
			printk("resting\n");
		}
	}
}
