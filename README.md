# Home presence guide

**Your home knows which room everyone is in, people and pets, using the Bluetooth signals their phones, watches and collar tags already send.**

![A floor plan of a house in Home Assistant with people and a cat shown in their rooms, a list of everyone on the right, and the cat's card open showing it has been on the Great Room couch for 5 minutes](images/sextant-live-map.jpg)

*What you end up with: a live map of the house. The cat has been on the Great Room couch for 5 minutes; Sam's phone and watch are in the Great Room too. Your automations can use all of it.*

## How it works, in one picture

<img src="images/how-it-works.svg" alt="A phone, watch or collar tag says I'm here; listeners around the house hear it; Home Assistant works out the cat is upstairs and Sam is in the kitchen; then lights turn on, the door locks or a cat alert goes out" width="100%">

Nothing new to carry. The phones, watches and tags send a tiny Bluetooth "I'm here" every second or so. Small listeners around the house hear it, and Home Assistant works out which room is closest. [More on how the pieces fit](guide/02-how-it-fits.md).

## On your phone

<table>
<tr>
<td width="33%" valign="top">
<img src="images/sextant-occupancy-mobile.png" alt="A phone screen listing each floor and its rooms, with the people and pets in each room and the empty rooms listed underneath" width="100%">
<p><b>Who's in each room</b>, floor by floor. The kitchen shows Robin is cooking.</p>
</td>
<td width="33%" valign="top">
<img src="images/sextant-cards-tiles.jpg" alt="Dashboard tiles for four people and seven pets, each with an avatar, the room they're in and how long ago" width="100%">
<p><b>Dashboard cards</b> for people and pets, to put on any Home Assistant dashboard.</p>
</td>
<td width="33%" valign="top">
<img src="images/sextant-cards-rings.jpg" alt="A compact strip and a ring layout showing the same people and pets with their rooms" width="100%">
<p><b>Other layouts:</b> a compact strip, or rings with the pets underneath.</p>
</td>
</tr>
<tr>
<td colspan="2" valign="top">
<img src="images/sextant-cards-pets.jpg" alt="A pets card: the dog large at the top, the cats below, each with its room, a moon on the ones resting, and a name pill under a cat that is with a person" width="100%">
</td>
<td valign="top">
<p><b>Pets and their company:</b> each pet's room, and who it's with right now.</p>
</td>
</tr>
</table>

## Pick your path

You don't have to read everything. Choose what you want and follow those steps only.

<table>
<tr>
<td width="33%" valign="top">

### 🐾 Track my pets

<img src="images/holy-iot-tile-holder-on-cat.jpg" alt="A tabby cat sitting on a fluffy blanket wearing a collar with a small tag" width="100%">

Where the cat or dog is, and an alert if they get out.

**Effort:** some setup, no soldering<br>
**Cost:** listeners, plus about $13 per pet (a $9 tag and a holder from a $9 two-pack)

1. [Privacy](guide/00-privacy.md) (2 min)
2. [Listeners](guide/03-proxies.md)
3. [Install the software](guide/04-install.md)
4. [Draw your house](guide/05-draw-your-house.md)
5. [Pets and tags](guide/07-pets-and-tags.md)
6. [Escape alerts](guide/08-pets-outside.md)

</td>
<td width="33%" valign="top">

### 🧑 Which room people are in

<img src="images/sextant-people-list.jpg" alt="A list of two people, each with their phone and watch and the room each one is in" width="100%">

Uses the phone and watch you already have. Nothing to buy per person.

**Effort:** some setup, no soldering<br>
**Cost:** listeners only

1. [Privacy](guide/00-privacy.md) (2 min)
2. [Listeners](guide/03-proxies.md)
3. [Install the software](guide/04-install.md)
4. [Draw your house](guide/05-draw-your-house.md)
5. [Phones and watches](guide/06-people.md)

</td>
<td width="33%" valign="top">

### 💡 Make the house react

<img src="images/example-house.svg" alt="A sketch plan of a house with seven rooms, listeners and sensors in most rooms, two people and a cat each shown in a room" width="100%">

Lights that follow you, lock-up when the last person leaves, announcements only in your room.

**Effort:** some setup, once tracking works<br>
**Cost:** nothing extra

1. Do one of the other two paths
2. [Automations people use](guide/12-automations.md)
3. [No phone? Presence sensors](guide/09-presence-sensors.md)

</td>
</tr>
</table>

## The smallest setup that works

> **An afternoon, no soldering.**
>
> - Home Assistant, which you may already run.
> - **3 ready-made Bluetooth listeners**, about $8–30 each. A small ESP32 board such as the Seeed XIAO is under $10 plus a USB charger; a [bulb that comes with ESPHome](https://www.athom.tech/blank-1/12w-color-bulb-for-esphome) is about $15–20; a wired-network board like the [Olimex ESP32-POE-ISO](https://www.olimex.com/Products/IoT/ESP32/ESP32-POE-ISO/open-source-hardware) is about $30. Put one in the room you care about most and one on each side of it.
> - A **collar tag** for each pet: the Holy-IoT 25008 the test house uses is about $9, plus $9 for a two-pack of collar holders. People need nothing: their phone and watch already work.
>
> More listeners make it more accurate. The test house has a lot of them, but you don't need that to start. Converting smart outlets yourself is cheaper per room, but it's optional and needs soldering.

## Every page

What each page asks of you: 🟢 just reading · 🟡 some setup in Home Assistant · 🔴 soldering

<details>
<summary><b>Show all 15 pages</b></summary>

| | Page | |
|---|---|---|
| 0 | [Privacy and consent](guide/00-privacy.md). Talk to your household first. | 🟢 |
| 1 | [Why room presence?](guide/01-why-rooms.md) What it's good for, and when you don't need it. | 🟢 |
| 2 | [How the pieces fit](guide/02-how-it-fits.md). One picture of the whole setup. | 🟢 |
| 3 | [Bluetooth listeners (proxies)](guide/03-proxies.md). What to buy and how many. | 🟡 |
| 3a | [Turning a smart outlet into a listener](guide/03a-convert-an-outlet.md). Optional. | 🔴 |
| 4 | [Install the software](guide/04-install.md). Bermuda, then Sextant. | 🟡 |
| 5 | [Draw your house](guide/05-draw-your-house.md). Floors and rooms. | 🟡 |
| 6 | [People: phones and watches](guide/06-people.md) | 🟡 |
| 7 | [Pets and tags](guide/07-pets-and-tags.md) | 🟡 |
| 8 | [Pets outside, and escape alerts](guide/08-pets-outside.md) | 🟡 |
| 9 | [Presence sensors for people who don't carry a device](guide/09-presence-sensors.md) | 🟡 |
| 10 | [Calibrate and check it's right](guide/10-calibrate.md) | 🟡 |
| 11 | [Reading the map](guide/11-reading-the-map.md) | 🟢 |
| 12 | [Automations people actually use](guide/12-automations.md) | 🟡 |
| 13 | [When something's off](guide/13-troubleshooting.md) | 🟢 |

</details>

## Words you'll see

- **Home Assistant (HA)**: the free app that runs your smart home. Everything here plugs into it.
- **BLE**: Bluetooth Low Energy, the low-power Bluetooth that phones, watches and tags use to say "I'm here".
- **Listener (proxy)**: a small device that listens for BLE and passes what it hears to Home Assistant.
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

Licence: [CC BY 4.0](LICENSE). The screenshots and house sketch come from [Sextant](https://github.com/davidcoulson/sextant) and use made-up names, with avatars and pet portraits made by ChatGPT.
