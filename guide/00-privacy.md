[Guide](../README.md) › Privacy and consent

# 0. Privacy and consent

**In one line:** room presence records where people are in your home, so agree it with everyone who lives there before you build it.

This page comes first because it was the first thing most people raised. It's a fair worry. The aim of this setup is a home that reacts to you, not a way of checking up on anyone.

## You'll need

- A conversation with everyone in the house.
- Nothing else yet.

## Steps

1. **Ask first.** Explain what it does and what it's for: lights, heating, announcements, finding the cat. Let people say no.
2. **Make opting out easy.** Someone who doesn't want to be placed just doesn't get a device added. Their phone stays unknown to the system.
3. **Start with pets and things.** Tags on a collar or a keyring are a low-stakes way to try it.
4. **Use rooms, not exact spots,** for people who'd rather not be pinned down.
5. **Keep it local.** Everything here runs on your own Home Assistant at home, and the positions never leave it. The one exception is optional: Sextant's aerial photo view fetches map tiles from Esri, which then sees which part of the map is being looked at. It stays off unless you choose it.
6. **Decide who can see it.** Anyone with a Home Assistant login can view the map. Only admins can change the setup. Don't give logins to people outside the household.
7. **Know what's kept.** Sextant keeps a few hours of position history for its map (6 hours by default, adjustable). Home Assistant keeps its own history of each sensor, usually for 10 days.

> TODO (David): how your household agreed to it, and what they get out of it. A real example helps more than any rule.

## Questions people asked

**Isn't tracking your family creepy?**
It can be, if it's done to people rather than with them. Here everyone agreed, bedrooms have doors, and the system knows no more than you'd find out by walking round the house. If someone in your home isn't comfortable, leave them out.

**Did everyone agree? What does it actually record?**
It records which room and floor a phone, watch or tag is in, a few times a minute. It doesn't record what anyone is doing: no cameras, no microphones, no screen time.

**Who else can see it? Couldn't a burglar use it?**
It stays on your Home Assistant at home. The risk is the same as the rest of your smart home: keep Home Assistant updated, use strong passwords, and don't expose it to the internet without a secure way in.

**Why not just walk round and look?**
You can. The point isn't knowing where people are. It's letting the house act on it: turning off an empty room, playing an announcement only where you are.

## Want the details?

- [Sextant: who can see and change things](https://github.com/davidcoulson/sextant#readme)
- [Home Assistant: securing remote access](https://www.home-assistant.io/docs/configuration/remote/)
- [Home Assistant: how long history is kept](https://www.home-assistant.io/integrations/recorder/)
