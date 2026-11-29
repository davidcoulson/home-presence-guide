[Guide](../README.md) › People

# 6. People: phones and watches

**In one line:** each person is placed by the device they're most likely to have on them: a watch on their wrist, or else their phone.

## You'll need

- Each person's phone, and their watch if they wear one.
- The Home Assistant phone app on each phone, for home/away.
- Their agreement (see [page 0](00-privacy.md)).

## Steps

1. **Let the system recognise their phone and watch.** These change their Bluetooth address every few minutes, and only a secret key from the device (its IRK) follows them. Sextant's page for adding a phone or watch walks you through getting the key and registering it with Home Assistant's Private BLE Device integration. Keep the phone awake and near a listener while you do it.
2. **Add the person** in Sextant and link their phone and watch to them.
3. **Let the watch lead.** A watch that's unlocked is on someone's wrist, so it's the best guide. A locked watch, or one on its charger, says nothing about where its owner is, so it's ignored. Next comes an iPhone that's unlocked and in use: it's in someone's hand, even if it's on its charging cable. The map shows a lock badge on a locked watch.
4. **Add home/away.** Link the phone app (or another location source) so the system knows when someone has left, not just gone quiet.
5. **Optional: Wi-Fi.** If someone won't install the app, Home Assistant can often tell they're home from their phone joining Wi-Fi.

## Questions people asked

**What do you track people with?**
An Apple Watch when it's unlocked (meaning it's being worn), then an iPhone that's in use, otherwise wherever the iPhone is.

**How does it decide which room I'm in?**
See [How the pieces fit](02-how-it-fits.md). In short, several listeners hear the device, and the closest-sounding ones win.

**My kids don't have phones or watches. What then?**
Bluetooth needs something to carry. For people with no device, use presence sensors in the rooms that matter: see [page 9](09-presence-sensors.md).

**What if I leave my phone in another room?**
Then the phone is in that room, and so are you, as far as the system knows. That's why a worn watch is preferred. It's also handy for finding the phone.

**My kids won't install the app. Can I still tell when they're home?**
Yes. Many routers can tell Home Assistant when a phone is on Wi-Fi. One person uses this to lock the front door when the last phone leaves.

**We use Android phones, or a Galaxy Watch. Does that work?**
The test house is all Apple, so this guide hasn't been tried with Android. The Home Assistant app for Android has a "BLE Transmitter" sensor, off by default, that makes the phone send a steady Bluetooth beacon. Bermuda can follow that beacon like a tag. There's no "watch is on a wrist" or "phone is in use" signal for Android yet, so the phone counts wherever it is.

> TODO (David): whether a Galaxy Watch or other Wear OS watch sends anything Bermuda can follow.

**What about a Fitbit or other fitness band?**
Not reliably. Most bands only send Bluetooth to their own phone, and a band on the nightstand says nothing about where its owner is.

## Want the details?

- [Sextant: people and things](https://github.com/davidcoulson/sextant/blob/main/docs/things.md)
- [Home Assistant Companion app](https://companion.home-assistant.io/)
- [Sextant: Bermuda, Apple devices and Find My](https://github.com/davidcoulson/sextant/blob/main/docs/bermuda.md)
