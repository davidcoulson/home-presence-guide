[Guide](../README.md) › Pets outside

# 8. Pets outside, and escape alerts

**In one line:** when a pet's tag hasn't been heard for a while, send yourself an alert. It may have left the house, but the battery may be flat or the pet may be in a corner no listener covers.

## You'll need

- A tagged pet (see [page 7](07-pets-and-tags.md)).
- The Home Assistant phone app, to get the alert.
- Optional: a listener near the garden or yard, or a GPS collar for pets that roam.

## Steps

1. **Make an alert for "not heard for a while".** Sextant tracks how long it has been since each tag was last heard. Pick a time that suits your pet, say 10 minutes, and have Home Assistant notify you.
2. **Cover the garden if you want it.** A listener by the back door or in an outbuilding shows the pet in the garden rather than "gone".
3. **Check the battery first.** A dead battery looks exactly like an escape, and so does a pet asleep somewhere no listener hears. If you get an alert, check the tag's battery level (if it reports one) and its last known room before you panic.
4. **For pets that roam, add GPS.** Bluetooth only works near your listeners. A GPS collar covers the neighbourhood. The dog here wears a Fi collar.

> TODO (David): how you tell a flat battery from a missing pet, or what you'd suggest.

## Questions people asked

**Can I get an alert if the pet gets out?** *(asked by two people)*
Yes. Alert when the tag hasn't been heard for a few minutes. Treat it as "tag not heard" rather than "pet gone": you'll get the odd false alarm from a flat battery or a quiet corner, but you won't miss a pet that's out.

**What about outside the house?**
Bluetooth tags only work in range of your listeners. For further afield, use a GPS pet tracker with a Home Assistant integration.

**My cats sneak out when the door doesn't shut properly.**
The quiet-tag alert covers this. You can also pair it with a door sensor: "door open, and the cat was last seen by the door". If Sextant knows about your doors, it keeps a pet "inside" once the door shuts. A door that opens and shuts very quickly can be missed, so a cat that slipped out may still show as in. Press **Release** on her details and Sextant places her afresh.

## Want the details?

- [Sextant: "a thing that has gone missing" and other recipes](https://github.com/davidcoulson/sextant/blob/main/docs/recipes.md)
- [Sextant: sensors you can use](https://github.com/davidcoulson/sextant/blob/main/docs/automation.md)
