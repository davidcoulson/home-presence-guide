[Guide](../README.md) › Pets outside

# 8. Pets outside, and escape alerts

**In one line:** when a pet's tag goes quiet, it has probably left the house, so you can send yourself an alert.

## You'll need

- A tagged pet (see [page 7](07-pets-and-tags.md)).
- The Home Assistant phone app, to get the alert.
- Optional: a listener near the garden or yard, or a GPS collar for pets that roam.

## Steps

1. **Make an alert for "not heard for a while".** Sextant tracks how long it has been since each tag was last heard. Pick a time that suits your pet, say 10 minutes, and have Home Assistant notify you.
2. **Cover the garden if you want it.** A listener by the back door or in an outbuilding shows the pet in the garden rather than "gone".
3. **Check the battery first.** A dead battery looks exactly like an escape. If you get an alert, check the tag's last known room before you panic.
4. **For pets that roam, add GPS.** Bluetooth only works near your listeners. A GPS collar covers the neighbourhood. The dog here wears a Fi collar.

> TODO (David): how you tell a flat battery from a missing pet, or what you'd suggest.

## Questions people asked

**Can I get an alert if the pet gets out?** *(asked by two people)*
Yes. Alert when the tag hasn't been heard for a few minutes. You'll get the odd false alarm when a battery runs out, but you'll know if they're not in the house.

**What about outside the house?**
Bluetooth tags only work in range of your listeners. For further afield, use a GPS pet tracker with a Home Assistant integration.

**My cats sneak out when the door doesn't shut properly.**
The quiet-tag alert covers this. You can also pair it with a door sensor: "door open, and the cat was last seen by the door".

## Want the details?

- [Sextant: "a thing that has gone missing" and other recipes](https://github.com/davidcoulson/sextant/blob/main/docs/recipes.md)
- [Sextant: sensors you can use](https://github.com/davidcoulson/sextant/blob/main/docs/automation.md)
