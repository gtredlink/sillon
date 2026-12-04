# SILLAGE — Harmonic Ambient, Lo-Fi & OST Synthesizer for M-VAVE FM-1

**Sillage** is a custom standalone firmware (`.fwsc`) and local hardware simulator for the **M-VAVE FM-1**, designed for live improvisation and global sound design in **Ambient**, **Lo-Fi**, **Film OST**, and **Video Game Music**.

> **User Manuals:** [English Manual (SILLAGE_MANUAL_EN.md)](SILLAGE_MANUAL_EN.md) · [Manuel Français (SILLAGE_MANUAL.md)](SILLAGE_MANUAL.md)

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

## License, Credits & Open-Source Attribution

**Sillage** is free and open-source software licensed under the **GNU General Public License v3.0 only (`GPL-3.0-only`)** — see [LICENSE](LICENSE) and [LICENSING.md](LICENSING.md) for full file-by-file provenance and third-party license texts.

### Direct Code Origins & Libraries

| Component | Project & Author | License |
| :--- | :--- | :--- |
| **Base Firmware, Dual-Drone Engine, UI & Build System** | [Niagara Drift](https://github.com/evanyerburgh/niagara-drift) by Evan Yerburgh | GPL-3.0-only |
| **FM-1 HAL, Bootloader, LCD/USB/Storage/OTA & Tools** | [Felucca](https://github.com/hugelton/Felucca) & [felucca-bsp](https://github.com/hugelton/felucca-bsp) by Leo Kuroshita (@kurogedelic, Hügelton Instruments) & Charles Vestal | GPL-3.0-only / MPL-2.0 |
| **App Framework, Pressure Sensing, Safe Restore, Stack Checks & CPU1 Bring-Up** | [FoMni](https://github.com/charlesvestal/fm1-fomni), [X0X](https://github.com/charlesvestal/fm1-x0x), [MONK-1](https://github.com/charlesvestal/fm1-monk) / [Velo](https://github.com/charlesvestal/fm1-velocity), and [fm1-base](https://github.com/charlesvestal/fm1-base) by Charles Vestal (static stack tools by Henri David) | GPL-3.0-only / MPL-2.0 |
| **Dual-Core CPU1 Audio Worker** | [Melodee](https://github.com/keremimo/melodee) by Kerem Kilic (Ellic Studio) | MPL-2.0 |
| **Plaits Synth/Noise Engines, Rings Sympathetic Strings & `stmlib`** | [Mutable Instruments Eurorack](https://github.com/pichenettes/eurorack) & [stmlib](https://github.com/pichenettes/stmlib) by Émilie Gillet | MIT |
| **Plaits DSP Performance Optimizations** | [JamesOS](https://github.com/aarongrando/JamesOS) by aarongrando | GPL-3.0-only |
| **Stereo Delay & 8-Line Hadamard FDN Reverb Design** | [ChoralRootFM1](https://github.com/Quixotic7/ChoralRootFM1) by Quixotic7 | GPL-3.0-only |
| **WebAssembly Hardware Simulator (`web-sim/`) & `fm1-live` Emulator** | [fm1-emu](https://github.com/joakimeriksson/fm1-emu) by Joakim Eriksson | Open Source |
| **Build-Time AC79 Boot/Config Blobs** *(not committed in repo)* | [JieLi AC79 AIoT SDK](https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK) | Apache-2.0 |
| **UI Fonts & Icons** | Barlow Semi Condensed (SIL OFL 1.1) · [Phosphor Icons](https://github.com/phosphor-icons/core) (MIT) | SIL OFL 1.1 / MIT |
| **Sillage Engine (`sillage.h`, `sillage.c`), Analog 3, Harmonic Brain, 56 Worlds, Groove/Evolve, Mixer & Contextual Help** | Sillage by Damien (`gtredlink`) | GPL-3.0-only |

### Community & Conceptual Inspirations *(ideas only — no code copied)*

- **Aisling** — Inspiration for timed autonomous musical evolution (`Evolve` 10s–10min).
- **JIANT FM** — Inspiration for 1-press live layer mutes (`GLO › Mixer`) and per-track expressive groove controls (`Accent`, `Ghost`, `Ratchet`, `Swing`).
- **Groove OS** by Peter Gombos — Inspiration for running FM-1 firmwares directly in a web browser emulator.

*M-VAVE and FM-1 are trademarks of their respective owners. Sillage is an independent community firmware and is not affiliated with or endorsed by M-VAVE.*
