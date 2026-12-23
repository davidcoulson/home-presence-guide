[Guide](../README.md) › [Pets and tags](../guide/07-pets-and-tags.md) › Rechargeable tag

# A rechargeable pet tag you build yourself

**In one line:** a small board with a rechargeable battery that does what the Holy-IoT tag does: says "I'm here" twice a second, and says whether your pet is resting or moving.

This is an advanced, optional build. You need to be comfortable building firmware from a command line. If you're not, the [Holy-IoT tag](../guide/07-pets-and-tags.md) works out of the box.

> **Status: early.** It runs on a desk and listeners around the house hear it. It has not been worn by a pet yet. Battery life has not been measured, and there is no case design.

## What it is

- **The board:** a Seeed Studio XIAO nRF54L15 Sense. It's about 21 × 18 mm. It has Bluetooth, a motion sensor, and a charger for a small LiPo battery built in. You charge it over USB-C.
- **What it sends:** an iBeacon, every half second, from an address that never changes. Trackers that match a tag by its address keep following it.
- **Resting or moving:** the motion sensor sets an activity level of 0, 1 or 2, using the same thresholds as the Holy-IoT tag (168 mg and 1680 mg).
- **Battery level:** read when the tag starts and then about every 3 hours, and sent with the activity level.

## You'll need

- A **Seeed Studio XIAO nRF54L15 Sense**. It must be the *Sense* version; the plain one has no motion sensor. The two look alike, and the firmware tells you which one you have (see "Check it works").
- A small single-cell **LiPo battery** with built-in protection, soldered to the battery pads under the board.
- A **case** that a pet can't chew through. A punctured LiPo can catch fire, so don't skip this.
- A computer with the [nRF Connect SDK](https://docs.nordicsemi.com/bundle/ncs-latest/page/nrf/installation.html) v3.2.4 and [pyOCD](https://pyocd.io/).

## What the tag sends

| Field | Value |
|-------|-------|
| UUID | `CA77A600-5415-4C15-9000-000000000001` (made up; change it if you like) |
| Major | `10770` |
| Minor | battery percent × 256 + activity level |
| Interval | 500 ms |

So a minor of `20481` means 80% battery and level 1. To split it: the level is the remainder after dividing by 256, and the battery percent is the whole-number result.

A tracker has to know about this split. One that expects minor to be exactly 0, 1 or 2 will not understand it.

Activity levels:

| Level | Movement in the last few seconds |
|-------|----------------------------------|
| 0 | under 168 mg: resting |
| 1 | 168 mg to 1680 mg: moving |
| 2 | over 1680 mg: moving a lot |

A level stays on air for about 3 seconds after the movement, so listeners don't miss a short burst.

## Build it

The firmware is in [`firmware/`](firmware). From the SDK's toolchain shell, in the SDK folder:

```bash
west build -p always -b xiao_nrf54l15/nrf54l15/cpuapp -d /path/to/build /path/to/firmware
```

That makes the version for the collar, with the serial port switched off to save battery.

For a bench version that prints what it's doing over USB serial (115200 baud):

```bash
west build -p always -b xiao_nrf54l15/nrf54l15/cpuapp -d /path/to/build-debug /path/to/firmware -- -DEXTRA_CONF_FILE=debug.conf
```

## Flash it

Plug the board in over USB-C. Its built-in debugger shows up on its own.

```bash
pyocd flash -t nrf54l /path/to/build/merged.hex
```

```bash
pyocd reset -t nrf54l
```

## Check it works

Flash the bench version first and watch the serial port. A good board prints:

```
IMU: ok
BLE: advertising as XX:XX:XX:XX:XX:XX (random)
battery 4028 mV, 80%
minor 20480 (battery 80%, level 0)
```

- **`IMU: no answer`** means the board is not the Sense version. It still works as a plain tag, with the level always 0.
- **The address** on the second line is the tag's own. It stays the same after reflashing. Use it to find the tag in your tracker.
- **Shake the board** and a new `minor` line should appear with level 1 or 2.

Then flash the collar version.

## One tag per pet

Each board has its own address, so two tags with the same firmware are still told apart. If your tracker tells tags apart by major instead, change the line marked `major` in [`firmware/src/main.c`](firmware/src/main.c) and rebuild. The two bytes are the number in hexadecimal: 10770 is `0x2a, 0x12`.

## Things that tripped us up

- **Weak signal.** The board has a small switch that picks between its own antenna and an external one. SDK v3.2.4 leaves that switch without power, and the signal drops badly. The firmware turns it on and picks the built-in antenna ([`firmware/app.overlay`](firmware/app.overlay)). Newer versions of the SDK's board files do this themselves.
- **The serial port eats the battery.** Left on, it uses far more power than everything else on the tag. That's why the collar version turns it off.
- **Macs can't see it.** macOS hides iBeacon signals from scanner apps. Use a phone app, or your listeners.

## Not done yet

- **Battery life** has not been measured.
- **The battery reading** has not been checked against a meter with a real battery. The percentage is a straight line from 3.3 V (empty) to 4.2 V (full), which is rough.
- **The activity levels** have not been compared side by side with a Holy-IoT tag. The thresholds are the same, but the two motion sensors may not feel a movement the same way.
- **Transmit power** is at the default (0 dBm). The board can go higher, at a cost in battery.
- **No case yet.**
