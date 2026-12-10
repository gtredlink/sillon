---
title: LFO
intro: The LFO matrix, the FX LFO and cross modulation
---

<!-- SPDX-License-Identifier: GPL-3.0-only -->

Tap **LFO** repeatedly: LFO Matrix → FX LFO → Cross Mod. **SELECT** is the LFO rate, **ALGORITHM** is the
movement amount, and `OCT+` / `OCT−` pick the LFO I / II waveform.

## 1/3 — LFO Matrix

![LFO Matrix](../../img/lfo.png)

- **K1** oscillator LFO I, **K2** filter LFO I / `+Noise`.
- **K3** oscillator LFO II, **K4** filter LFO II / `+Noise`.
- Black keys `1–5` route LFO I (`Osc I`, `Sub I`, `Filter I`, `P-Lock`, `LFO Lock`); `6–10` do the same for LFO II;
  `11` resets the LFOs.
- `SEL + K1–K4` changes the destination; the footer shows the current routing.

## 2/3 — FX LFO

![FX LFO](../../img/lfo-fx.png)

- **K1** delay time LFO, **K2** delay repeats LFO, **K3** reverb mix LFO, **K4** reverb damping LFO.
- The FX LFO follows the same rate and movement as the matrix; the home page shows the resulting values.

## 3/3 — Cross Mod

![Cross Mod](../../img/lfo-cross.png)

- **K1** speed modulation, **K2** source, **K4** cross-mod amount.
- Cross Mod bends one oscillator with the other, or the finished sound with both.
- The amount is saved with the sound and each scene.

## Good to know

- **The LFO is cyclic**, not free-running: it restarts with the phrase, so the movement stays musical.
- **P-Lock / LFO Lock** freezes the modulation at its current value; press the key again to release it.
- **The FX LFO** is the slow movement on the delay and reverb; it is separate from the oscillator LFO.
- **Movement** (`ALGORITHM`) scales every LFO at once, from still to double.
