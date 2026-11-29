[Guide](../README.md) › Why room presence?

# 1. Why room presence?

**In one line:** home/away tells your house *whether* you're in; room presence tells it *where*, so lights, sound and heating can follow you.

## You'll need

- A rough idea of what you'd like your home to do.

## Steps

1. **Check what you already have.** The Home Assistant phone app already knows if you're home or away. If that's all you want, you can stop here.
2. **List the moments that need a room.** "Turn off the lights when the last person leaves a room" needs rooms. "Turn the heating down when we all leave" doesn't.
3. **Pick one to start with.** Get one automation working before adding more.

Things people use it for:

- A reading lamp that comes on when someone sits on the couch and the TV is off.
- Announcements that play only in the room you're in, not the whole house.
- Music that follows you from room to room.
- Turning the TV off when everyone has left the room.
- A bedtime routine that runs when everyone has gone upstairs.
- A reminder to plug the car in if someone heads to their room first.
- Finding a cat (especially a deaf one) or a lost phone.
- A night-time alert when a relative with memory problems gets up and wanders.
- Knowing whether to go upstairs or downstairs to find someone in a big house.

## Questions people asked

**The phone app's home/away has been enough for years. Why rooms?**
It still does the home/away part, and room presence builds on it. Rooms only matter for automations that need to know *which* room.

**What are the use cases, really?**
See the list above. Most people start with lights or announcements.

**I live with one other person. Do I need this?**
Probably not for people. It's most useful in bigger homes, busy households and homes with pets.

**Our house is small and we don't carry our phones around. Is it worth it?**
Probably not with Bluetooth alone. It places the phone or watch, not you, so a phone left on the sofa puts you on the sofa. And small rooms next to each other are easy to mix up. Try a few presence sensors in the rooms you use most instead ([page 9](09-presence-sensors.md)), or stay with home/away. Both are fair answers.

**Shouldn't you ask *why* before building it?**
Yes, so start from one thing you want the house to do. For many people the building is half the fun, too.

## Want the details?

- [Sextant: where it fits next to other tools](https://github.com/davidcoulson/sextant/blob/main/docs/compared.md)
- [Sextant: example automations](https://github.com/davidcoulson/sextant/blob/main/docs/recipes.md)
