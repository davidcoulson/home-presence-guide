[Guide](../README.md) › Pets and tags

# 7. Pets and tags

**In one line:** put a small Bluetooth tag on the collar and the house can tell you which room your pet is in.

"Where is the cat?" is probably the most common reason anyone sets this up.

## You'll need

- One tag per pet, small and light enough for the collar.
- A holder that fixes the tag to the collar. The one used here is a [silicone Tile Sticker collar holder](https://www.amazon.com/dp/B0DQSMRPS6) (about $9 for a 2-pack, in a few colours); the Holy-IoT fits inside it. It's about 6 × 3.4 cm (2.4 × 1.3 in) and fits collars up to 1.5 cm (0.6 in) wide, so it suits cats and small dogs, not wide dog collars.

  <img src="../images/tile-holder-on-collar.jpg" alt="A navy silicone tag holder threaded onto a star-pattern cat collar, with the Holy-IoT tag inside" width="320">
- Listeners and the software from pages [3](03-proxies.md) and [4](04-install.md).

## Steps

1. **Pick a tag.** The one tested here is the **Holy-IoT 25008** BLE tracker. It fits the small Tile Sticker collar holder and sits comfortably on a small cat's collar.

   <img src="../images/holy-iot-25008.jpg" alt="The Holy-IoT 25008: a round blue circuit board, about the size of a coin, with a button in the middle" width="240">

2. **Fit it to the collar.** Check it doesn't rub or dangle.
3. **Find it in Sextant.** Once a couple of listeners hear it, it shows up in the list of things. Name it and set its type to cat or dog.
4. **Give it to the pet.** Sextant then creates "where is the cat" sensors you can use on a dashboard or in automations.
5. **Walk the house.** Carry the tag room to room and check the map agrees.

### Trackers that didn't make it

**Pawscout.** Too big. On a cat it covers most of the chest:

<img src="../images/pawscout-on-cat.jpg" alt="A black and white cat on a sofa wearing a Pawscout tag that covers most of its chest" width="320">

**Tile Sticker.** The right size, but a Tile keeps changing its Bluetooth address, and Bermuda lost track of it every time it did ([Bermuda issue #744](https://github.com/agittins/bermuda/issues/744)). Its holder turned out to be the useful part: the Holy-IoT fits in it.

**Also tried.** All too big, or they hung off the collar and dangled, which annoyed the cat:
- [Blue Charm BC011 MultiBeacon](https://www.amazon.com/dp/B085XN9B7N) (iBeacon with a button)
- [Blue Charm BC021 MultiBeacon](https://www.amazon.com/dp/B08PCHJ1KS) (iBeacon with a button and motion sensing)
- [Feasycom FSC-BP103B](https://www.amazon.com/dp/B0DSFGWWPG) (programmable iBeacon/Eddystone tag)

### Battery life

About 3 months, whichever battery you use. A rechargeable LIR2050 lasts about as long as a CR2032 coin cell, but you recharge it instead of throwing it away. Sextant shows the battery level of tags that report it, the Holy-IoT among them (at least one listener has to scan actively to pick it up). For other tags you can point Sextant at a battery sensor if one exists.

Want a tag you charge over USB instead? There's an early, build-it-yourself [rechargeable tag](https://github.com/davidcoulson/ble-pet-tag). It's an advanced build.

### Resting or moving

A Holy-IoT tag has a motion sensor, and Sextant can use it. Set the tag (in Holy-IoT's own app) to send a different signal when it's shaken, and Sextant then knows whether your pet is resting or moving. A resting pet is kept in her room instead of being moved by a weak signal from next door. Her card shows a moon while she rests. You can use "resting" and "moving" in automations too.

The Holy-IoT in the small Tile Sticker holder, on a cat's collar. It's the small purple piece next to the bell:

<img src="../images/holy-iot-tile-holder-on-cat.jpg" alt="A tabby and white cat sitting on a fluffy blanket, with a small purple tag holder on its collar next to a bell" width="320">

## Questions people asked

**Which tag do you use for pets?** *(asked by three people)*
The Holy-IoT 25008, in the small Tile Sticker collar holder.

**Can you give me the full rundown for pets?**
This page and the next are that rundown. Listeners, then software, then a tag, then an alert.

**Isn't a tag too big for a collar?**
Some are. It took 3–4 tries to find one small enough. The Holy-IoT in the small holder is unobtrusive on a cat.

**I've got a UGreen (or other) tag. Will it work?**
Most tags that send Bluetooth signals show up. Tags that keep changing their address (like Tiles) need the Bermuda fork to follow them. Test yours with the walk in step 5.

**Can a presence sensor find the cat instead?**
Not reliably. Presence sensors are tuned for people, and small pets are easy to miss. A tag is the way to go for pets.

## Want the details?

- [Sextant: things, pets and tags](https://github.com/davidcoulson/sextant/blob/main/docs/things.md)
- [Sextant: Tiles and Find My](https://github.com/davidcoulson/sextant/blob/main/docs/bermuda.md)
