[Guide](../README.md) › [Bluetooth listeners](03-proxies.md) › Convert an outlet

# 3a. Turning a smart outlet into a listener

**In one line:** open a cheap smart outlet, swap its Wi-Fi chip for one that runs ESPHome, and it keeps working as an outlet and becomes a Bluetooth listener too.

This page is optional and it is not a beginner job. If you don't solder, buy [ready-made listeners](https://esphome.github.io/bluetooth-proxies/) and skip it.

> **Mains electricity.** This outlet is wired into your house's mains supply. Only work on it unplugged and out of the wall. If you're not comfortable putting it back in the wall yourself, have an electrician do it.

## Why bother?

Every room already has outlets. Converting the outlets you'd buy anyway gives you a listener in every room, with no boxes or chargers on show. Most of the listeners in the test house are done this way.

The outlet comes with a Tuya Wi-Fi chip. That chip can run ESPHome, but it can't be a Bluetooth listener, so it gets swapped for an Espressif chip that can.

## The outlet

The **ELEGRP RRN00** smart in-wall outlet. Each half of the outlet switches on its own.

![ELEGRP RRN00 box](../images/rrn00-box.jpg)

The label on the back tells you which chip is inside. `FCC ID: 2ANDL-CBU` means a Tuya CBU chip.

![Back of the outlet, showing the FCC ID](../images/rrn00-back-label.jpg)

The old chip sits on a small carrier board that stands upright in a slot. There are two ways to replace it:

- **ESP8685-WROOM-03** (this page): it fits straight into the slot in place of the old carrier board.
- **ESP8685-WROOM-06**: take the Tuya chip off its carrier board, solder the -06 onto the carrier, and put the carrier back in the slot. See [Using the -06 instead](#using-the--06-instead).

## You'll need

- An **ESP8685-WROOM-03** module, the replacement chip.
- **UV-curing solder mask** and a UV light, to cover one pad (see step 3).
- A **USB-to-serial adapter** that can run at 3.3 V. A CP2102 board is shown here.
- A way to touch tiny pads with wires while you load the software. Probe arms (PCBite is shown), or fine wires soldered on for a moment.
- A **T7 Torx** screwdriver bit, to open the outlet.
- A soldering iron, solder and flux.
- A computer with the Chrome or Edge browser and ESPHome in Home Assistant.

## Steps

### 1. Load the software onto the new chip first

It's much easier to do this while the chip is loose on the bench than after it's soldered in.

![ESP8685-WROOM-03 module](../images/esp8685-wroom-03.jpg)

1. **Set the adapter to 3.3 V.** 5 V will kill the chip.
2. **Connect five wires to the pads on the back of the chip.** The pads are labelled:
   - adapter **3.3 V** to **3V3**
   - adapter **GND** to **GND**
   - adapter **TXD** to **RX**
   - adapter **RXD** to **TX** (the two data wires cross over)
   - **IO9** to **GND**. This puts the chip into "receive new software" mode when it powers up.

   ![The adapter's pins](../images/usb-serial-adapter.jpg)

   ![Probes on the chip's pads](../images/esp8685-flashing.jpg)

3. **Make a starter program in ESPHome.** It does nothing except join your Wi-Fi and accept updates over Wi-Fi, so you can load the real outlet program later without wires. You can use the same starter program for every outlet. In the ESPHome dashboard, make a new device for an ESP32-C3, then choose **Install → Manual download → Factory format** and save the file.
4. **Load it onto the chip.** Plug the adapter into the computer, open [ESPHome Web](https://web.esphome.io/) in Chrome or Edge, click **Connect**, pick the adapter, then **Install** and choose the file you saved.
5. **Unplug the adapter** and take the wires off.

### 2. Take the old chip out

1. **Open the outlet.** The back cover is held on by Torx screws, so you need a **T7** screwdriver bit.

   ![The outlet opened](../images/rrn00-opened.jpg)

2. **Melt the solder holding the old chip's board.** It stands upright in a slot. Work from the back of the main board with plenty of flux, and pull the old chip out once the solder is soft.

   ![Removing the old chip](../images/rrn00-desolder.jpg)

   ![The old Tuya chip, out](../images/rrn00-tuya-cbu-removed.jpg)

3. **Clean the slot** so the pads are flat and there are no solder bridges between them.

   ![The empty slot](../images/rrn00-empty-slot.jpg)

### 3. Fit the new chip

1. **Cover the chip's EN pad.** In this outlet, the slot pad that lines up with EN drives the outlet's status light. If the two touch, the chip won't run. Put a thin layer of UV-curing solder mask over the EN pad and harden it with the UV light.

   ![Hardening the mask with UV light](../images/rrn00-uv.jpg)

2. **Stand the new chip in the slot** with its metal shield facing the middle of the outlet. The chip has 6 pads on one side and 5 on the other, and so does the slot. Check they line up before you solder. Then solder each pad from the back.

   ![The new chip soldered in, from the back](../images/rrn00-new-module-soldered.jpg)

   ![The new chip in place](../images/rrn00-new-module-pads.jpg)

   ![The new chip in place, from the front](../images/rrn00-new-module-front.jpg)

### 4. Test it, then give it the real program

1. **Power it up on the bench.** The test house uses a computer power cable with the socket end cut off. Its live (hot) and neutral wires go to the outlet's screws, and the earth (ground) wire isn't used on the bench. It is used once the outlet is back together and in the wall.

   ![Bench power lead on the screws](../images/rrn00-power-lead.jpg)

   > **The open board is live while it's plugged in.** Don't touch it. Unplug it before you handle it or change anything.

2. **Check it joins your Wi-Fi.** It shows up in the ESPHome dashboard as a new device.

3. **Install the outlet program over Wi-Fi.** It makes the two halves and buttons work and turns on the Bluetooth listener. The settings and pin layout are in [Sextant: hardware](https://github.com/davidcoulson/sextant/blob/main/docs/hardware.md), under "ELEGRP RRN00 outlets". Choose module `3` for the ESP8685-WROOM-03.
4. **Check both halves switch and both buttons work** before you close it up.
5. **Unplug it, close it up and put it back in the wall** (or have an electrician do it).

## Using the -06 instead

1. Take the old carrier board out of the slot, as in step 2.
2. Desolder the Tuya chip from the carrier board.
3. Solder the ESP8685-WROOM-06 onto the carrier in its place. Load the software first, as in step 1.
4. Put the carrier back in the slot and solder it in.
5. When you install the outlet program, choose module `6`. The -06 uses different pins from the -03.

## Questions people asked

**Does the outlet still work as an outlet?**
Yes. Both halves, the buttons and the lights work as before, controlled from Home Assistant instead of the maker's app.

**Do I need one in every room?**
No, but it helps. See [Bluetooth listeners](03-proxies.md) for how many you need.

## Want the details?

- [Sextant: hardware](https://github.com/davidcoulson/sextant/blob/main/docs/hardware.md): pin maps for each outlet, switch and chip, and what every listener runs
- [ESPHome Web](https://web.esphome.io/)
- [ESPHome: Bluetooth proxy](https://esphome.io/components/bluetooth_proxy/)
