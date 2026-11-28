[Guide](../README.md) › Bluetooth listeners

# 3. Bluetooth listeners (proxies)

**In one line:** proxies are small devices that listen for Bluetooth, and having enough of them, well spread out, matters more than anything else.

## You'll need

- At least **three listeners on every floor**. Three is the minimum, not the goal: about one every 3–4 metres (10–13 feet) gets you the right room.
- Power for each one: a socket or a light switch.
- Wi-Fi or an Ethernet cable at each spot.

## Steps

1. **Use devices you need anyway.** Many smart plugs and wall switches can run the free ESPHome software and become listeners too. That way you don't end up with a box and a charger on every shelf.
2. **Or buy ready-made ones.** Small ESPHome boards sold as Bluetooth proxies work straight away. Wired (Ethernet) ones are the most reliable.
3. **Spread them out.** Aim for one in most rooms, at different heights, away from big metal things like fridges.
4. **Add more where it's wrong.** If one room keeps getting mixed up with the next one, add a listener there.

> TODO (David): the listener hardware you actually use. Which outlets and switches you converted, which wired board (the post says Xiao, please confirm the model), and a photo of each.

> TODO (David): a rough rule for normal houses, for example "a 3-bedroom, 2-floor house needs about N".

## Questions people asked

**83 listeners? Did you mean 3?**
No, 83. That's a large house finding every odd corner. A typical home needs far fewer: start with three per floor and add where it goes wrong.

**Which devices go in the rooms?**
Mostly converted smart plugs and wall switches running ESPHome, plus a few wired boards. See the TODO above.

**Can my Echo / Alexa speakers be the listeners?**
> TODO (David): whether Echo devices work as listeners with this setup, and how well.

**Does it have to be ESPHome?**
ESPHome is what this guide was tested with. Shelly Gen2 and later devices also work as listeners.

## Want the details?

- [ESPHome: Bluetooth proxy](https://esphome.io/components/bluetooth_proxy/)
- [ESPHome: ready-made Bluetooth proxies](https://esphome.github.io/bluetooth-proxies/)
- [Sextant: hardware](https://github.com/davidcoulson/sextant/blob/main/docs/hardware.md)
- [Sextant: proxies](https://github.com/davidcoulson/sextant/blob/main/docs/proxies.md)
