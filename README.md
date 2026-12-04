# SILLAGE — Harmonic Ambient, Lo-Fi & OST Synthesizer for M-VAVE FM-1

**Sillage** is a custom standalone firmware (`.fwsc`) and local hardware simulator for the **M-VAVE FM-1**, designed for live improvisation and global sound design in **Ambient**, **Lo-Fi**, **Film OST**, and **Video Game Music**.

> **User Manuals:** [English Manual (SILLAGE_MANUAL_EN.md)](SILLAGE_MANUAL_EN.md) · [Manuel Français (SILLAGE_MANUAL.md)](SILLAGE_MANUAL.md)

---

## Highlights (v1.6.0)

- **True Dual-Core AC7911 DSP (CPU0 + CPU1):** All of **Sillage** (5-track Euclidean/Groove sequencer + Analog 3 + 12 synth voices + 4-voice drums) runs in hardware parallel on **CPU1** alongside Rings Strings and Plaits, while **CPU0** handles the Dual Drones, Stereo Delay, Hadamard FDN Reverb, Master Limiter, and UI — eliminating CPU0 saturation and audio dropouts.
- **100% Unified Sillage Look & Feel (24 Screens, Max 5 Pages per Button):** Midnight-Ocean glass-card UI across every single screen, header, and popup — `HOME` (1/1 Sillage Cockpit) · `ENV` (1/5–5/5 All Drones: Mix, Wave, Sub, Life, Pulse — with Pitch/Reso, Noise/Color, Tuning/Stereo via `+SEL`) · `EDIT` (1/3–3/3 Synth Voices / Analog 3 / Independent Analog 3 Osc) · `ARP` (1/1 Synth Arp & Chord) · `SEQ` (1/5–5/5 Harmony / Euclid `ALL` / Groove `ALL` / Perc Kits / Evolve + Auto-Journey) · `LFO` (1/3–3/3) · `FX` (1/3–3/3) · `GLO` (1/3–3/3 Mixer / Sillage Cfg / MIDI·Clock).
- **Immediate & Simple Playability + Deep Customization:** Turn **`PRESETS`** on **any screen** to browse all **56 Generative Worlds** (with debounced, glitch-free ~1.6 s smooth Drone/FX crossfades), and play the **synth keyboard** (bottom row) across `HOME`, `EDIT`, `ARP`, `SEQ`, `FX`, `LFO`, and `GLO` with **Smart Live Takeover**.
- **Ambient Auto-Journey & Smooth Evolution (`SEQ 5 › Evolve`):** Progressive instrument-by-instrument seed evolution active by default (`30s`), single-track or `ALL` targeting, plus optional **`Auto-Journey`** (`Off / Cat / All`) to glide smoothly from World to World!
- **Analog 3 (Independent 3-Oscillator Ladder Synth) + 12 Melodic Voices:** Independent Wave, Octave (`-2..+2`), Fine Tune, and Mix for `OSC 1 / OSC 2 / OSC 3`, 24 dB Ladder resonance, Drive, Glide, 8 instant patches, plus 12 additional melodic voices.
- **Arpeggiator & Permanent Chord Hold:** Works across `Analog 3` and all 12 voices (`Off, Arp Up, Arp Dn, Pendulum, Chord` + `Latch`).
- **5-Track Euclidean & Groove Sequencer (`SEQ`):** Single-track or **`ALL`** editing for `LEN, HITS, ROT, DIV, PROB, EVERY`, plus **`SEQ › Groove`** (`ACCENT, GHOST, RATCHET, SWING`) and **8 Drum Kits**.
- **Full MIDI Clock Sync & Bilingual EN/FR Built-in Help:** Sample-accurate external MIDI Clock (`0xF8`) + Start/Continue/Stop (`0xFA/FB/FC`), toggleable on-screen shortcut hints (`GLO › Sillage Cfg`), and full-screen contextual **HELP** on long-press **`SEL`** (> 0.45 s) in **English (default) or French** (`SEL+K1` in `GLO › Sillage Cfg`).
- **HOME 2/2 — Layer Mix & Presence:** four live stems (`DRONES / SYNTH / DRUMS / FX`), one-press mutes, four volumes, and a `SEL`-held presence macro per stem (tone, melody density, drum dynamics, space) without leaving the cockpit.
- **ARP 2/2 — Arp Detail:** gate, 1–4× ratchet, accent and five chord voicings, plus a `Random` mode, on top of the classic Up/Down/Pendulum/Chord modes.
- **SEQ 5/5 — Finer Evolve:** separate melody, rhythm, harmony and timbre amounts, `Mutate / Reseed / Drift` modes, single-track or ALL targeting, and the same smooth 30 s default.
- **GLO 4/4 — Live Resources:** real-time CPU0/CPU1 load, RAM and pool use, battery voltage/charge, uptime and xruns on the FM-1 screen.
- **Atomic A/B Flash Persistence:** CRC-32 atomic Flash save (`SAVE`) with full anti-brick build checks.

---

## Screenshots (Actual 240×240 FM-1 Captures)

| Live Cockpit (`HOME`) | Drones Mix (`ENV 1/5`) | Analog 3 Osc (`EDIT 3/3`) | Built-in Help (`SEL` hold) |
| :---: | :---: | :---: | :---: |
| ![Sillage Cockpit](docs/screens/home.png) | ![Drones Mix](docs/screens/drones_mix.png) | ![Analog 3 Osc](docs/screens/analog3_osc.png) | ![Contextual Help](docs/screens/help.png) |

| Euclid (`SEQ 2/5`) | Groove (`SEQ 3/5`) | Evolve (`SEQ 5/5`) | Live Mixer (`GLO 1/4`) |
| :---: | :---: | :---: | :---: |
| ![Euclid](docs/screens/euclid.png) | ![Groove](docs/screens/groove.png) | ![Evolve](docs/screens/evolve.png) | ![Live Mixer](docs/screens/mixer.png) |

| Layer Mix (`HOME 2/2`) | Arp Detail (`ARP 2/2`) | Live Resources (`GLO 4/4`) | Fine Evolve (`SEQ 5/5`) |
| :---: | :---: | :---: | :---: |
| ![Layer Mix](docs/screens/home_layers.png) | ![Arp Detail](docs/screens/arp_detail.png) | ![Live Resources](docs/screens/resources.png) | ![Fine Evolve](docs/screens/evolve.png) |

---

## Build from Source

Requires the Jieli `pi32v2` toolchain (`~/.jieli/toolchain`) and `fw-AC79_AIoT_SDK`:

```bash
./build.sh --release 1.6.0
```

The verified `.fwsc` package is written to `build/omni.fwsc` (and, for a release build, to
`build/sillage-1.6.0.fwsc`). `run-sim.sh` copies the newest `build/sillage-*.fwsc` into `web-sim/` for the simulator.

## Run the Local Hardware Simulator

```bash
./run-sim.sh 8765
# Open http://localhost:8765/?fw=sillage
```

## Flashing to an M-VAVE FM-1 (Linux)

Use **`m-flasher`** (do not use WebMIDI under Linux):

```bash
m-flasher flash web-sim/sillage-1.6.0.fwsc
```

---

## License, Credits & Open-Source Attribution

**Sillage** is free and open-source software licensed under the **GNU General Public License v3.0 only (`GPL-3.0-only`)** — see [LICENSE](LICENSE) and [LICENSING.md](LICENSING.md) for full file-by-file provenance and third-party license texts.

### Lineage & Direct Code Origins

Sillage stands on a chain, not a single base: **Felucca** (the FM-1 platform, HAL, USB, loader, storage and installer)
→ **X0X / FoMni** (the platform reshaped for one instrument, the host simulator and the browser emulator) →
**Niagara Drift** (Sillage's direct base: dual drones, effects, scenes, UI and build) → **Sillage** (Harmonic Brain,
Worlds, Motif/Analog 3, Euclidean/Groove, Evolve, layers, resources page and the Sillage look). The full file-by-file
provenance is in [LICENSING.md](LICENSING.md).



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
- **Clipper / SLOOP** by isod89 — Inspiration for the Arp Detail page (gate, ratchet, accent, chord voicing), after Clipper's sequencer/arpeggiator workflow; no code copied.

*M-VAVE and FM-1 are trademarks of their respective owners. Sillage is an independent community firmware and is not affiliated with or endorsed by M-VAVE.*
