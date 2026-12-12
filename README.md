# SILLON — Turn Your M-VAVE FM-1 into a Living Ambient, Lo-Fi & Cinematic Sound Machine

> **Try it online:** [website](https://gtredlink.github.io/) · [native browser demo](https://gtredlink.github.io/sillon-demo/) · [downloads](https://gtredlink.github.io/#firmwares)
>
> **Name:** previously **Sillage**; renamed to **Sillon** after discovering that a similar FM-1 firmware name already existed.

<p align="center">
  <img src="docs/screens/splash.png" alt="Sillon Firmware Splash Logo" width="240" height="240" />
</p>

**Pick a World. Press Play. Shape the atmosphere in real time.**

**Sillon** is a custom standalone dual-core synthesizer firmware (`.fwsc`) and local hardware simulator for the **M-VAVE FM-1**, crafted for effortless live improvisation and deep sound design across **Ambient**, **Lo-Fi**, **Film OST**, **Video Game Music**, **Electro**, **World**, and **Focus**.

No menu diving to start making music: a single turn of **`PRESETS`** morphs smoothly into any of **72 handcrafted generative Worlds** — complete with canonical genre tempos, per-World musical keys & Plaits textures, 14 chord progressions, 13 studio/club drum kits, and a **Harmonic Brain** that keeps every note, bassline, chord, arpeggio, and percussion hit musically locked together. Then dive as deep as you want: independent 3-oscillator virtual-analog synthesis, dedicated Bass Line sculpting (`EDIT 4/4`), Euclidean & groove sculpting, live 5-stem mutes (`DRONES / SYNTH / DRUMS / FX / BASS`) & hit-dispersion macros, autonomous musical evolution, Master Bus `FX 3/3 › Live FX`, and real-time dual-core telemetry.

> **User Manuals:** [English Manual (SILLON_MANUAL_EN.md)](SILLON_MANUAL_EN.md) · [Manuel Français (SILLON_MANUAL.md)](SILLON_MANUAL.md) · [Site manual — current pages](docs/manual/index.md)
>
> **Musical brief & sources:** [Style & Form Guide](docs/SILLON_STYLE_GUIDE.md) — the rules behind each World family and the long-form director.
>
> **Development note:** Sillon is proudly **vibecoded with Gemini Neon** (AI-assisted bare-metal C/DSP & UI development), steered by ear on real M-VAVE FM-1 hardware and backed by automated host & audio tests.

---

## Support

<a href="https://ko-fi.com/damienc91"><img src="https://ko-fi.com/img/githubbutton_sm.svg" alt="Support me on Ko-fi" height="30"></a>

If Sillon made your FM-1 sing, you can leave a tip at [ko-fi.com/damienc91](https://ko-fi.com/damienc91). Every tip is a tiny loan from your coffee budget to my compiler budget; the compiler is grateful, the coffee is not.

## Why Sillon?

- **Instant Inspiration, Zero Friction:** 72 generative Worlds across 8 pure categories (*Lo-Fi, Cinema, Games, Ambient, Electro, World, Focus, Groove*) — each with its own canonical musical key, Plaits Drone timbre, 14 chord progressions, and genre-authentic drum & bass grooves — with click-free ~1.6 s smooth Drone & FX crossfades from **any screen**.
- **ChoralRoot-Union Chord-Locked Bass & Melodic Engine (`v2.0.0`):** On all rhythmic/melodic Worlds, an independent warm sub/analog **Bass Voice** (`EDIT 4/4 › Bass Line` + dedicated **`BASS`** stem mute in `HOME 2/3 › Layers` and `GLO 1/4 › Mixer`) plays 6 genre-specific grooves (*Walking Jazz, Electro Octaves, Bossa Root-5th, Dub One-Drop, Club Syncopation, Games Pickup*) while Lead melodies follow 2-bar Antecedent/Consequent arcs with strong-beat **Chord-Union Lock** onto the active Bass chord — zero harmonic drift, full musical variance. Pure **Ambient & Focus** keep their serene contemplative contour engine.
- **Ergonomic Long-Form Director (`HOME 3/3`):** Redesigned Midnight-Ocean layout with a top **Hero Section Card** (Form badge, active Section, `> NEXT`, `BAR X/Y` & progress bar), live **`AUTO ARP`** and **`VARIATION %`** status pills, and **2×2 bipolar center-zero bias meters** (`-50..+50`) for `ENRGY / DRUMS / SYNTH / MELOD`, plus one-bar phrase breaths and section skip.
- **Independent per-part streams:** harmony, motif, kick, snare, hat, perc, arp and sound each derive from the World seed (`000000–999999`, `SEQ 1/6 › Harmony`) and a role-specific hash, so mutating one part cannot move another.
- **One harmonic frame for Bass, Motif and Arp (`SEQ 1/6`, `ARP`):** chords are measured in semitones (root, third, fifth, seventh) and found back in the chosen scale, so pentatonic, Hirajoshi and whole-tone Worlds stay consonant; progression degrees are mapped by pitch class, the bass/drone root and the melody move together, and the arpeggiator uses the same chord tones as the generated line.
- **Tight electronic drums (`Games`/`Electro`):** no random ghost notes, ratchets or dropped steps on kick/snare/hat; Game Cyber gets a clean 808 pattern (four-on-the-floor, 2 & 4 snare, eighth hats, two perc accents).
- **AUTO ARP sparse accompaniment (`HOME 3/3`, top key 7):** on sparse non-Ambient phrases (`<= 4` hits), long Motif rests are filled by a quiet chord-tone arpeggio without stealing voices from active arpeggiated leads.
- **Reproducible World Seed (`SEQ 1/6`):** Each World carries a `000000–999999` seed (`SEL + K2` on Harmony). Same World + same seed = the same melody, chords, drum pockets and sound variations; selecting a new World rolls the next take, and the seed is saved with the session.
- **Cinematic, Orchestral & Club Phrase Composer:** **72 generative Worlds across 8 pure categories** (*Lo-Fi, Cinema, Games, Ambient, Electro, World, Focus, Groove* — booting on the mystical **`Amb Mist`**), **per-theme swing, orchestral articulation (legato/tenuto/marcato note lengths), velocity-to-timbre expression, and subtle conductor *rubato*** — plus **13 distinct Studio & Club Drum Kits** (*LoFi Tape, Analog 808, 909 Club, Trap 808, Dub/DnB, Acoustic, AfroPerc, Jazz Brush, Dark Dub, OST Wood, Micro IDM, Chip 8-Bit, Cine Taiko*), a **6-oscillator bronze Hi-Hat**, dual-mode acoustic Snare, and **per-element Drum Tuning (`±24 st`, Decay, Volume)** on **`SEQ 4/6 › Perc Kits`**.
- **True 50/50 Adaptive Dual-Core AC7911 DSP & Master Bus `FX 3/3 › Live FX`:** Both 240 MHz cores work in hardware parallel — **CPU0** renders the dual atmospheric drones, Master Live FX, limiter, and 60 fps Midnight-Ocean UI while **CPU1** renders the entire Sillon synth/bass/sequencer/drum engine **plus** the Stereo Delay, 8-line Hadamard FDN Reverb, and Plaits engines. **`FX 3/3 › Live FX`** provides **8 momentary multi-finger Master Punch-In FX** (*LP Sub, HP Drop, Crush, Chop 16, Chop 8T, Pump, Drive, DubWash* on `TOP 1..8`, plus `Latch`/`Reset`) and 4 Color FX knobs processing the **entire master mix** at < 1 % CPU. Real-time independent `CPU0` / `CPU1` telemetry lives on **`GLO 4/4 › Resources`**.
- **Live 5-Stem Control & Real Hit-Dispersion (`HOME 2/3 › Layers`):** Mute/unmute `DRONES`, `SYNTH`, `DRUMS`, `FX`, and **`BASS`** (`TOP 1..5`, plus `Solo Syn+Bas` / `Solo Drm+Bas` on `TOP 8..9`, Bass Level/Tune on left encoders) in one press, and sculpt **real presence & density** directly on `K1–K4` — smoothly thinning or thickening Euclidean melody and drum hits from sparse atmospheric air (`0`) to dense lively grooves (`100`), with volumes on `SEL + K1–K4`. The `DRUMS` presence edits the real Euclid `HITS` of KICK/SNARE/HAT/PERC, so the values match `SEQ 2/6 › Euclid` exactly.
- **Analog 3 (Independent 3-Oscillator Ladder Synth) + 23 Melodic & Bass Voices (24 Total) + `EDIT 4/4 › Bass Line`:** Shape `OSC 1 / OSC 2 / OSC 3` independently (Wave, Octave `-2..+2`, Fine Tune, Mix) through a lush 24 dB Ladder filter with Drive & Glide, dial Bass Line Level/Tune (`±12 st`)/Tone/Decay on `EDIT 4/4`, or pick from all 24 balanced voices (*Wobble, FM Bass, Acid 303, Reese, HouseStb, Choir, Sitar, Wurlitz, Tape Piano, Bowed Strings, Cello, CS Brass, Kalimba, Glass, Harp, Music Box, Organ, Chip OST, Sub Bass, FM Bell...*) via `EDIT 1/4` (`TOP 1..11` cycles both banks) — always playable on the bottom keyboard with **Smart Live Takeover**.
- **Deep Arpeggiator & Chord Engine (`ARP 1/2 & 2/2`):** **10 algorithms** (*Off, Up, Down, Pendulum, Chord, Random, Convergence, Divergence, Converge→Diverge, Bass-Pedal Thumb*), Latch, Rate, Span, plus **Gate, Ratchet (1–4×), Accent, and 5 Chord Voicings** (*Open, Triad, 7th, Sus2, Octaves*) across `Analog 3` and all 24 voices.
- **13 Studio & Club Drum Kits + 5-Track Euclidean / Groove Sequencer (`SEQ`):** 13 genre-authentic drum kits (*LoFi Tape, Analog 808, 909 Club, Trap 808, Dub/DnB, Acoustic, AfroPerc, Jazz Brush, Dark Dub, OST Wood, Micro IDM, Chip 8-Bit, Cine Taiko*), single-track or **`ALL`** Euclidean editing, `ACCENT / GHOST / RATCHET / SWING`, and **timed `Evolve`** (10 s–10 min, `Mutate / Reseed / Drift`, independent `MEL / RHY / HARM / TMBR` amounts, a **`GRAVITY`** that keeps mutations near the core, an eight-take seed memory that never repeats a recent World, and optional `Auto-Journey`).
- **Cohesive 100% Sillon Interface & Built-in Bilingual Help:** Unified Midnight-Ocean glass-card UI across every screen, sample-accurate external **MIDI Clock Sync (`0xF8 / FA / FB / FC`)**, atomic CRC-32 A/B Flash save (`SAVE`), and full-screen contextual **EN/FR Help** on long-press **`SEL`** (> 0.45 s).

---

## Real 240×240 FM-1 Captures (`v2.0.2`)

| Live Cockpit (`HOME 1/3`) | 5-Stem Layers (`HOME 2/3`) | Director (`HOME 3/3`) | Bass Line (`EDIT 4/4`) |
| :---: | :---: | :---: | :---: |
| ![Sillon Cockpit](docs/screens/home.png) | ![5-Stem Layers](docs/screens/home_layers.png) | ![Director](docs/screens/director.png) | ![Bass Line](docs/screens/bass_line.png) |

| Master Live FX (`FX 3/3`) | Harmony (`SEQ 1/6`) | Euclid (`SEQ 2/6`) | Fine Evolve (`SEQ 5/6`) |
| :---: | :---: | :---: | :---: |
| ![Master Live FX](docs/screens/live_fx.png) | ![Harmony](docs/screens/harmony.png) | ![Euclid](docs/screens/euclid.png) | ![Fine Evolve](docs/screens/evolve.png) |

| Analog 3 Osc (`EDIT 3/4`) | Arp Detail (`ARP 2/2`) | Live Resources (`GLO 4/4`) | Built-in EN/FR Help (`SEL`) |
| :---: | :---: | :---: | :---: |
| ![Analog 3 Osc](docs/screens/analog3_osc.png) | ![Arp Detail](docs/screens/arp_detail.png) | ![Live Resources](docs/screens/resources.png) | ![Contextual Help](docs/screens/help.png) |

---

## Quick Start

### 1. Try It Instantly in Your Browser (Local Hardware Simulator)

```bash
./run-sim.sh 8765
# Open http://localhost:8765/?fw=sillon
```

### 2. Flash to Your M-VAVE FM-1 (Linux)

Use **`m-flasher`** *(recommended on Linux instead of WebMIDI)*:

```bash
m-flasher flash build/sillon-2.0.2.fwsc
```

### 3. Build from Source

Requires the JieLi `pi32v2` toolchain (`~/.jieli/toolchain`) and `fw-AC79_AIoT_SDK`:

```bash
./build.sh --release 2.0.2
```

The verified `.fwsc` package (with automatic `.ram_text`, no-soft-double, RAM/pool/spare headroom, static stack depth, and HAL-only anti-brick checks) is written to `build/sillon-2.0.2.fwsc`.

### 4. Branches, tags & releases

- **`develop`** is where features and fixes land. Its host tests and scenarios run on every push.
- **`master`** is the release branch. A release is a reviewed merge from `develop`, then an annotated tag.
- **`vX.Y.Z`** tags build and sign the `.fwsc` package in GitHub Actions (`release.yml`) and publish the release.
  Tags are created only on `master`, never on a feature branch. The old `main` branch is kept as-is; new work uses
  `develop` → `master`.

See [`docs/RELEASING.md`](docs/RELEASING.md) for the exact commands and the pre-release checklist.

---

## License, Credits & Open-Source Attribution

**Sillon** is free and open-source software licensed under the **GNU General Public License v3.0 only (`GPL-3.0-only`)** — see [LICENSE](LICENSE) and [LICENSING.md](LICENSING.md) for full file-by-file provenance and third-party license texts.

### Lineage & Direct Code Origins

Sillon stands on the shoulders of an open-source FM-1 lineage: **Felucca** (FM-1 hardware HAL, USB, bootloader, atomic storage, installer) → **X0X / FoMni** (single-instrument app framework, host simulator, browser emulator) → **Niagara Drift** (Sillon's direct codebase base: dual drones, effects, scenes, UI & build system) → **Sillon** (Harmonic Brain, 72 Worlds, Analog 3 & 23 synth/bass voices, 13 studio/club drum kits, dedicated Bass Line & ChoralRoot-Union lock, Master Live FX, Euclidean/Groove/Evolve engines, dual-core Sillon+FX offload, 5-stem live presence/mutes, resources monitor, bilingual help & Midnight-Ocean UI — vibecoded with Gemini Neon). See [LICENSING.md](LICENSING.md) for the complete file-by-file audit.

| Component | Project & Author | License |
| :--- | :--- | :--- |
| **Base Firmware, Dual-Drone Engine, UI & Build System** | [Niagara Drift](https://github.com/evanyerburgh/niagara-drift) by Evan Yerburgh | GPL-3.0-only |
| **FM-1 HAL, Bootloader, LCD/USB/Storage/OTA & Tools** | [Felucca](https://github.com/hugelton/Felucca) & [felucca-bsp](https://github.com/hugelton/felucca-bsp) by Leo Kuroshita (@kurogedelic, Hügelton Instruments) & Charles Vestal | GPL-3.0-only / MPL-2.0 |
| **App Framework, Pressure Sensing, Safe Restore, Stack Checks & CPU1 Bring-Up** | [FoMni](https://github.com/charlesvestal/fm1-fomni), [X0X](https://github.com/charlesvestal/fm1-x0x), [MONK-1](https://github.com/charlesvestal/fm1-monk) / [Velo](https://github.com/charlesvestal/fm1-velocity), and [fm1-base](https://github.com/charlesvestal/fm1-base) by Charles Vestal (static stack tools by Henri David) | GPL-3.0-only / MPL-2.0 |
| **Dual-Core CPU1 Audio Worker** | [Melodee](https://github.com/keremimo/melodee) by Kerem Kilic (Ellic Studio) | MPL-2.0 |
| **Plaits Synth/Noise Engines, Rings Sympathetic Strings & `stmlib`** | [Mutable Instruments Eurorack](https://github.com/pichenettes/eurorack) & [stmlib](https://github.com/pichenettes/stmlib) by Émilie Gillet | MIT |
| **Plaits DSP Performance Optimizations** | [JamesOS](https://github.com/aarongrando/JamesOS) by aarongrando | GPL-3.0-only |
| **Stereo Delay & 8-Line Hadamard FDN Reverb Design** | [ChoralRootFM1](https://github.com/Quixotic7/ChoralRootFM1) by Quixotic7 | GPL-3.0-only |
| **WebAssembly Hardware Simulator (`web-sim/`) & `fm1-live` Emulator** | [fm1-emu](https://github.com/joakimeriksson/fm1-emu) by Joakim Eriksson (`LICENSES/MIT-fm1-emu.txt`, `web-sim/LICENSE`) | MIT |
| **Build-Time AC79 Boot/Config Blobs** *(not committed in repo)* | [JieLi AC79 AIoT SDK](https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK) | Apache-2.0 |
| **UI Fonts & Icons** | Barlow Semi Condensed (SIL OFL 1.1) · [Phosphor Icons](https://github.com/phosphor-icons/core) (MIT) | SIL OFL 1.1 / MIT |
| **Sillon Engine, Dual-Core Sillon+FX Offload, Analog 3, 72 Worlds, 24 Voices, 13 Kits, Master Live FX, Groove/Evolve, 5-Stem Presence/Mutes, Resources Monitor & Bilingual Help** | Sillon by `gtredlink` *(vibecoded with Gemini Neon)* | GPL-3.0-only |

### Community & Conceptual Inspirations *(ideas only — no code copied)*

- **[Aisling](https://github.com/stephencummins/fm1-aisling)** by Stephen Cummins — Inspiration for timed autonomous musical evolution (`Evolve` 10 s–10 min).
- **[JIANT FM](https://github.com/juanjiant-bit/JIANT)** by juanjiant-bit — Inspiration for 1-press live layer mutes, expressive per-track groove controls (`Accent`, `Ghost`, `Ratchet`, `Swing`), and momentary performance punch-in FX (`FX 3/3 › Live FX`).
- **[ChoralRootFM1](https://github.com/Quixotic7/ChoralRootFM1)** by Quixotic7 — Conceptual inspiration for Bass-Union / chord-locked bass & melodic harmony cohesion (in addition to the stereo delay & 8-line FDN reverb design credited above).
- **[Clipper](https://github.com/isod89/clipper-fm1) / SLOOP** by isod89 — Inspiration for detailed arpeggiator controls (`Gate`, `Ratchet`, `Accent`, `Voicing`).
- **[Groove OS](https://www.groove-os.com/)** by Peter Gombos — Inspiration for running FM-1 firmwares directly in a web browser emulator.
- **Stylophone CPM DS-2** — Conceptual dual-drone control-map inspiration inherited from Niagara Drift.

*M-VAVE, FM-1, SMK-37, Moog, Minimoog, Matriarch, Roland, TR-808, TR-909, TB-303, SP-404, Yamaha, DX7, CS-80, Wurlitzer, Omnichord, Stylophone, Mutable Instruments, and all referenced artists/composers/works are trademarks or intellectual property of their respective owners, mentioned purely to describe synthesis styles and musical genres. Sillon contains **zero** third-party audio samples, ROMs, or copyrighted melodies (100% real-time procedural DSP) and is an independent community firmware not affiliated with or endorsed by any of them.*
