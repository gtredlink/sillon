# SILLAGE — Harmonic Ambient, Lo-Fi & OST Synthesizer for M-VAVE FM-1

**Sillage** is a custom standalone firmware (`.fwsc`) and local hardware simulator for the **M-VAVE FM-1**, designed for live improvisation and global sound design in **Ambient**, **Lo-Fi**, **Film OST**, and **Video Game Music**.

> **User Manuals:** [English Manual (SILLAGE_MANUAL_EN.md)](SILLAGE_MANUAL_EN.md) · [Manuel Français (SILLAGE_MANUAL.md)](SILLAGE_MANUAL.md)

---

## Highlights (v1.4)

- **100% Unified Sillage Look & Feel & 1-Engine = 1-Button Map:** Midnight-Ocean glass-card UI across all 26 screens — `HOME` (1/1 Sillage Cockpit) · `ENV` (1/8–8/8 All Drones: Mix/Pitch/Wave/Sub/Life/Noise/Pulse/Tune) · `EDIT` (1/3–3/3 Synth Voices / Analog 3 / Independent Analog 3 Osc) · `ARP` (1/1 Synth Arp & Chord) · `SEQ` (1/5–5/5 Harmony / Euclid `ALL` / Groove `ALL` / Perc Kits / Evolve 30s) · `LFO` (1/3–3/3) · `FX` (1/3–3/3) · `GLO` (1/3–3/3 Mixer / Sillage Cfg / MIDI·Clock).
- **Harmonic Brain & Smart Live Takeover:** 8 musical scales, 7 chord progressions, live `I–VII` chord steering, `HARM LOCK`, and automatic **Live Synth Takeover** (playing any white key or latching the Arpeggiator seamlessly yields the auto-melody to your hands while Drones & Drums keep playing).
- **56 Generative Worlds (7 Categories × 8):** `LO-FI`, `CINEMA`, `GAMES`, `AMBIENT`, `ELECTRO`, `WORLD`, and `FOCUS` — each selection rolls a fresh musical seed within the theme's DNA and automatically adapts Drones & FX to match the style.
- **Analog 3 (Independent 3-Oscillator Ladder Synth) + 12 Melodic Voices:** Independent Wave, Octave (`-2..+2`), Fine Tune, and Mix for `OSC 1 / OSC 2 / OSC 3`, 24 dB Ladder resonance, Drive, Glide, 8 instant patches, plus 12 additional melodic voices.
- **Arpeggiator & Permanent Chord Hold:** Works across `Analog 3` and all 12 voices (`Off, Arp Up, Arp Dn, Pendulum, Chord` + `Latch`).
- **5-Track Euclidean & Groove Sequencer (`SEQ`):** Single-track or **`ALL`** editing for `LEN, HITS, ROT, DIV, PROB, EVERY`, plus **`SEQ › Groove`** (`ACCENT, GHOST, RATCHET, SWING`), **8 Drum Kits**, and smooth instrument-by-instrument **`Evolve`** (default `30s`, target `ALL` or single track).
- **Full MIDI Clock Sync & Built-in Help:** Sample-accurate external MIDI Clock (`0xF8`) + Start/Continue/Stop (`0xFA/FB/FC`), toggleable on-screen shortcut hints (`GLO › Sillage Cfg`), and full-screen contextual **HELP** on long-press **`SEL`** (> 0.45 s).
- **Dual-Core DSP & Atomic A/B Flash Persistence:** Runs on both AC7911 cores with CRC-32 atomic Flash save (`SAVE`) and full anti-brick build checks.

---

## Build from Source

Requires the Jieli `pi32v2` toolchain (`~/.jieli/toolchain`) and `fw-AC79_AIoT_SDK`:

```bash
./build.sh
```

The verified `.fwsc` package is written to `build/omni.fwsc` (and copied to `build/sillage-1.4.fwsc` / `web-sim/sillage-1.4.fwsc`).

## Run the Local Hardware Simulator

```bash
./run-sim.sh 8765
# Open http://localhost:8765/?fw=sillage
```

## Flashing to an M-VAVE FM-1 (Linux)

Use **`m-flasher`** (do not use WebMIDI under Linux):

```bash
m-flasher flash web-sim/sillage-1.4.fwsc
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
