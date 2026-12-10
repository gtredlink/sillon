---
title: GLO
intro: Mixer, settings, MIDI clock and live resources
---

<!-- SPDX-License-Identifier: GPL-3.0-only -->

Tap **GLO** repeatedly for the four system pages. The first page is the live mixer; the last is the resource meter.

## 1/4 — Mixer

![Live Mixer](../../img/mixer.png)

- **K1** drone level / `+MANU`, **K2** osc level, **K3** perc level, **K4** BPM / `+ENRG`.
- **SELECT** = drone level, **ALGORITHM** = osc level, **PRESETS** = World.
- White keys `1–8`: Drone I, Drone II on/off (ECO), Osc/Motif, Kick, Snare, Hat, Perc, all drums.
- White keys `9–16`: all drones, arp latch, sequencer run/stop, unmute all, mute Bass and quick presets.
- Black keys `1–8` jump to the eight World categories.

## 2/4 — Sillon Cfg

![Sillon Cfg](../../img/cfg.png)

- **K1** hints on/off / `+LANG` (EN/FR), **K2** evolve timer / `+DRNS`, **K3** swing / `+DICE`, **K4** clock
  (INT/SYNC) / `+SEQ`.
- `SEL + K2` switches between `2 Drones` and `1 Drone (ECO)`.
- This page also holds the language, the help hints, the evolve timer and the clock source.

## 3/4 — MIDI · Clock

![MIDI and clock](../../img/midi.png)

- **K1** MIDI mode, **K2** channel, **K3** split note, **K4** clock sync.
- MIDI in follows the clock, tunes the drones and can split the two drones on separate channels.
- The clock source is shown on the header; external clock locks the BPM.

## 4/4 — Resources

![Live Resources](../../img/resources.png)

- Live CPU0 / CPU1 load, RAM and pool use, battery voltage and charge, uptime and xruns.
- **K1** `DRNS` switches `2 Drones` / `1 Drone (ECO)`; black key `1` does the same.
- **K2 / K3 / K4** are live readouts: CPU0, CPU1 and xruns. The card above them also shows RAM, pool, battery and uptime.
- Use it to check headroom before a long session.

## Good to know

- **Language:** `GLO 2/4`, `SEL + K1` switches English / French; the choice is saved.
- **Help:** hold **`SEL`** for the contextual help of the current page.
- **SAVE** stores the whole session; the resource page shows whether the Flash copy is clean.
