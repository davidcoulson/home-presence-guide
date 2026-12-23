/* What the tag says about movement, from one acceleration change per sample.
 * No hardware in here, so test/motion_test.c can run it on a computer.
 */
#ifndef MOTION_H
#define MOTION_H

#include <stdint.h>
#include <string.h>

/* Retune these after a night on a pet: the peak byte in the beacon shows what it really felt. */
#ifndef MOVE_G
#define MOVE_G  0.100f  /* "moving" from here. A first guess: a cat's soft walk stayed under Holy-IoT's 183 mg */
#endif
#ifndef FAST_G
#define FAST_G  0.732f  /* "fast" from here: Holy-IoT's 2 x 366 mg */
#endif
#ifndef QUIET_MS
#define QUIET_MS 20000  /* a state is repeated this long after it was last felt; most packets are missed */
#endif

#define PEAK_SECONDS 10 /* the peak covers about this long */
#define PEAK_STEP_G  0.008f

enum { SLOT_NONE = 0, SLOT_STILL = 1, SLOT_MOVING = 2, SLOT_FAST = 3 };

struct motion {
	int64_t move_until, fast_until;
	int64_t second;            /* the second peak[] was last written for */
	float peak[PEAK_SECONDS];  /* highest change in each of the last seconds */
};

/* Count one sample: `g` is the movement since the sample before it, `now` is in ms. */
static inline void motion_add(struct motion *m, float g, int64_t now)
{
	int64_t second = now / 1000;

	if (second - m->second >= PEAK_SECONDS) {
		memset(m->peak, 0, sizeof(m->peak));
	} else {
		for (int64_t s = m->second + 1; s <= second; s++) {
			m->peak[s % PEAK_SECONDS] = 0;
		}
	}
	m->second = second;
	if (g > m->peak[second % PEAK_SECONDS]) {
		m->peak[second % PEAK_SECONDS] = g;
	}
	if (g >= MOVE_G) {
		m->move_until = now + QUIET_MS;
	}
	if (g >= FAST_G) {
		m->fast_until = now + QUIET_MS;
	}
}

static inline uint8_t motion_slot(const struct motion *m, int64_t now)
{
	return now < m->fast_until ? SLOT_FAST : now < m->move_until ? SLOT_MOVING : SLOT_STILL;
}

/* The highest movement of the last PEAK_SECONDS, 8 mg a step, at most 255 (about 2 g). */
static inline uint8_t motion_peak(const struct motion *m)
{
	float top = 0;

	for (int i = 0; i < PEAK_SECONDS; i++) {
		top = m->peak[i] > top ? m->peak[i] : top;
	}
	return top >= 255 * PEAK_STEP_G ? 255 : (uint8_t)(top / PEAK_STEP_G);
}

#endif
