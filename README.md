# Home presence guide

Room presence means your home knows which room each person or pet is in, not just whether they're home. It works by listening for the small Bluetooth signals that phones, watches and pet tags already send out, then turning those signals into "David is in the kitchen" or "the cat is upstairs".

This guide takes you from nothing to a working setup in plain steps. It's built around the questions people actually asked when they saw it running.

## The journey

Do these in order. Each page is short.

0. [Privacy and consent](guide/00-privacy.md). Talk to your household first.
1. [Why room presence?](guide/01-why-rooms.md) What it's good for, and when you don't need it.
2. [How the pieces fit](guide/02-how-it-fits.md). One picture of the whole setup.
3. [Bluetooth listeners (proxies)](guide/03-proxies.md). What to buy and how many.
   - [Turning a smart outlet into a listener](guide/03a-convert-an-outlet.md). Optional, needs soldering.
4. [Install the software](guide/04-install.md). Bermuda, then Sextant.
5. [Draw your house](guide/05-draw-your-house.md). Floors and rooms.
6. [People: phones and watches](guide/06-people.md)
7. [Pets and tags](guide/07-pets-and-tags.md)
8. [Pets outside, and escape alerts](guide/08-pets-outside.md)
9. [Presence sensors for people without a device](guide/09-presence-sensors.md)
10. [Calibrate and check it's right](guide/10-calibrate.md)
11. [Reading the map](guide/11-reading-the-map.md)
12. [Automations people actually use](guide/12-automations.md)
13. [When something's off](guide/13-troubleshooting.md)

## Start here: I only want to track pets

You can skip the people pages.

1. Read [Privacy and consent](guide/00-privacy.md) anyway. A pet tag also shows when *you* walk past with the dog.
2. Set up a few [Bluetooth listeners](guide/03-proxies.md) and [install the software](guide/04-install.md).
3. Pick a tag and put it on the collar: [Pets and tags](guide/07-pets-and-tags.md).
4. Add an alert for when the tag goes quiet: [Pets outside](guide/08-pets-outside.md).

## Words you'll see

- **Home Assistant (HA)**: the free app that runs your smart home. Everything here plugs into it.
- **BLE**: Bluetooth Low Energy, the low-power Bluetooth that phones, watches and tags use to say "I'm here".
- **Proxy**: a small device that listens for BLE and passes what it hears to Home Assistant.
- **Tag**: a small battery-powered thing that does nothing but send BLE signals. It goes on a collar or keyring.
- **Presence sensor (mmWave)**: a sensor that sees a person in a room by radar, with nothing to carry.

## Want the details?

This guide stays simple on purpose. Each project's own pages have the technical detail:

- [Sextant](https://github.com/davidcoulson/sextant): works out the room and floor, and draws the map.
- [Bermuda](https://github.com/agittins/bermuda): turns Bluetooth signals into distances in Home Assistant.
- [ESPHome Bluetooth proxies](https://esphome.io/components/bluetooth_proxy/): the listeners.
- [Home Assistant Companion app](https://companion.home-assistant.io/): phone location and home/away.

## Help make it better

Share your automations and your questions: see [CONTRIBUTING.md](CONTRIBUTING.md).

Licence: [CC BY 4.0](LICENSE).
