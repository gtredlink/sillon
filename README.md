# SILLAGE — Harmonic Ambient, Lo-Fi & OST Synthesizer for M-VAVE FM-1

**Sillage** is a custom standalone firmware (`.fwsc`) and local hardware simulator for the **M-VAVE FM-1**, designed for live improvisation and global sound design in **Ambient**, **Lo-Fi**, **Film OST**, and **Video Game Music**.

> **Full French User Manual:** [SILLAGE_MANUAL.md](SILLAGE_MANUAL.md)

---

## Highlights (v1.3)

- **Harmonic Brain (Zero Wrong Notes):** 8 musical scales, 7 chord progressions, live `I–VII` chord steering, and `HARM LOCK` so Drones + Strings + Arpeggiator + Motif Synth stay harmonically glued together.
- **56 Curated Worlds (7 Categories × 8):** `LO-FI`, `CINEMA`, `GAMES`, `AMBIENT`, `ELECTRO`, `WORLD`, and `FOCUS` — browse smoothly with `PRESETS`, jump categories with `SEL + PRESETS`, or 1-press direct category jump on `GLO › Mixer`.
- **Analog 3 (3-Oscillator 24 dB Ladder Synth) + 12 Melodic Voices:** 3-oscillator virtual-analog synth with Sub-Osc, Ladder resonance, Drive, Glide, and 8 instant 1-press patches, plus 12 additional melodic voices (*Pluck, Bell FM, LoFi Key, Warm Ld, Chip OST, Glass, Tape Pno, Bowed, MusicBox, Organ, Harp, Sub Bass*).
- **Arpeggiator & Permanent Chord Hold:** Works across `Analog 3` and all 12 voices (`Off, Arp Up, Arp Dn, Pendulum, Chord` + `Latch`).
- **5-Track Euclidean & Groove Sequencer (`SEQ`):** Per-track `LEN`, `HITS`, `ROT`, `DIV`, `PROB`, `EVERY`, plus **`SEQ › Groove`** (`ACCENT`, `GHOST`, `RATCHET`, and global `SWING`) on both the **Motif Synth** and **4 Percussion tracks**, with **8 Drum Kits** and timed **`Evolve`** (`10s` to `10m`).
- **1-Press Ergonomics & Built-in Contextual Help:**
  - **Top row (11 black keys):** 1-press quick selectors for the active page (11 voices, 8 Analog 3 patches, 5 Arp modes, 8 Drum Kits, 7 World categories, SEQ track select/mute).
  - **Bottom row (16 white keys):** Playable synth keyboard across `HOME`, `EDIT`, `ARP`, and `SEQ` (or live drum pads on `Perc Kits` and 1-press mutes on `GLO › Mixer`).
  - **Long-press `SEL` (> 0.45 s) on any page:** Opens the built-in on-screen contextual **HELP** card for that exact module.
- **Dual-Core DSP & Atomic A/B Flash Persistence:** Runs on both AC7911 cores with CRC-32 atomic Flash save (`SAVE`) and full anti-brick build checks.

---

## Build from Source

Requires the Jieli `pi32v2` toolchain (`~/.jieli/toolchain`) and `fw-AC79_AIoT_SDK`:

```bash
./build.sh
```

The verified `.fwsc` package is written to `build/omni.fwsc` (and copied to `build/sillage-1.3.fwsc` / `web-sim/sillage-1.3.fwsc`).

## Run the Local Hardware Simulator

```bash
./run-sim.sh 8765
# Open http://localhost:8765/?fw=sillage
```

## Flashing to an M-VAVE FM-1 (Linux)

Use **`m-flasher`** (do not use WebMIDI under Linux):

```bash
m-flasher flash web-sim/sillage-1.3.fwsc
```

---

## License & Credits

Licensed under **GPL-3.0-only** (see [LICENSE](LICENSE)). Built on the open-source FM-1 HAL, dual-drone engine, and `fm1-emu` ecosystem.
