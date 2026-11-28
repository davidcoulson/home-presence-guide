[Guide](../README.md) › How the pieces fit

# 2. How the pieces fit

**In one line:** your devices send Bluetooth signals, listeners around the house hear them, and Home Assistant works out the room.

## You'll need

- Five minutes to read this before you buy anything.

## The picture

```
 phone / watch / pet tag          sends a tiny "I'm here" signal
          │
          ▼
 Bluetooth listeners (proxies)    several per floor, each hears it
          │
          ▼
 Bermuda (in Home Assistant)      turns signal strength into distances
          │
          ▼
 Sextant (in Home Assistant)      turns distances into a room and floor, draws the map
          │
          ▼
 your automations                 lights, sound, heating, alerts
```

Two extras sit alongside:

- **Presence sensors (mmWave)** see people with nothing to carry. Good for kids or guests. See [page 9](09-presence-sensors.md).
- **Phone location and Wi-Fi** tell the system when someone has left home.

## Steps

1. Read this page.
2. Go to [Bluetooth listeners](03-proxies.md). They're the part that decides how well everything else works.

## Questions people asked

**Where do I start?**
With the listeners and Bermuda. Get Bermuda hearing your phone, then add Sextant on top.

**How does it decide which room I'm in?**
Each listener hears your phone at a slightly different strength. Stronger usually means closer. With enough listeners, Sextant can work out where you are on a floor plan you draw, and which room that is.

**I already use ESPresense. Why switch?**
You don't have to. ESPresense needs a device that does only that job. Here the listener runs on devices you already need, like smart plugs and switches, so you need fewer extra boxes.

## Want the details?

- [Bermuda](https://github.com/agittins/bermuda)
- [Sextant: how positioning works](https://github.com/davidcoulson/sextant/blob/main/docs/positioning.md)
- [ESPresense](https://espresense.com/) if you'd rather use that
