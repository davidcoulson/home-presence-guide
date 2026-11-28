[Guide](../README.md) › Calibrate

# 10. Calibrate and check it's right

**In one line:** walk around with your phone, see where the map puts you, and let Sextant correct the difference.

Expect this to take a while. Getting a big house reliable took months of odd cases. A cat seemed to jump from the basement to a bedroom in one go, for example.

## You'll need

- Your phone, and a tag if you have pets.
- An iBeacon on every ESPHome listener, so the listeners can hear each other. Calibration is built on those listener-to-listener distances. Sextant's install page has the few lines to add.
- Time to walk the house.

## Steps

1. **Walk each room** and watch the map. Note where it's wrong.
2. **Run calibration** in Sextant. It uses the listeners hearing each other to correct for walls and placement.
3. **Fix the worst rooms with hardware.** A room that's always mixed up usually needs another listener, not more tuning.
4. **Check it over a few days.** Sextant can show how often someone appears to jump between rooms. Fewer jumps means it's working.

> TODO (David): the corner cases worth warning beginners about (the teleporting cat, floors that bleed through).

## Questions people asked

No one asked about this step yet.

## Want the details?

- [Sextant: calibration](https://github.com/davidcoulson/sextant/blob/main/docs/calibration.md)
- [Sextant: tuning](https://github.com/davidcoulson/sextant/blob/main/docs/tuning.md)
- [Sextant: advice from the map](https://github.com/davidcoulson/sextant/blob/main/docs/advice.md)
