[Guide](../README.md) › Presence sensors

# 9. Presence sensors for people without a device

**In one line:** a presence sensor sees that *someone* is in a room, with nothing to carry, which makes it a good match for Bluetooth, which knows *who*.

**mmWave** is a type of tiny radar that can spot a person sitting still, unlike an ordinary motion sensor, which needs you to move.

## You'll need

- A presence sensor for each room where it matters: the living room, the kitchen, the office.
- A power socket near each one.

## Steps

1. **Pick the rooms.** Start where people sit still for a long time, like the couch or a desk.
2. **Fit the sensor** facing the area you care about, for example the couch in front of the TV.
3. **Add it to the room in Sextant.** Then the room counts as occupied even if nobody in it is carrying a phone.
4. **Use it for "nobody's here".** Turning off a TV or lights when a room empties is the classic use.

The sensor used here is the **Apollo R Pro-1**. Only a couple are installed so far.

> TODO (David): how you placed the Apollo R Pro-1s, and what they've been good and bad at.

## Questions people asked

**My kids don't carry phones. Can I still tell which room they're in?**
You can tell *someone* is in a room, not who. That's often enough: lights and TV don't care who's there.

**I'd like the TV to turn off when everyone leaves.**
Put a presence sensor facing the couch. When it says the room is empty, turn the TV off or pause it.

**What does an ordinary motion sensor add?**
It's quick to notice someone walking in, but forgets them if they sit still. Presence sensors don't. Many people use both.

**Can these sensors detect cats?**
Not reliably. Use a tag for pets ([page 7](07-pets-and-tags.md)).

## Want the details?

- [Apollo Automation](https://apolloautomation.com/) and their [GitHub](https://github.com/ApolloAutomation)
- [Sextant: radar and presence sensors](https://github.com/davidcoulson/sextant/blob/main/docs/edit.md)
