---
title: SEQ
intro: Harmony, Euclid, Groove, Perc Kits, Evolve and User Seq
---

<!-- SPDX-License-Identifier: GPL-3.0-only -->

Tap **SEQ** repeatedly to walk the six pages. Black keys `1–5` select a track; tap the same key again to switch to
`ALL`. Black keys `6–10` mute tracks; key `11` runs or stops.

## 1/6 — Harmony

![Harmony](../../img/harmony.png)

- **SELECT** = chord progression (14), **ALGORITHM** = synth voice (1–24).
- **K1** level / `+BARS`, **K2** scale / `+SEED`, **K3** melody contour / `+PROG`, **K4** density / `+TONE`.
- Black keys `1–7` pick a chord, `8` `AUTO`, `9` `LOCK`, `10` `MUTE`.
- **SEL + K2** = World seed (`000000–999999`): the same World and seed always rebuild the same melody, chords,
  drum pockets and sound variations.

## 2/6 — Euclid

![Euclid](../../img/euclid.png)

- **K1** length (1–32), **K2** hits, **K3** rotation / `+DIV`, **K4** probability / `+EVRY`.
- **SELECT** = active track; **ALGORITHM** = melody contour (7, including `Arp Algo`).
- The accent and ghost controls shape the groove without changing the pattern.

## 3/6 — Groove

![Groove](../../img/groove.png)

- **K1** accent (0–100 %), **K2** ghost (0–100 %), **K3** ratchet (0–100 %), **K4** swing (0–50 %).
- **SELECT** = active track; **ALGORITHM** = energy macro.
- Use it to humanise the pattern after Euclid has placed the hits.

## 4/6 — Perc Kits

![Perc Kits](../../img/perc.png)

- **K1** level / `+KIT`, **K2** tone / `+TUNE` (±24 st), **K3** decay / `+DEC`, **K4** FX / `+VOL`.
- **SELECT** = perc track; **ALGORITHM** = drum kit (1–13).
- The first four white keys are live pads for Kick / Snare / Hat / Perc.

## 5/6 — Evolve

![Fine Evolve](../../img/evolve.png)

- **K1** timer (`Off`, `10s…10m`), **K2** melody amount, **K3** rhythm amount, **K4** gravity.
- **SEL + K1–K4** opens the deeper set: auto-journey, `Mutate / Reseed / Drift`, harmony amount and timbre amount.
- `OCT+` triggers one evolution now; black keys `1–5` target one track (press again for `ALL`).
- Gravity is musical memory: `100` keeps the core, `0` lets Evolve travel. The default is `60`.

## 6/6 — User Seq

![User Seq](../../img/user_seq.png)

A 32-step sequencer for your own melody.

- **K1** `AUTO` / `USER` / `REC`; **K2** length; **K3** note at the cursor; **K4** velocity.
- In `REC`, play the white-key keyboard: each key writes its scale degree at the current step.
- **SELECT** moves the cursor; **ALGORITHM** clears the current step.
- Black keys `1` AUTO, `2` USER, `3` REC, `4` Clear; `11` runs or stops.
- `USER` takes over the motif; `AUTO` hands it back to the generator, Evolve, Mutate and Dice.
