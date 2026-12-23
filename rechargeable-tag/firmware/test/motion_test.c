/* Runs on a computer: gcc -Wall -Wextra -Werror test/motion_test.c -o /tmp/motion_test && /tmp/motion_test */
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "../src/motion.h"

int main(void)
{
	struct motion m = {0};
	int64_t t = 0;

	/* Lying still is "still" from the first sample, with nothing in the peak. */
	for (; t < 5000; t += 80) {
		motion_add(&m, 0.004f, t);
		assert(motion_slot(&m, t) == SLOT_STILL && motion_peak(&m) == 0);
	}
	/* Under the threshold it stays still, but the peak shows what was felt. */
	motion_add(&m, 0.090f, t);
	assert(motion_slot(&m, t) == SLOT_STILL && motion_peak(&m) == 11);

	/* A step says moving on that very sample, and until 20 s after the last one. */
	int64_t step = t += 80;
	motion_add(&m, 0.200f, t);
	assert(motion_slot(&m, t) == SLOT_MOVING && motion_peak(&m) == 25);
	for (t += 80; t < step + QUIET_MS; t += 80) {
		motion_add(&m, 0, t);
		assert(motion_slot(&m, t) == SLOT_MOVING);
		assert(motion_peak(&m) == 25 || t >= step + (PEAK_SECONDS - 1) * 1000);
	}
	motion_add(&m, 0, t);
	assert(motion_slot(&m, t) == SLOT_STILL && motion_peak(&m) == 0);

	/* One jump in a long walk is fast for 20 s, then plain moving again. */
	int64_t jump = t += 80;
	motion_add(&m, 5.0f, t);
	assert(motion_slot(&m, t) == SLOT_FAST && motion_peak(&m) == 255);
	for (t += 80; t < jump + 60000; t += 80) {
		motion_add(&m, 0.200f, t);
		assert(motion_slot(&m, t) == (t < jump + QUIET_MS ? SLOT_FAST : SLOT_MOVING));
	}
	assert(motion_peak(&m) == 25);

	/* A long gap (the sensor stopped answering) leaves no old peak behind. */
	motion_add(&m, 0, t += 3600000);
	assert(motion_slot(&m, t) == SLOT_STILL && motion_peak(&m) == 0);
	puts("motion: ok");
	return 0;
}
