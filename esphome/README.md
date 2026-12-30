# LunzPi on ESPHome

Runs the LunzPi clock on an ESP32-S3 matrix controller instead of a Raspberry Pi.
Home Assistant supplies the weather and plays the alarm music on another speaker.

![Clock faces](preview/faces.png)

## Parts

- One controller board with a file in `boards/`: Waveshare ESP32-S3-RGB-Matrix, Seengreat RGB Matrix HUB75 S3, or Adafruit Matrix Portal S3
- The existing 32x16 panel, its 16-pin ribbon cable and its 5 V supply

The panel stays in the case. The ribbon cable that goes to the Raspberry Pi goes to the controller's HUB75 connector instead.

## Setup

1. Copy this folder into your ESPHome config folder.
2. Copy `secrets.example.yaml` to `secrets.yaml` and fill it in. If you already have a `secrets.yaml`, add these entries to it.
3. In `lunzpi.yaml`, set `media_player`, `weather` and `playlist` at the top, and pick your board under `packages`.
4. Connect the board over USB and run `esphome run lunzpi.yaml`.
5. Add the device in Home Assistant, then turn on **Allow the device to perform Home Assistant actions** in its ESPHome options. Without that, the alarm music does not start.

## Alarm

Set the alarm time, weekdays-only and night mode hours from Home Assistant. When the alarm goes off, the playlist
starts and the time flashes for up to 30 minutes. **Snooze alarm** and **Dismiss alarm** are buttons in Home Assistant.

LunzPi makes no sound of its own, so if Home Assistant or the speaker is offline the alarm only flashes.
The time is lost if the board loses power, and it needs Wi-Fi to get it back.

## The panel

The original Raspberry Pi driver ran this panel with 16 rows, plain 1/8 scan (three address lines), the usual
R1/G1/B1 and R2/G2/B2 halves, and no startup commands for the LED chips. ESPHome's defaults match that.

If the picture is wrong, change one of these [hub75 options](https://esphome.io/components/display/hub75/) under `display` in `lunzpi.yaml`:

| Looks like | Try |
| --- | --- |
| Red, green or blue swapped | Swap the matching pins in your board file |
| Ghosting, or shifted by one column | `clock_phase`, or a lower `clock_speed` |
| Blank or random pixels | Another `shift_driver`, after checking power and the cable |

## Changing the clock face

All drawing is in `lunzpi_face.h`. `preview/preview.yaml` renders it on a PC without the panel.
