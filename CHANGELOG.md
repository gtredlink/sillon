# Changelog

## Sillon 2.1.0 (2026-12-14)

### Added

- **LED Brightness & Black-Case Backlight (`GLO 5/5 › LEDs`):** new dedicated LED settings page with fine-grained control (`±2%` slow / `±5%` fast) over Master ceiling (`K1`), idle panel button backlight (`K2`, **defaults to 15 %** so `FX`, `SEL`, `ENV`, `LFO`, `EDIT`, `GLO`, `HOME`, `SAVE`, `ARP`, `SEQ`, `REC`, `OCT-`, `OCT+` stay readable on black FM-1 units), idle keyboard backlight (`K3`), active LED level (`K4`), independent active Button/Key trims (`SEL+K1/K2`), animation/pulse depth (`SEL+K3`), and anti-flicker PWM floor (`SEL+K4`: `SAFE` ≥ 114 Hz vs `RAW` ultra-low).
- **6 Instant LED Presets (`TOP 1..6` / top-left encoder):** `BLACK` (default), `STUDIO`, `NIGHT`, `STAGE`, `CLASSIC` (dark idle buttons), and `STEALTH` (all LEDs off), plus quick toggles (`TOP 8..10`).
- **Persistent Flash State (`v23 → v24`):** all LED settings are saved in `OBJ_SILLON` across reboots and preserved when switching Worlds, with safe backward-compatible migration from older saves.

## Sillon 2.0.4 (2026-12-12)

### Fixed

- **Filtered noise on low notes:** ported Niagara Drift 0.4.2's make-up table. Filtered noise around MIDI 48–66 no longer sits 6–10 dB over the white-pink reference or clips at high Noise; it is within 0–4 dB of white-pink, with at most 0.3 % clipped.
- **USB recording over the speaker:** while the FM-1 plays on its speaker, USB audio now records the **full sound before the speaker's ~120 Hz low cut**, instead of the filtered speaker output. Headphones still record what is heard.

## Sillon 2.0.3 (2026-12-12)

### Changed

- **Percussion presence in the presets:** quiet percussion beds (level below 55) are lifted by 8 points, and Ambient Worlds by 12 — `Amb Mist`, `Amb Space`, `Amb Ocean` and the other ambient presets now sit better in the mix. Loud genres keep their curated balance.

## Sillon 2.0.2 (2026-12-12)

### Fixed

- **USB product name:** the descriptor now reports **Sillon FM-1** instead of the old **Sillage FM-1**, so m-flasher, MIDI port lists and USB browsers show the current name. No audio, sequencing or UI behaviour changed.

## Sillon 2.0.1 (2026-12-09)

Project renamed from **Sillage** to **Sillon** — repository, package, firmware UI, manuals, website and Firmware Hub card — to avoid a name collision with an unrelated FM-1 firmware of the same short name. No DSP, sequencing or UI behaviour changed; v2.0.1 is the first release under the new name.

## Sillon 2.0.0 (2026-12)

First **v2.0.0** major public-ready release — consolidating the complete architecture, DSP, musicality, ergonomics, and licensing overhaul:

- **Memory, Flash & Dual-Core Architecture:** Relocated `OBJ_SILLON` to `0xA0000` (fixing real-hardware `SAVE` persistence + backup/restore), purged orphaned `Strings` (`-DOM_NO_STRINGS=1`) for **+13.9 KB free RAM** (`85.9 / 99.8 KB`), **-4.8 KB `.ram_text`**, **+3.1 KB `.pool`**, **+1.5 KB `.spare`**, doubled IRQ stack margin (`5.25 KiB`), upgraded CPU1 FX chunking to full 256-sample blocks, and hardened `v21/v22 → v23` state migration + `sil_h` FNV-1a write skipping.
- **Audio Engine & Musical Cohesion:** **72 distinct Worlds** across 8 pure categories with per-World canonical keys, Plaits Drone I engines, **14 chord progressions**, **ChoralRoot-Union** strong-beat Lead-to-Bass lock with 2-bar Antecedent/Consequent phrasing, **24 balanced zero-DC synth/bass voices** (1.98× RMS spread), **13 true studio/club drum kits** (*incl. dedicated 909 Club, Trap 808, Dub/DnB, Acoustic & AfroPerc*), genre-authentic drum & bassline grooves, and pop-free **Master Bus `FX 3/3 › Live FX`**.
- **Global QoL & 5-Stem Control:** Dedicated **`EDIT 4/4 › Bass Line`** (*Level, Tune ±12 st, Tone, Decay*), independent **`BASS` stem (`SIL_LAY_BASS`)** in `HOME 2/3 › Layers` and `GLO 1/4 › Mixer`, full hands-on `SEQ 1/6 › Harmony`, 24-voice cycling TOP bank on `EDIT 1/4`, decoupled `User Seq` playhead/cursor, `ui.sig[2]` dirty-hash LCD optimization, and refreshed EN/FR contextual help cards.
- **Licensing & Attribution (`LICENSING.md`, `LICENSES/`):** Full file-by-file provenance, verbatim MIT license for `web-sim/` (`fm1-emu` by Joakim Eriksson), complete upstream & conceptual inspiration credits, and automated host/DSP/migration test suite (`tests/host/sillon_test.c`).

## Sillon 1.9.19 (2026-12)

- **Chantier 1 — Flash Save Reliability, +13.9 KB Free RAM & Dual-Core Cleanliness (`storage.c`, `main.c`, `app.ld`, `build.py`, `drone_strings.c`, `drone_fx.c`, `project.c`):**
  - **Fixed `SAVE` Flash Persistence on Real Hardware:** Relocated `OBJ_SILLON` from `0x95000` (outside `FL_DATA_LO = 0x97000`, which caused `rc=-8` write failures) to **`0xA0000`**, and added `OBJ_SILLON` to `APP_BACKUP_OBJS` for full backup/restore coverage.
  - **Purged Orphaned `Strings` Engine (`-DOM_NO_STRINGS=1`) & Full-Block CPU1 FX:** Recovered **+13,916 B free RAM** (`97.9 → 85.9 KB / 99.8 KB`), **-4,704 B `.ram_text`**, **+3,112 B `.pool`**, and **+1,544 B `.spare`**, eliminated ghost CPU1 FX offload blocking, and upgraded `FX_C1_CH` from `64 → 256` samples (eliminating LFO aliasing & smoothing distortion).
  - **Doubled IRQ Stack Margin & Hardened State Migration (`v21 → v23`):** Expanded IRQ stack from `4.25 → 5.25 KiB` (`2,188 B` static margin), added FNV-1a `sil_h` hash to skip redundant Flash erases, and guarded `v21/v22 → v23` state loads so `fx_width` never collapses to mono (`0`) and `b_level/b_tone/b_decay` always initialize cleanly.
- **Chantier 2 — 5 True New Drum Kits, Balanced 24-Voice Engine & Pop-Free Master Live FX (`sillon.h`, `sillon.c`):**
  - **5 Dedicated Drum Kit DSP Engines:** Implemented authentic Kick/Snare/Hat/Perc synthesis for **`909 Club`**, **`Trap 808`**, **`Dub/DnB`**, **`Acoustic`**, and **`AfroPerc`** (djembe, clave rim, shaker & tuned conga).
  - **Zero-DC & ±1.5 dB 24-Voice Balance:** Replaced half-wave rectified `Reese` sub with true `-1 oct` zero-DC sine, centered `Chip`/`Acid`/Pulse waves, added `VOICE_GAIN[24]` + Ladder resonance makeup (24-voice RMS ratio reduced to **1.98×**), made `HouseStb` chord-aware (Major vs Minor 3rd), and hardened ISR concurrency (`sil_busy` guard + compiler barriers).
  - **Pop-Free & Free-Running Master Live FX:** Fixed `Wobble`, `Pump`, `Chop 16`, and `Chop 8T` to run smoothly even when `!sil.run`, and added SVF reset + 3 ms crossfade on LP↔HP mode transitions.
- **Chantier 3 — Musical Variety Across 72 Worlds & ChoralRoot-Union Lead Lock (`sillon.c`, `ui.c`):**
  - **Per-World Key, Drone Timbre & 14 Chord Progressions:** Added canonical musical keys `SIL_WORLD_KEY[72]`, per-World Plaits Drone I engines & rhythmic Drone Pulse, expanded progressions from `7 → 14` (`Andalus`, `RoyalRd`, `Dorian`, `Phryg`, `NeoSoul`, `Pop80s`, `Bossa`), and enabled 2-bar harmonic breathing (`cbars = 2`).
  - **Authentic Genre Drum & Bass Grooves:** Added non-symmetric genre drum masks (*Boom-Bap, Liquid DnB, UK Garage 2-Step, Dark Trap, Dubstep, Mid Dub One-Drop, Bossa Clave, Lo-Fi*) with automatic Bar-4/8 turnaround fills, plus 6 genre-specific Bassline grooves (*Walking Jazz, Electro Octaves, Bossa Root-5th, Dub One-Drop, Club Syncopation, Games Pickup*).
  - **ChoralRoot-Union Melodic Cohesion:** Upgraded Lead phrasing with 2-bar Antecedent/Consequent arcs and strong-beat Chord-Union Lock (strong beats lock strictly to consonant tones of the active Bass chord, downbeats lock to Kick+Bass, while weak beats carry expressive genre melody & A/A'/B/Cadence variance).
- **Chantier 4 — Global QoL UI/UX, Independent `BASS` Stem in `Layers` & `Mixer`, and Bilingual Help Polish (`ui.c`, `look.c`):**
  - **Independent `BASS` Stem (`SIL_LAY_BASS`) Everywhere:** Added **`TOP 5: Mute Bass`** (plus `TOP 8: Solo Syn+Bas`, `TOP 9: Solo Drm+Bas`, `EN_SELECT: Bass Level`, `EN_ALGO: Bass Tune`, and 5th status bar) to **`HOME 2/3 › Layers`**, and **`BOT 13: Mute Bass`** to **`GLO 1/4 › Mixer`**, completely decoupled from `SYNTH` mute.
  - **Global Ergonomics & Display Polish:** Fixed `ENV 1/5` + `SEL` Drone Pitch/Reso & `ENV 5/5` + `SEL` 440 Hz Tune; `EDIT 1/4` `TOP 1..11` now cycles all **24 voices** with LED feedback; decoupled `User Seq` playhead from edit cursor with step-record auto-advance; added `"FX LATCH"` / `"SEQ STOP"` header pills, truthful `EDIT 4/4` Bass status badge, `ui.sig[2]` dirty-hash check (zero wasted 60 Hz SPI blits), and refreshed all 22 FR/EN help cards without text clipping.
  - **New Host Test Coverage (`tests/host/sillon_test.c`, `project_test.c`, `storage_test.c`):** Automated verification of all 72 Worlds, 24 voices, 13 drum kits, Master Live FX, `SIL_LAY_BASS` isolation, `0xA0000` Flash window, and `v21 → v23` migration.

## Sillon 1.9.18 (2026-12)

- **New `EDIT 4/4 › Bass Line` (Dedicated Bass Line Tuning & Sculpting, `sillon.h`, `sillon.c`, `ui.c`, `look.c`):**
  - Added full control over the chord-locked Bass voice (`bvoice`): **`K1: LEVEL`** (`0–100`, `0` = muted), **`K2: TUNE`** (`-12..+12` semitones), **`K3: TONE`** (`0` deep sub sine ↔ `100` growling analog saw + LP cutoff), and **`K4: DECAY`** (`0–100`, `0.33×..3.0×` envelope length).
  - **`TOP 1..5`** jump directly to `-12 / -7 / 0 / +7 / +12 st`, **`TOP 6..8`** select `Deep Sub / Punchy / Growl Saw`, **`TOP 9`** mutes/unmutes Bass, **`TOP 10`** resets Bass, and **`OCT-` / `OCT+`** jump ±1 octave.

## Sillon 1.9.17 (2026-12)

- **Full Hands-On Melody & Harmony Control on `SEQ 1/6 › Harmony` (`ui.c`, `look.c`):**
  - Replaced duplicate `BPM`/`ENERGY` knobs on `SEQ 1/6 › Harmony` with direct 1-hand Melody & Harmony controls: **`K1: LEVEL`** (`SEL: +BARS`), **`K2: SCALE`** (`SEL: +SEED`), **`K3: MELODY`** contour (`SEL: +PROG`), and **`K4: DENS`** melody density (`SEL: +TONE`).
  - Left encoders now control **`CHORD PROG`** (top-left) and **`SYNTH VOICE` (1–24)** (mid-left), **`OCT-`/`OCT+`** directly transpose the Lead octave (`-2..+2`), and **`TOP 1..11`** provide live chords `I–VII`, `AUTO`, `LOCK`, `MUTE MELODY`, and `RUN/STP`.

## Sillon 1.9.16 (2026-12)

- **Master Bus `FX 3/3 › Live FX` on the Entire Mix (`sillon.c`, `drone.c`):**
  - Moved `sil_master_live_fx()` onto the **complete master bus** (`mixl`/`mixr` right before `blk_tail`, covering Drones + Reverb + Delay + Synth + Bass + Drums together) with bolder DJ filter sweeps (`LP Sub` ~310 Hz / `HP Drop` ~2.5 kHz), heavier `Crush`, razor-sharp `Chop 16` / `Chop 8T` gates, deeper `Pump`, thicker `Drive`, and resonant `DubWash`. Every momentary key hold on `TOP 1..8` and every `K1..K4` turn now unmistakably transforms the entire track.
- **Fixed High-Pitched 1 kHz Laser-Beep on `909 Club` / `Dub/DnB` / `Acoustic` Perc Toms (`sillon.c`):**
  - Root-caused via live FM-1 USB audio capture: `SIL_KIT_909`, `SIL_KIT_DNB`, and `SIL_KIT_ACOUST` fell into the high-octave `PERC` fallback branch (sweeping up to `1070 Hz`), causing sharp metallic beeps on *Bass House*, *UK Garage*, *Techno 909*, and *FrenchFunk*. Clamped all analog/acoustic toms strictly to true drum register (`MIDI 36..53`, `65..175 Hz`), Afro congas to `MIDI 44..60`, and Trap cowbell to `MIDI 56..66`.

## Sillon 1.9.15 (2026-12)

- **New `FX 3/3 › Live FX` (Momentary Multi-Finger Punch-In FX + Color FX, < 1 % CPU) Replacing `Strings` (`sillon.h`, `sillon.c`, `ui.c`, `look.c`):**
  - Removed CPU-heavy `Strings` from the `FX` button (no more CPU overload when turning `MIX`) and replaced `FX 3/3` with an ultra-light live performance FX rack inspired by JIANT FM / SP-404:
  - **8 Momentary Multi-Finger Punch-In FX (`TOP 1..8`, active while held — or hands-free via `TOP 9: Latch`):** `1: LP Sub`, `2: HP Drop`, `3: Crush` (8-bit decimator), `4: Chop 16` (1/16 trance gate synced to bar), `5: Chop 8T` (1/8T triplet stutter), `6: Pump` (4/4 French Touch sidechain), `7: Drive` (warm tape saturation), and `8: DubWash` (instant dub reverb wash). `TOP 10` resets all FX; `K1..K4` dial permanent `CRUSH`, bipolar DJ `FILT` (`+RESO`), `PUMP` (`+WIDTH`), and `DRIVE` (`+RESET`).
- **Deeper Sub-Heavy `Wobble` on `Bass House` & `Dubstep` + Tighter `Analog 808` Kick (`sillon.c`):** Clamped `Wobble` strictly to deep bass register (`A1..C3`), lowered its Ladder cutoff sweep into the warm low-mid (`<= 0.26`) with heavier sub blend (`0.72`), and tightened `Analog 808` kick decay/drive.

## Sillon 1.9.14 (2026-12)

- **+4 Expressive Synth Voices (`20 → 24`) & +2 Drum Kits (`11 → 13`) — 0 B Extra RAM (`sillon.h`, `sillon.c`):**
  - **New Synth Voices:** **`Reese`** (massive detuned DnB/Cyber 24 dB Ladder Reese bass), **`Sitar`** (oriental plucked string with sympathetic jawari harmonic buzz — now default on `Desert`), **`Wurlitz`** (warm Wurlitzer electric piano with 5.4 Hz tremolo — now default on `LoFi Soul`), and **`HouseStb`** (iconic 90s House/UKG 3-osc minor chord stab through 24 dB Ladder — now default on `UK Garage`).
  - **New Drum Kits:** **`Acoustic`** (natural punchy Rock/Funk/Pop kit) and **`AfroPerc`** (organic djembe, clave rim, shaker & tuned conga — now default on `Afro Pulse`).

## Sillon 1.9.13 (2026-12)

- **Clean 24 dB/oct Ladder DSP for `Wobble` & `Acid 303` + Curated 8-World `GROOVE` Family (`sillon.h`, `sillon.c`):**
  - **Zero Filter Screech & Exact Bar-Synced Wobble:** Moved `Wobble` and `Acid 303` from the unstable high-Q Chamberlin SVF to the warm, rock-solid **4-pole 24 dB/oct Moog Ladder filter**, locked the Wobble LFO directly to `bar_phase` (sample-accurate 8th-note sync to the Kick & Snare!), made all bass voices (`Wobble`, `FM Bass`, `Acid 303`, `Sub Bass`) strictly monophonic, and disabled redundant `bvoice` doubling when a Bass voice is already playing the Motif.
  - **Quality Over Quantity (`72` Distinct Worlds):** Trimmed repetitive club presets down to **8 genuinely unique `GROOVE` Worlds** (`Boom-Bap`, `Dark Trap`, `Dubstep`, `Bass House` *Phlegmatic Dogs / Night Bass*, `Liquid DnB`, `UK Garage`, `Techno 909`, `FrenchFunk`) — zero duplicates, every World musically distinct.

## Sillon 1.9.12 (2026-12)

- **80 Worlds (New Pure 8th Category `GROOVE` × 16), 20 Synth Voices (+4), 11 Drum Kits (+3) — 0 B Extra RAM (`sillon.h`, `sillon.c`, `ui.c`, `look.c`):**
  - **+4 Expressive Synth Voices (`16 → 20`):** **`Wobble`** (tempo-synced 8th-note Dubstep/Bass-House LFO SVF bass), **`FM Bass`** (punchy DX7/Funk/Hip-Hop 2-op FM bass), **`Choir`** (ethereal formant vocal pad with 4.8 Hz vibrato), and **`Acid 303`** (squelchy resonant TB-303 saw/pulse).
  - **+3 Punchy Drum Kits (`8 → 11`):** **`909 Club`** (punchy TR-909 kick/clap/hat/tom), **`Trap 808`** (deep booming 808 sub-kick + snappy trap clap + iconic Memphis/Phonk 808 cowbell), and **`Dub/DnB`** (tight dry kick + heavy 200 Hz Dubstep/DnB resonant snare).
  - **New Pure 8th Category `GROOVE` (16 Worlds, `64..79`):** **`Boom-Bap`**, **`Dark Trap`**, **`Dubstep`**, **`Liquid DnB`**, **`UK Garage`**, **`Deep House`**, **`Techno 909`**, **`FrenchFunk`**, **`Bass House`** (*Phlegmatic Dogs / Night Bass* 126 BPM wobble), **`Phonk`** (*Memphis 808 cowbell + trap hats*), **`Neurofunk`** (160 BPM), **`Breakbeat`**, **`ElectroFnk`**, **`Psytrance`**, **`Afrobeats`**, and **`Reggaeton`**. Direct 1-press access to all 8 categories on `GLO 1/4 › Mixer` top keys `1..8`.
  - **Richer Ambient Drum Presence:** Raised default drum levels (`36..42`), unmuted soft organic kicks, trimmed excessive FX send (`64..74`), and lowered the energy gate (`22 → 12`) across all 7 `AMBIENT` Worlds.

## Sillon 1.9.11 (2026-12)

- **Cleaner Default Drone Mix Across Rhythmic Genres (`ui.c`):** Lowered default Drone levels on **`LO-FI`** (`22/16`), **`GAMES`** (`16/12`), **`ELECTRO`** (`16/12`), **`WORLD`** (`24/18`), and standard **`CINEMA`** (`40/34`) so Lead, Bass, and Drums breathe with maximum clarity, while preserving full lush Drone beds on **`AMBIENT`** (`64/58`), **`FOCUS`** (`54/48`), **`Cine SciFi` / `Cine Inter` / `Cine Abyss` / `Cine Horr`** (`54..58`), and **`Nordic Ice` / `Tibetan`**.

## Sillon 1.9.10 (2026-12)

- **Explicit `OCT+` / `OCT-` Hints on `HOME 1/3` (`look.c`):** Added a clear two-line footer on `HOME 1/3` displaying `OCT+:Mut · OCT-:Anc · SEL+OCT+:DICE` right above `SEL=Shift:Cut/Voic/Kit/Lck · Hold:Help` so Mutate, Anchor, DICE, and Shift shortcuts are immediately discoverable without opening the manual.

## Sillon 1.9.9 (2026-12)

- **Full Drum Punch & Headroom on Ambient Worlds (`sillon.c`):** Preserved dry drum transients at high Ambient FX send (`p_dry = 1 - 0.25 * p_send` instead of `0.55`) and added progressive upper-range drum gain (`+3 dB` headroom when pushing Drums level toward `100` in manual play or live layering, while keeping default Ambient levels gentle).

## Sillon 1.9.8 (2026-12)

- **Bar-Locked Motif Phase Resync on `SYNTH PRESENCE` (0.5× / 1× / 2×) & Manual Arp → Auto Return (`sillon.c`):**
  - Returning from Manual Arp (`arp_mode != OFF` held/latched) back to Auto mode now immediately clears the 2.5 s takeover delay, restores `SYNTH PRESENCE` (`mel_density`) cleanly to its default **`50`**, and snaps the Motif phase & step straight back onto `bar_phase`.
  - Crossing the `2×` (`≥ 76%`) or `0.5×` (`≤ 20%`) speed thresholds on `HOME 2/3 › Layers` now resynchronizes `tr_phase[MOTIF]` and `step` directly from `bar_phase` to the millisecond — doubling note frequency stays 100 % locked onto the Drums without ever needing to dial down to `0` first!

## Sillon 1.9.7 (2026-12)

- **64-World Drum & Downbeat Coherence Audit (`sillon.c`):** Fixed Snare-on-Beat-1 / overcrowded drum pockets on **`Game Boss`** (`#22`: Kick `4/16`, Snare backbeat `2/16 rot=4`, Hat `8/16`, Perc `3/16`), **`Cine Actn`** (`#16`: Kick `4/16`, Snare `2/16 rot=4`), **`Krautrock`** (`#42`: motorik Snare `2/16 rot=4`), and **`Gamelan`** (`#50`: aligned Kick/Snare `div=0` with clean backbeat), plus anchored **`LoFi Tokyo`** (`#3`) & **`Trip-Hop`** (`#38`) Motifs on Beat 1 (`rot = 0`).

## Sillon 1.9.6 (2026-12)

- **Tight 1/8 Arcade Arpeggios on `Game Boss` & `Game Retro` (`sillon.c`):** Fixed `Game Boss` (`#22`) and `Game Retro` (`#27`) from `8/16` on 8th-notes (effectively slow 1/4 quarter-note arps) to crisp **`8/16` on 16th-notes = true driving 1/8 eighth-note arpeggios**, tuned `Game Quest` to `10/16`, and removed the hidden `+1` hit offset on `GAMES` so every curated rhythm plays exactly as written.

## Sillon 1.9.5 (2026-12)

- **Elastic Anchor-Bounded `MUTATE` (`sillon.c`):** Repeated `MUTATE ALL` presses now breathe elastically around each track's Anchor (`Kick` ±1 max 5, `Snare` +0..+1 max 3, `Motif` ±2, `Hat/Perc` ±2 hits & ±2 rotation) instead of random-walking away — keeping the groove 100% musically coherent even after 20+ mutations!

## Sillon 1.9.4 (2026-12)

- **7 Pure, Coherent World Categories (64 Worlds, Zero Genre Mixing) (`sillon.h`, `sillon.c`, `ui.c`, `look.c`):**
  - Replaced the mixed `NOCTURNE` bucket with variable-size pure categories via `SIL_CAT_START`: **`LO-FI` (11)** (`+ LoFi Jazz, LoFiSunset, Neo Soul`), **`CINEMA` (10)** (`+ Cine Inter, Cine Abyss`), **`GAMES` (8)**, **`AMBIENT` (7)** (`+ Amb Aurora, Amb Temple`, pure ambient only), **`ELECTRO` (11)** (`+ Space Rock, Mid Dub, IDM Glitch`), **`WORLD` (9)** (`+ Afro Pulse`), and **`FOCUS` (8)**.
  - Direct 1-press category access on `GLO 1/4 › Mixer` top keys `1..7` (key `8` restores `Harm Lock`), `SEL + PRESETS` jumps cleanly between categories, and toast shows real `CAT n/total` counters (e.g. `LO-FI 9/11`, `CINEMA 10/10`).
- **Tight Drum ↔ Lead Pocket Lock (`sillon.c`):**
  - **Unified Swing Grid:** Binary 16th-note swing now applies strictly to 16th-note tracks (`div == 0`) so 8th-note Motifs (`div == 1`) never lag 30–50 ms behind straight-8th Drums (12-step 6/8 grooves keep their ternary lilt).
  - **Bar-2 Downbeat Lock:** On 2-bar 8th-note rhythmic Motifs (`len = 16, div = 1`), odd hit counts ≥ 5 snap to even so Bar 2 Beat 1 (`step 8`) always locks onto the Kick downbeat instead of flipping off-beat (plus `Game Cyber` re-tuned to `10/16` locked to Kick & Snare).
  - **Kick/Snare Accent Coupling:** Lead dynamics align directly to the Kick (Beats 1/3) and Snare backbeat (Beats 2/4) so the synth lead grooves tightly *with* the drums across all rhythmic styles.

## Sillon 1.9.3 (2026-12)

- **Seed-Linked `DICE` (`sillon.c`, `ui.c`):** Pressing `DICE` now rolls a fresh `World Seed` (`000000..999999`, avoiding the last 8 takes) and derives the new theme-faithful groove, motif density (`±1` around the World's curated pocket), and contour deterministically from it — displaying `"DICE / SEED XXXXXX"` in the live toast so any great take can be noted and recalled!

## Sillon 1.9.2 (2026-12)

- **Natural, Fluid Singing Leads & True Diatonic Chords (`sillon.c`):**
  - **Chord-Locked Singing Melody Engine:** Rhythmic/melodic Worlds using lyrical contours (`Ostinato`, `Pendulum`, `Drift`, `Call-Response`, `Fifths`) now unfold smooth, vocal chord-locked melodies with stepwise passing tones (2nds, 4ths, 6ths) instead of robotic bare-chord arpeggios; `Arpeggio` & `Arp Algo` keep the ChoralRoot arpeggiator (with smooth `span = 1` on mono leads like `Analog 3` / `Sub Bass`).
  - **True Diatonic Chord Quality (`sil_chord_offsets`):** Fixed 7-note scales (`Minor`, `Dorian`, `Lydian`, `Harmonic Minor`) to use exact diatonic 3rds & 7ths (`{0, 2, 4, 6}`) so major chords `VI`, `III`, `VII` in `i - VI - III - VII` play real major triads instead of `sus2`.
  - **Seamless Bar-to-Bar Flow & 6/8 Ternary Lilt:** Reset phrase index cleanly on Beat 1 (removing the jarring `+3` bar jump), removed mid-loop Euclidean `LOOP_BREATH` reshuffling, anchored chord-tone snapping strictly to Beat 1 & Bar-4 cadence so passing notes breathe fluidly, and added native ternary 6/8 lilt & phrasing on 12-step Worlds (`Celtic`, `Cine Walt`, `Cine Inter`, `LoFi Jazz`).
  - **`Synthwave` Lead Overhaul:** Re-voiced `Synthwave` (`#32`) with a lyrical 8th-note `Analog 3` singing lead (`Drift`, `6/16` tresillo phrasing, `glide = 18`, smoother `Electro` articulation) floating effortlessly over the driving 8th-note pulsing bassline.

## Sillon 1.9.1 (2026-12)

- **Clear `SEL=Shift` On-Screen Hints Across All Pages (`look.c`):** Updated every screen footer hint so pages with secondary `SEL + K1..4` functions explicitly display `SEL=Shift:...` (while holding `SEL` > 0.45 s opens the full EN/FR Help card).

## Sillon 1.9.0 (2026-12)

- **64 Generative Worlds (8 Categories × 8) — New `NOCTURNE` Family (`sillon.h`, `sillon.c`, `ui.c`):**
  - Added 8 new curated Worlds enriching **Cinema**, **Lo-Fi**, **Ambient**, **Neo-Soul**, and **Space-Rock**: **`Cine Inter`** (*Interstellar* 6/8 Cathedral organ), **`Cine Abyss`** (*Silvestri/Horner* solo cello), **`LoFi Jazz`** (*Bill Evans/Nujabes*), **`LoFiSunset`** (*J Dilla* warm kalimba), **`Amb Aurora`** (*Ólafur Arnalds* shimmering Lydian aurora), **`Amb Temple`** (*Brian Eno/Sakamoto* sacred kalimba), **`Neo Soul`** (*Glasper/D'Angelo*), and **`Space Rock`** (*Pink Floyd/M83* CS-80 brass).
  - Direct 1-press access to all 8 categories on top keys `1..8` of `GLO 1/4 › Mixer` (with LED sync), and cleaned up World names (`Celtic`, `Balkan`, `Berlin`, `Dungeon`, `Stealth`, `NightTrain`).
- **16 Melodic Voices (+3 New Expressive Instruments, 0 B Extra RAM) & Per-World Analog 3 Patches (`sillon.h`, `sillon.c`):**
  - Added **`Kalimba`** (warm wooden body + fast-decaying 2.92× metallic tine overtone), **`Cello`** (expressive solo cello with true ~±12-cent 5.2 Hz pitch vibrato), and **`CS Brass`** (lush Vangelis / CS-80 dual-saw swell).
  - Automatic per-World `Analog 3` synth patches (303 Acid Drift, Synthwave/Berlin saw+pulse, Game Boss/Cyber arcade pulse, LoFi 808 warm dusty tri+sine) and bespoke Drone/FX profiles for `NOCTURNE`.
- **Zero Accidental Double-Notes + Senior Audit Hardening (`sillon.c`, `ui.c`, `look.c`):**
  - Disabled default automatic ratchets on Motif (`ratchet = 0` except `IDM Glitch`; still dialable live on `SEQ 3/6 › Groove`), eliminating 40 ms double-note stutters on loops like `Balkan`.
  - Fixed `sil_mutate()` `uint8_t` underflow (`nh < 0 -> 0`) when mutating a 0-hit track, enabled `auto_arp_fill()` on `NOCTURNE`, added `dr_tune_semi()` A=440 calibration to `bvoice`, fixed `Pent Min` minor-scale detection in `sil_chord_offsets` / `sil_map_prog_deg` / `sil_map_shape_deg`, prevented 4/4 chord resets from truncating 12-step 6/8 waltz loops, and synced all `look.c` help overlays to `64 Worlds` / `16 Voices` / `TOP 1–8`.

## Sillon 1.8.21 (2026-12)

- **Mathematical Musicality Guarantees Across All 56 Worlds (`sillon.c`):**
  - **Pure Consonant Chord-Tone Arpeggios:** Removed the `<= 2`-degree stepwise clamp from ChoralRoot rhythmic/melodic Worlds (`cat != 3 && cat != 6`), which previously pulled pure chord fifths/octaves onto non-chord tones; stepwise continuity now applies strictly to Ambient/Focus contours.
  - **Meter-Safe `DICE` (`sil_dice`):** Preserves the World's exact meter (`16` for 4/4, `12` for 6/8, `14` for 7/8) across all 5 tracks, anchors Motif & Kick on Beat 1 (`rot = 0`), locks Snare to the backbeat (`rot = len/4`), bounds hit counts to musical ranges, and re-aligns all 5 track phases together (zero phase drift on DICE!).
  - **Musical `Evolve` & `Mutate` Guardrails (`sil_evolve_now`, `sil_mutate`):** `RESEED` keeps Motif hits within `±2` of the anchor (no sudden drops to 1 or jumps to 16), `DRIFT` breathes hits `±1` without shifting Beat 1 off the downbeat, and `MUTATE` protects Snare backbeat rotation.
  - **Full 56-World Metric Audit (`0 issues`):** Aligned `Gamelan` (`#43`) and `Alpha Flow` (`#53`) to `16` steps across all tracks.

## Sillon 1.8.20 (2026-12)

- **Studio Arrangement Cohesion (Lead / Bass / Drums / Drones) (`sillon.c`, `ui.c`):**
  - **Kick ↔ Bass Pocket Lock + 6 ms Micro-Sidechain:** On all rhythmic/melodic Worlds, the dedicated Chord-Root Bass now locks directly onto the Kick hits with a soft 6 ms attack (letting the Kick transient punch through cleanly), driving 8th-note Synthwave/Electro pulsing bass between kicks, and Beat-1 fallback when drums are muted.
  - **3-Tier Orchestral Register Separation:** Strictly separates Bass (`C2..C3`), velvety Drones (`D3..A3`, warmer cutoff on Games/Electro), and singing Lead (`A3..A5`, MIDI 57+ unless `Sub Bass` is chosen) so instruments never fight in the same octave.
  - **4/4 Metric Alignment:** Aligned `Perc` track lengths to `16` on all 4/4 grooves (eliminating accidental 12/13/14-step polyrhythmic drift on Lo-Fi, Cinema, Games, Electro, and World, while preserving 6/8 waltzes, Balkan 7/8, and IDM Glitch).
- **`HOME 3/3 › Director` Font Fix (`look.c`):** Replaced `FONT_U3` (uppercase-only) with `FONT_U2` (full ASCII) across the Director screen so `Arc 2m`, `Arc 5m`, `BAR X/Y`, `VAR %`, and signed bias numbers render crystal-clear with zero garbled glyphs.

## Sillon 1.8.19 (2026-12)

- **ChoralRoot-Inspired Chord-Locked Bass & Arpeggiator Melodic Engine (`sillon.c`):**
  - **Dedicated Chord-Locked Bass Voice:** Added a tight, warm analog/sub bass voice (`bvoice`, ~36 B RAM) locked sample-accurately to the active chord root (`C2..E3`, `P_TUNE`-calibrated) with genre-authentic rhythmic patterns (Electro/Games driving root + octave pickups, Lo-Fi/World warm pocket syncopation, Cinema sustained contrabass pedal; silent on Ambient/Focus so Drones own the low end).
  - **Arpeggiator-Driven Consonant Melodies + Active-Note Gate:** On all rhythmic/melodic Worlds (Lo-Fi, Cinema, Games, Electro, World), the Motif now traverses the active chord's exact consonant voicing using genre-tailored arpeggiator algorithms (`Up, Down, Pendulum, Converge, Diverge, Conv→Div, Thumb`), gated by the deterministic Euclidean/active-% mask (`HITS`/`MEL·D`/`PROB`) and anchored to the Bass on Beat 1 — eliminating harmonic clashes and voice-stealing. Ambient & Focus keep their serene contemplative contour engine.
- **Ergonomic `HOME 3/3 › Director` Screen (`look.c`):** Redesigned the Director layout with a clean top Hero card (Form badge, active Section, `> NEXT`, `BAR X/Y` & progress bar), live `AUTO ARP ON/OFF` and `VARIATION %` status pills, and 2×2 bipolar center-zero bias meters (`-50..+50`) with zero text overlap.

## Sillon 1.8.18 (2026-12)

- **Game Cyber / Electronic Drums Tightened (`sillon.c`):** Games and Electro no longer apply random ghost notes, ratchets or dropped steps to kick/snare/hat; the groove is deterministic, and Game Cyber uses a clean 808 pattern.

## Sillon 1.8.17 (2026-12)

- **AUTO ARP accompaniment:** on every non-Ambient World, the Motif's rests are filled by a quiet chord-tone arpeggio — **Up** on Games, **Up/Converge** on Electro, **Pendulum** on Cinema, **Thumb** on Lo-Fi/World, one octave down on Lo-Fi/Cinema. The Motif remains the lead; the arp is short, low-velocity and only on rests, so the theme stays in front.
- **Electro octave answer:** every fourth fill adds a soft note an octave above, for movement without a second lead.
- **Toggle:** top key **7** on `HOME 3/3 Director` turns AUTO ARP on/off (LED lit when on); state version 21 remembers it.
- **Documentation and tests:** the Director help, manuals, style guide and host scenario cover the new accompaniment.

## Sillon 1.8.16 (2026-12)

- **Director moved to `HOME 3/3`:** the long-form conductor is a global performance page, so it now sits with the Cockpit (`HOME 1/3`) and the Layers (`HOME 2/3`). `SEQ` is six pages again: Harmony, Euclid, Groove, Perc Kits, Evolve, User Seq (`SEQ 6/6`).
- **Director Synth bias:** `SEL + K3` on `HOME 3/3` pushes or pulls the **Synth** layer level (-50..+50) without overwriting the stored level. The page shows ENERGY / DRUMS / SYNTH / MELODY, so every performance stem has its macro. State version 20 migrates old saves.
- **Navigation/tests/docs:** page routing, help text, manuals, screenshots labels and the host scenario follow the new `HOME 3/3` / `SEQ 6/6` layout.

## Sillon 1.8.15 (2026-12)

- **Theme development replaces random note churn:** one motif identity per World. The first phrase states it exactly; later phrases sequence it up a degree, invert it around the chord root, or answer it with a cadence on that root. The theme returns after 4 bars on fast styles, 8 in Cinema, 16 in Ambient/Focus, so it can be remembered.
- **One tuning reference:** the Motif, arpeggiator and pitched percussion now follow the drone's A=440 calibration (`P_TUNE`), so a unit tuned to 432/442 Hz no longer has a fixed detune between bass and lead.
- **Bass arrives with the lead:** the drone's Harmonic Lock glide is now style-aware — 160 ms on fast styles, 320 ms in Cinema, 550 ms in Ambient/Focus — so the bass is already on the new chord when the melody changes, instead of passing through a clash for half a second.
- **Games timing straightened:** Games no longer inherit a 10 % swing that fought the Euclidean grid; they play straight by default, so the kick, snare, hats and lead share one pocket. Other styles keep their own swing.
- **Every beat is chord-safe:** on non-Ambient/Focus styles, each beat (not only the half-bar) resolves to root, third or fifth; the seventh and passing tones stay on off-beats.
- **Consonant progressions, bass movement, safer synth tuning and Game Retro** are from 1.8.14 and remain in this build.

## Sillon 1.8.14 (2026-12)

- **Game Retro fixed:** it was the only Games World on a major pentatonic scale, where the new semitone chord frame produced quartal colours that read as out of tune. It now uses Dorian with the Cinema progression, the Chip voice at octave 0, and a warmer tone/decay: still retro, no false notes.
- **Consonant progressions everywhere:** progression degrees are mapped to the nearest degree whose triad is major, minor or quartal, never a diminished/augmented root that the drone's fixed fifth cannot support. Games use the full four-chord phrase again instead of the old two-chord shortcut, so the bass moves under the melody.
- **Safer strong beats:** the melody's structural beats resolve to root, third or fifth only; the seventh is kept as a colour tone for the arp and passing notes, not forced on a downbeat.
- **Less beating against the drone:** the Bowed and Lead unison detunes are narrowed and Analog 3's default oscillator spread is reduced, so sustained synth notes lock to the drone instead of chorusing out of tune.
- **CI release fix:** the Tests workflow uses the current actions (`checkout`, `setup-python`, `setup-node`, `setup-emsdk`) so it no longer depends on retired Node runtimes. The release workflow now builds private repositories with the same JieLi toolchain and AC79 SDK but without a build attestation; GitHub only offers attestations to private repositories on Enterprise Cloud. Public repositories keep the shared FM-1 builder and its signed package.

## Sillon 1.8.13 (2026-12)

- **Per-World variation dosage:** each style now has its own amount of melodic movement (Lo-Fi 45, Cinema 35, Games 55, Ambient 20, Electro 75, World 50, Focus 20, with a ±10 seed offset). `SEL + K4` on `HOME 3/3 Director` trims it from `0` to `100`, so a World can be held still or pushed to develop. Ambient/Focus keep one contour and only receive a sparse passing-note change every eight bars.
- **Kit label fixed:** the orchestral `SIL_KIT_OST` is now shown as **Studio OST** instead of the inherited "Tribal", which did not match its acoustic sidestick/cabasa sound.
- **Games/Electro forward motion:** two extra Motif notes per grid on every Games/Electro World, and **Game Quest** is rebuilt as a warm Harp quest theme at 104 BPM with a Call-Response contour and the OST kit, instead of a cold Chip arpeggio at 112 BPM. No more one-note-per-second linearity on that World.
- **Variation is now probability-based**, not a fixed 5-in-8 rule: high-dosage Worlds change most passing notes, low-dosage Worlds only a few, always within the scale and the current chord frame.

## Sillon 1.8.12 (2026-12)

- **One harmonic frame for Motif and Arpeggiator:** chords are now measured in semitones (root, third, fifth, seventh) and found back in the chosen scale, instead of assuming `degree + 2 / + 4` is a triad. Pentatonic, Hirajoshi and whole-tone Worlds stay consonant, and the live arp uses the same frame as the melody.
- **Bass lock corrected:** the Motif, arpeggiator and drum tuning now use the drone's home pitch directly. The old code subtracted the harmonic offset, so the melody moved in the opposite direction to the bass on every chord change; now they share the same tonic and state the same chord root.
- **Progression degrees mapped, not wrapped:** a `VI` in a five-note scale is mapped by pitch class instead of becoming `I`; the bass/drone root and the melody therefore change together.
- **Melody by note ordinal, not absolute step:** a sparse Euclidean grid now hears the whole contour, the contour rotates each bar, the curated motif bank cycles with the form, and the phrase starts on the chord root/third/fifth (a union with the bass).
- **Automatic phrase variation:** every 2 bars on the fast styles or 8 bars in Cinema most passing notes move by one scale degree; every fourth phrase opens the tail by two. Electro's ostinato follows the chord-tone arp directly. Ambient/Focus keep their slower, calmer variation.
- **Scale changes remap the current chord** (`SEQ 1/5` scale/progression), so changing mode never leaves the drone and melody on different roots.

## Sillon 1.8.11 (2026-12)

- **Evolve `GRAVITY` (`SEQ 5/5`, `K4`):** a musical memory for timed evolution. At `100` a `Reseed` becomes a core-preserving mutation, harmonic jumps stop and `Drift` only breathes the pulse; at `0` Evolve travels freely. `60` is the default. `SEL + K1` now holds the auto-journey, `SEL + K2` the mode, `SEL + K3` the harmony amount and `SEL + K4` the timbre amount.
- **Seed memory:** each World remembers its last eight automatic takes. A new World or an automatic roll can no longer repeat a core you just heard; a seed typed by hand is always honoured.
- **Director breath:** at the end of a phrase the Director removes one element for a bar — drums in the rhythmic styles, melody in Ambient/Focus — with the last tail ringing through it. The long form now phrases instead of merely continuing.
- **Documentation:** manuals (EN/FR), style guide and release notes updated with the new controls and the musical rules behind them.

## Sillon 1.8.10 (2026-12)

- **One million reproducible World seeds:** `SEQ 1/5 › Harmony`, `SEL + K2`, now dials `000000–999999`. Same World + same seed rebuilds the same melody, chords, drum pockets and sound variations; changing World rolls the next take; the seed is saved with the session.
- **Independent per-part streams:** harmony, motif, kick, snare, hat, perc, arp and sound each draw from their own deterministic stream. Mutating or evolving one part no longer shifts another, and the sequencer's human choices are per-track/per-bar deterministic.
- **Long-form Director (`HOME 3/3`):** style-aware forms (intro / A / B / break / build / drop / outro), section lengths in bars, energy/drum/melody biases, mutes and smooth targets. Ambient/Focus/Lo-Fi use very small return variations; Cinema/Electro can build and drop. `K1` form, `K2` energy, `K3` drums, `K4` melody; top keys set the form, skip a section or reset.
- **`SEQ 6/6 — User Seq`:** record a melody on the bottom keyboard into a 32-step grid, loop it over the Motif, edit notes/velocity/length, and switch back to `AUTO` at any time so Evolve/Mutate/Dice take over again.
- **`Arp Algo` contour:** a seventh melodic contour that turns the ARP page's algorithm (Up, Down, Pendulum, Random, Converge, Diverge, CnvDiv, Thumb) into melodic direction over the current chord and scale, while keeping A/A'/B/A_cadence and common-tone gravity.
- **`HOME 2/3` DRUMS presence** edits the real Euclid `HITS` of KICK/SNARE/HAT/PERC, so HOME and `SEQ 2/5` always agree; fast encoder turns now travel proportionally for every presence macro.
- **Style guide:** `docs/SILLON_STYLE_GUIDE.md` records the musical rules and the sources behind each World family.

## Sillon 1.8.9 (2026-12)

- **`Arp Algo` melody contour:** a seventh contour on `SEQ 2/5 › Euclid` (and the `ALGORITHM` encoder) that turns the ARP page's algorithm (Up, Down, Pendulum, Random, Converge, Diverge, CnvDiv, Thumb) into the melody's direction over the current chord and scale, while keeping the A/A'/B/A_cadence phrasing and common-tone gravity.
- **Reproducible World Seed (`0000–9999`) on `SEQ 1/5 › Harmony`:** Every World now generates from an explicit, saved seed. `SEL + K2` dials it and rebuilds the same melody, chords, drum pockets and sound variations; changing World rolls the next take. The generator uses a local deterministic stream, so `DICE`/`Evolve` no longer change what a saved seed means.
- **`HOME 2/3 › DRUMS` presence now edits the real Euclid `HITS`:** Turning `K3` on `HOME 2/3` changes KICK/SNARE/HAT/PERC `hits` directly (one hit per detent, like `SEQ 2/5 › Euclid` in `ALL`), so the values shown in Euclid and the groove you hear always agree. `drum_density` is kept only as a telemetry average; the DSP no longer applies a second hidden scaling.

## Sillon 1.8.8 (2026-12)

- **`ALL (5 TRKS)` First at Top of `SEQ 2/5 › Euclid` (`look.c`, `ui.c`):** Moved the `ALL (5 TRKS)` row to the very top of the track list above `MOTIF / KICK / SNARE / HAT / PERC`, with `SELECT` cycling cleanly in top-to-bottom order (`ALL → MOTIF → KICK → SNARE → HAT → PERC`).

## Sillon 1.8.7 (2026-12)

- **Orchestral Humanization, Articulation & Living Dynamics (`sillon.c`):**
  - **Velocity-to-Timbre Expression (`start_motif_note`):** Every melodic note's filter envelope now scales smoothly with velocity (`0.35 + 0.65 * vel`), so soft notes breathe warmly and intimately while melodic peaks bloom open like real acoustic/orchestral instruments.
  - **Per-Theme Human Swing (`sil_preset`):** Each World automatically initializes with genre-authentic swing (Lo-Fi laid-back `22`, World `16`, Electro `14`, Games `10`, Cinema/Focus `6`, Ambient `4`) — always editable live via `SEQ 3/5 › Groove`.
  - **Per-Genre Orchestral Articulation & Note-Length Phrasing (`pick_motif_degree`):** Dedicated 7-genre articulation table (`long_gate, short_gate, peak_gate, dyn_depth`) shaping legato/tenuto/marcato lengths and dynamic arcs per style, plus subtle deterministic `±6%` finger micro-variation, Bar-3 crescendo (`×1.10`), and Bar-4 tender legato cadence (`vel ×0.90`, `gate ×1.12`).
  - **Orchestral Conductor *Rubato* (`sil_seq_advance`):** Gentle phrase-synced tempo breathing on internal clock for Cinema (`±3.2%`), Ambient (`±4.2%`), and Focus (`±2.8%`).
- **Whistleable Dense Melodies, Games 2-Chord Clarity & Theme-Preserving Mutations (`sillon.c`):**
  - **Games OST 2-Chord Clarity & Catchy Leads:** Games presets (`16..23`) now stay on a crystal-clear **2-chord harmonic foundation** (`I ↔ Partner`) with whistleable 8th-note lead rhythms instead of crowded 16th-note runs over 4 moving chords.
  - **Stepwise Voice-Leading on Dense Lines & Loop-to-Loop Density Breathing:** Dense melodies (`hits >= 6` or `MEL·D >= 65`) keep iconic leaps on strong beats (`slot 0, 4`) while connecting passing notes smoothly (`≤ 2` scale degrees), and gently breathe `0 / -1 / +1 / 0` hits across the 4-bar loop so hooks stay catchy and hummable.
  - **Theme-Preserving Musical Mutations (`sil_mutate`):** Mutating Motif preserves the core whistleable motif identity and evolves only 1 ornament note + `±1` hit (JIANT-style coherent mutation) until `DICE` / `Reseed`.
- **Anti-Glitch Dual-Core Stability on Drone Scenes (`drone.c`, `sillon.c`):**
  - **Hysteresis-Protected Dual-Core FX Placement (`drone.c`):** Whenever Sympathetic Strings or any Plaits engine is active on CPU1 alongside Sillon (e.g. when triggering Drone Scenes on `Drones Mix`), `fx_run` cleanly shifts to CPU0 with 32-block hysteresis — eliminating CPU1 single-block XRUN skips and `0 ↔ 1` pipeline chatter.
  - **CPU1 Block-Parameter Cache (`sillon.c`):** Cached 21 per-block `fm_exp2f`/`fm_sinf` calls behind a fast parameter fingerprint so CPU1 skips redundant Flash math on 99.9% of audio blocks.
- **Niagara-Style `Drones Mix` Bottom-Keyboard HUD Notifications (`look.c`, `ui.c`):**
  - Restored live gold Gesture `%` readout (`WEIGHT 45%`, `SHIFT 72%`, `CLEAN 30%`, `WASH 60%`, `TICK 40%`, etc.) and Scene morph destination (`> P3 EERIE`, `> 1.5`) with a smooth gold progress bar in the top header, plus instant on-screen notification banners on every Scene tap and Gesture press/latch/release.

## Sillon 1.8.6 (2026-12)

- **10 Arpeggiator Algorithms (`sillon.h`, `sillon.c`, `ui.c`):** Expanded the Arpeggiator from 6 to **10 modes** by adding **Convergence (`Convrg`)**, **Divergence (`Divrg`)**, **Converge → Diverge (`CnvDiv`)**, and **Bass-Pedal Thumb (`Thumb`)** alongside *Off, Up, Down, Pendulum, Chord, Random*. Selectable directly via `K1` / `SELECT` on `ARP 1/2`, `SEL+K4` on `ARP 2/2`, or repeated presses of top key `6`.
- **Dramatic Live `SYNTH` Presence (`MEL·D`) on `HOME 2/3 › Layers` (`sillon.c`):** Turning `K2` (`MEL·D`) now aggressively scales **both** Euclidean hit count (0 notes at `0`, full `len` hits by `78`) **and** melodic subdivision speed (half-time breathing at `1..20`, double-time cascading flow at `76..100`) so the note-density change is unmistakably audible even on slow Ambient Worlds.

## Sillon 1.8.5 (2026-12)

- **Common-Tone Harmonic Gravity & Perfect Chord↔Motif Sync (`sillon.c`):**
  - Instead of transposing the entire melody by blocks on chord changes, the melody now stays anchored in its home tonal center and gently pulls structural beats (slots 0, 4, and Bar-4 cadence) by at most `±1` scale degree onto the nearest active chord tone — the classic **Hans Zimmer / Joe Hisaishi / John Williams** common-tone voice-leading technique.
  - **Bar-Aligned Chords & Silky Drone Glide:** Minimum `4` bars per chord (`8` bars on Ambient/Focus), Motif lengths strictly bar-aligned (`8/12/16`) with automatic Beat-1 re-sync on every chord change (zero phase drift!), silky `550 ms` drone harmonic glide, and `sil_mutate`/`sil_dice` never shift Beat 1 off the downbeat on Motif or Kick.
  - **Mystical `Amb Mist` Boot & Iconic Theme Voicing:** Boots directly on **`Amb Mist`** (Hirajoshi, Glass, 58 BPM, 8-bar chords); tuned **`Amb Ocean`** after Alan Silvestri's *The Abyss* (54 BPM, Lydian Glass + deep sonar pings) and refined Cinema themes (*Interstellar*, *Elfman* 3/4 gothic waltz, *Blade Runner*, *Williams* Epic). Fresh unique seed rolled on every World selection.

## Sillon 1.8.4 (2026-12)

- **28 Genre-Master Composition Motifs & Expressive Phrasing (`sillon.c`):**
  - Expanded the melodic brain to **7 dedicated genre banks × 4 curated motifs (28 total)**: Lo-Fi 7th/9th jazz cascades (Nujabes / J Dilla), Cinema film-score themes (Zimmer pulsing ostinatos, John Williams heroic 5ths, Danny Elfman gothic turns, Vangelis brass horizons), Games OST (Hisaishi Ghibli, Zelda, Chrono Trigger, Celeste), Ambient open 5ths/sus2 (Brian Eno), Electro driving arps (Tangerine Dream / Synthwave), World modal turns, and Focus minimalist waves (Max Richter / Nils Frahm).
  - **Expressive Musical Dynamics & Legato Articulation:** Automatic phrasing velocity & gate breathing (downbeat emphasis, peak-note swell, Bar 3 climax lift, Bar 4 tender cadence settle), authentic **3/4 & 6/8 waltz lilt** on 12-step patterns, and natural `"T-t-T-t"` off-beat Hi-Hat velocity breathing.
  - **Mystical Ambient Boot World (`Temple Zen`):** Boots directly into `Temple Zen` (Hirajoshi scale, Harp, 62 BPM, Ambient progression `i → iv → VI → v`) for an immediately enchanting mystical atmosphere at power-on.

## Sillon 1.8.3 (2026-12)

- **6-Oscillator Bronze Hi-Hat & Dual-Mode Acoustic Snare (`sillon.c`):** Replaced white-noise-heavy hat/snare tails (which sounded like compressed-air sprays) with a fast integer **6-oscillator inharmonic bronze cymbal bank** (`205.3..800 Hz`, TR-808 / acoustic bronze ratios, live-tuned via `SEL+K2`) + crisp 3 ms stick transient + dual-mode drumhead Snare shell (`1.58×` overtone) + tight studio Snare (~45–55 ms) and Hat (~22–38 ms) default decays.
- **Locked Memorable Melodies Until `Evolve` / `Mutate` / `DICE` (`sillon.c`):** Disabled hidden 4-bar `every` auto-mutation on Motif and made `pick_motif_degree()` 100% pure & deterministic so each World's melody stays locked in your head bar after bar until `SEQ 5 › Evolve`, `OCT+` (Mutate), or `DICE` triggers.
- **Explicit `ALL` Row on `SEQ 2/5 › Euclid` (`look.c`):** Added the 6th `ALL (5 TRKS)` row directly in the Euclid track list so selecting `ALL` with `SELECT` or double-tap is immediately visible.

## Sillon 1.8.2 (2026-12)

- **Signature Sillon Splash Screen Logo (`ui.c`):** Replaced the plain boot text with an original Midnight-Ocean emblem — a glowing celestial compass ring framing 3 animated golden/cyan harmonic wake waves (*sillon*) and polar star, crisp `SILLON` wordmark, flowing ocean ribbons, and `v1.8.2 · by gtredlink` footer (also removed unused legacy splash buffers).

## Sillon 1.8.1 (2026-12)

- **True Dual-Core Optimization for Heavy Drone Scenes (2 Drones Restored by Default!):**
  - **Smart Plaits Crossfade Cap (`PL_BUDGET_SIL = 680`):** While Sillon shares CPU1, simultaneous Plaits engine crossfades automatically use Plaits' built-in graceful crossfade (`pl_thru`/`nz_thru`) instead of running 3–4 engines concurrently — saving ~2.0 ms/block on CPU1 during rapid `ENV` Drone Scene transitions.
  - **Smarter FX Offload Placement (`drone.c`):** Stereo Delay + 8-line FDN Reverb (`fx_run`) now stays on **CPU1** across all light/medium Plaits & Strings scenes and only shifts onto CPU0 when **both** Sympathetic Strings + Plaits run simultaneously or Plaits load exceeds `620` — eliminating the 95–100% CPU0 spikes on scene transitions!
  - **Honest Independent `CPU0` vs `CPU1` Metering (`main_fm1.c`):** `CPU0 %` now measures true CPU0 compute time (excluding idle spin-wait on CPU1), while `CPU1 %` measures true CPU1 compute time.
  - **2 Drones Restored by Default:** Both atmospheric drones run in full stereo out of the box (`sil.drone_cnt = 1`), while the optional **1 Drone (ECO)** toggle remains available from `GLO 1/4 › Mixer` (`D2`), `GLO 2/4 › Sillon Cfg` (`SEL+K2`), and `GLO 4/4 › Resources` (`K1`).

## Sillon 1.8.0 (2026-12)

- **Cinematic & Ambient Phrase Composer (Zimmer · Williams · Elfman · Hisaishi · Vangelis · Eno):** Completely rebuilt the generative melody brain (`pick_motif_degree` + deterministic motif rhythm in `sillon.c`):
  - **12 Curated Film-Score & Ambient Motifs**: stepwise lyrical arches, Hans Zimmer pulsing ostinatos, John Williams heroic 5th leaps, Danny Elfman gothic turns/laments, Joe Hisaishi Ghibli 7th peaks, Vangelis brass calls, Max Richter minimalist waves, Morricone expressive 3rds, and Brian Eno ambient horizons.
  - **True `A → A' → B (Lift) → A_cadence` 4-Bar Structure**: memorable motif repetition across bars 1 & 2, harmonic lift on bar 3, and natural cadence back to the chord root/3rd on bar 4.
  - **Smooth Voice-Led Chord Tracking & Anti-Leap Guard**: chord roots fold cleanly into the singing register (`i → VI → III → VII` moves smoothly `0 → -2 → +2 → -1` instead of jarring octave jumps), and deterministic step priority preserves the core melodic hook across bars.
- **Studio Drum Kits v2 & Natural 12 dB/oct SVF Hi-Hat:**
  - Eliminated the harsh 2 kHz ring-mod hat beep; replaced with a dedicated **12 dB/oct State-Variable Filter** air/shaker/cymbal engine (authentic 4-oscillator HP-filtered TR-808 metallic cluster, silky brushed vinyl Lo-Fi shaker, suspended Cinema cymbal, Jazz ride, dry Micro wood-tick, dark Dub tape hat, and 8-bit stepped LFSR Chiptune).
  - Gave **all 8 Drum Kits** (`LoFi Tape`, `Cinematic`, `Micro IDM`, `Tribal/OST`, `Analog 808`, `Vinyl Jazz`, `Dark Dub`, `Chiptune`) genuinely distinct Kick, Snare/Brush/Clap/Rim, Hat, and Perc synthesis + kit-specific decay curves.
- **Per-Element Drum Tuning & Sculpting (`SEQ 4/5 › Perc Kits`, saved via `SAVE`):**
  - Tap **Bottom Row Pads 1–4** (`KICK`, `SNARE`, `HAT`, `PERC`) to audition & select any pad (gold highlight border), or turn `SELECT`.
  - Hold **`SEL` + `K1–K4`**: **`+KIT`** (8 kits), **`+TUNE`** (`-24..+24 st` per element — tunes Kick/Snare/Perc pitch AND sweeps the Hi-Hat SVF center frequency live!), **`+DEC`** (`0..100` per-element decay), **`+VOL`** (`0..100` per-element mix level).

## Sillon 1.7.0 (2026-12)

- **1 / 2 Drones Engine Option (Single-Drone ECO Default + High-CPU Warning):** Added a persistent engine option (`sil.drone_cnt`, saved in flash via `SAVE`) to run either **1 Drone (ECO, active by default)** or **2 Drones (Full Dual-Drone)**, accessible from **three synchronized places**:
  - **`GLO 1/4 › Mixer`**: White key **2 (`D2`)** directly powers Drone II's DSP engine **ON ↔ OFF** (shows `OFF` when parked in ECO mode).
  - **`GLO 2/4 › Sillon Cfg`**: `SEL + K2` (`+DRNS`: `1 ECO` / `2 DRN!`) with live status bar (`ENGINE: 1 DRONE (ECO · OPT CPU)` / `ENGINE: 2 DRONES (! HIGH CPU !)`).
  - **`GLO 4/4 › Resources`**: **`K1`** or **Top Key 1** toggles `1 ECO` ↔ `2 CPU!` directly alongside the live CPU0/CPU1 meters.
- **Zero-Cost Drone II Parking & Automatic Balance:** In **1 Drone (ECO)** mode, `render_group(1)` on CPU0 and Drone II's Plaits oscillator + Plaits noise slots on CPU1 are completely bypassed (`0` cycles), Drone I automatically centers in stereo (`pan = 0.5`) with `+2.2 dB` make-up gain so it remains full and warm, and rapid `ENV` Drone Scene transitions stay glitch-free with ample CPU headroom. Activating **2 Drones** displays a 3-second bilingual warning banner (`2 DRONES: HIGH CPU! / Scenes may hit 100%!` · `2 DRONES: CPU ELEVE! / Scenes = pic 100% CPU!`).

## Sillon 1.6.4 (2026-12)

- **Adaptive Dual-Core Load Balancer (Anti-CPU1-Retire on Heavy Drone Scenes):** Automatically keeps Stereo Delay + FDN Reverb (`fx_run`) on **CPU1** during normal Sillon playback (~45%/45% split), and dynamically moves `fx_run` onto **CPU0** whenever heavy Drone scenes activate Plaits engines or Rings Sympathetic Strings — preventing CPU1 from exceeding the block deadline and retiring onto CPU0 (which caused CPU0 to spike to 100%). Also raised `FM1_CPU1_TIMEOUT_US` from 5.0 ms to 7.5 ms for extra scene-crossfade margin.

## Sillon 1.6.3 (2026-12)

- **Critical Arpeggiator Fix:** Fixed per-sample envelope decay multiplication bug (`bp->m_dec_c * v->dec_mul`) that killed arpeggiator notes in ~1.7 ms at `gate < 85`, fixed inverted ratchet sub-step timing (`* ratchet` instead of `/ ratchet` so 2–4× rolls fire cleanly inside each step), fixed `ARP 2/2` Gate top-key wrap, respected `SYNTH` layer mute, and enabled 2-voice Permanent Chord on `Analog 3`.

## Sillon 1.6.2 (2026-12)

- **Clean USB Identity (`FM-1_8010602`):** Replaced leftover USB Manufacturer (`STR1`) and screen-reader (`ANN_NAME`) strings with `gtredlink` / `Sillon FM-1` so Linux/macOS/Windows detect the device cleanly without any upstream name.

## Sillon 1.6.1 (2026-12)

True 50/50 dual-core balancing, direct hit-dispersion presence on `HOME 2/3`, genre-authentic drum kits & Worlds, and CI cleanup:

- **50/50 Dual-Core Balance (`CPU0` / `CPU1`) + Accurate `CPU1 %` Meter:** Stereo Delay and 8-line Hadamard FDN Reverb (`fx_run`) are now pipelined (1 block) onto **CPU1** right after Sillon + Strings, dropping CPU0 from ~75–80% down to ~40–45% while CPU1 runs ~45–55% (`123 M insns/s` on CPU1, half the icache decodes). Fixed `audio_cpu1_pct` smoothing so it reflects full block load and decays cleanly to `0%` when idle.
- **`HOME 2/3` Direct Presence & Real Hit-Dispersion:** Normal `K1–K4` now directly control **Presence / Hit-Dispersion** (`DRN·P`, `MEL·D`, `DRM·D`, `FX·SP`) with `SEL+K1–K4` for Volumes, and `mel_density` / `drum_density` now genuinely scale Euclidean hits, probability, and ghosts from sparse (`0`) through faithful (`50`) to dense (`100`).
- **Studio-Refined Drum Kits, Canonical Tempos & Genre Drone Balances:** Replaced harsh 2.2 kHz ring-mod hats with silky 2-stage brushed air hats; replaced piercing high FM-bell perc on Cinema/Lo-Fi/Jazz/808/Micro with deep cinematic Taiko/Toms, warm wooden rims, and tactile micro-perc (Chiptune pulse stays exclusively in `SIL_KIT_CHIP`); calibrated all 56 Worlds' tempos and Drone-vs-Synth/Drums balances against iconic genre references.
- **Fixes & GitHub CI:** Fixed `char b[16]` stack buffer overflow on `ARP 2/2` (`Pendul · Octaves`), fixed text overlaps in `home_layers.png` and `evolve.png`, removed broken upstream `claude*.yml` / `same-samples.yml` workflows so GitHub CI runs Sillon's green test suite cleanly.

## Sillon 1.6.0 (2026-12)

The live-performance pass: the four stems are playable from HOME, the arpeggiator gains a detail page, Evolve gets
separate melody/rhythm/harmony/timbre amounts, and GLO shows the FM-1's real resources.

- **HOME 2/3 — Layers:** `DRONES / SYNTH / DRUMS / FX` with one-press mutes, four volumes, and a `SEL`-held presence
  macro per stem (cutoff/tone, melody density, drum dynamics, space). The bottom row stays a synth keyboard.
- **Melody density:** a real macro on HOME's Synth stem and on `SEQ 1 — Harmony` (`SEL + K4`) that adds passing notes
  on empty Euclidean steps, alongside the drums' ghost/accent life.
- **ARP 2/2 — Detail:** gate, 1–4× ratchet, accent, five chord voicings and a `Random` mode.
- **SEQ 5/5 — finer Evolve:** separate `MEL / RHY / HARM / TMBR` amounts, `Mutate / Reseed / Drift` modes, single-track
  or ALL targeting, and the same smooth 30 s default.
- **GLO 4/4 — Live Resources:** CPU0/CPU1 load, RAM and pool use, battery voltage/charge, uptime and xruns.
- **Docs and credits:** Sillon manuals (EN/FR) and the lineage Felucca → X0X/FoMni → Niagara Drift → Sillon are
  documented in README and LICENSING; the metadata files identify Sillon.
- **Tests:** the GitHub workflow now runs Sillon's own host suite and scenarios; the inherited Niagara recipes stay in
  the tree behind `OM_LEGACY_SCENARIOS=1`.

## 0.4 (2026-12)

Strings that ring in sympathy with the drones, six new voices for each drone, and noises tuned to them. An update from
0.3 or 0.3.1 keeps your sound and scenes. Tested on an older FM-1.

- **Strings:** eight strings tuned to a chord on drone I, ringing in sympathy with the drones, after Mutable
  Instruments Rings, on FX's third page. They run on the FM-1's second core.
- **Six engines:** each drone plays Wave or one of six engines from Mutable Instruments Plaits: Analog, Wavetable,
  Additive, Formant, String machine and Swarm (SEL + KNOB 1 / 3 on Osc). The LFO on an engine moves its two knobs,
  circling.
- **The noise:** each drone picks its own: white-pink, or Plaits' Filtered and Particle, tuned to the drone. Two new
  pages after ENV, Noise and Noise setup; each drone's noise has an LFO send of its own.
- **FX LFO:** the LFO moves the delay's time and repeats and the reverb's mix and Damp; D#5 picks LFO I, II or both.
- **Choices wait for your hand:** a knob or black key of several choices shows its list as you turn or tap, and the
  sound takes the one you rest on. A black key's first press opens its list; the SEL-held key map is gone.
- **One drone at a time:** stopped, HOME + PLAY starts drone I alone and SEL + PLAY drone II.
- **Scenes:** a scene's switches fade over part of its change, the partners' intervals slide, and each change eases
  in and out.
- **Gestures:** turn SELECT while holding one to latch it at that amount; Gesture time shows its value.
- **The filter LFO on the resonance** moves it where it rings, so every part of the sweep is heard.
- **A reverb type changed while playing** comes in at about the same level.
- **MIDI** has its own page (GLO's third): notes Off, Split or Multi, the channel, the split point, and Sync (moved
  from Setup 1).
- **Pages:** every button opens its first page; the LFO's go LFO sends, FX LFO, Mods. On every drone page SEL +
  KNOB 1 / 3 picks the kind of sound (Osc's engine, Noise's source).
- **The presets:** each gains one of 0.4's sounds, and four have new names: Vespers is Ethership, Piston Caravan,
  Telegraph Enigma, Tape Thrum. SEL + P16's key brings Bare in at once. A new FM-1 starts on P1 Niagara.
- **The site:** a printable cheat sheet for new players; Help's "Unbrick my FM-1" for an FM-1 that won't start; the
  sound over the USB cable, for recording into a computer, phone or tablet.
- **Fixed:** the newer FM-1s (the logo under the screen) showed washed-out colors or a blank screen; the reverb at Inf
  distorted when fully wet, worst on Chorus hall and Shimmer; Wander played a note as soon as it was turned on; the
  screen reader named where a scene's change came from instead of where it's going.

## 0.3.1 (2026-11)

Heavy sounds play smoothly, drone I can sit out on its own, and the manual is in Japanese. An update from 0.3 keeps
your sound and scenes, and 0.3 still reads a sound saved on 0.3.1. Tested on an older FM-1.

- **Heavy sounds:** with Shimmer, Feedback and a fast LFO at once, a page button could take a few tries and a change
  could drop the sound out for seconds. The audio now runs lighter (about 14 points of load) and every tap is seen.
- **Drone I out on its own:** HOME + PLAY fades drone I out and back in over the Fade time, beside SEL + PLAY for
  drone II. The header says I OUT.
- **SEL + a pitch knob glides when turned quickly:** a cent a click turned slowly, as before; turned quickly it sweeps
  freely between the notes.
- **The delay's Time bends** like tape when spun fast, instead of a short bright zip; a scene or preset that jumps
  the time swoops the echoes to it.
- **Headphones:** Tick held lightly with the drones low no longer throws the sound from side to side (a gentle cut
  under 12 Hz, before the output).
- **The gesture keys** light from dark as far as the gesture is heard, and every light on the panel fades without
  steps.
- **The screens:** Pitch draws the two drones' waves on one time line, so a pure interval stands still and a detune
  slides; turning a Reso or tapping a filter key grows that drone's filter curve to fill the picture. Space's labels
  are off the drawings and runaway's tail thins out; Setup 1 shows the shortest times as a jump; the header shows a
  held gesture where LOOP was.
- **The manual in Japanese,** every page (translated with AI; better wording welcome), and a careful pass over the
  English one, checked against the firmware.

## 0.3 (2026-11)

A new look on every page, sixteen new presets, eight gestures and eleven Tunings, with a manual that is now the
site's own pages. An update from 0.2 or 0.2.1 keeps your sound and scenes. Tested on an older FM-1; it saves on the
newer FM-1s' memory chip too, as 0.2.1 does.

- **A new look:** every page redrawn, dark and glowing, with a picture of the sound at the top and what you're turning
  under it. Whatever moves shows its value, and an LFO moving a setting moves its picture. Keys and buttons are named
  in boxes by their note. The panel's lights follow the screen: dark always means off, and when stopped only PLAY
  moves (it breathes).
- **Sixteen presets** in two banks, each its own mood and each moving over a minute: Niagara, Embers, Vespers,
  Dreamhouse, Abyss, Seance, Sonar, Sibyl, Howl, Cistern, Piston, Ashram, Telegraph, Tape, Falling and Bare. After an
  update, 0.2's presets that 0.3 doesn't keep (Eerie, Glass, Tanpura, Whistle, Cathedral, Metal) are in bank 6.
- **Eight gestures:** Weight, Shift, Clean and Wash on the top keys; Tick, Chord, Snarl and Stutter on keys 9–12, as
  deep as you press. Tap one in to stay; a scene saved with a gesture latched brings it back.
- **Eleven Tunings:** 12-tone, quarter tones, 19-, 31- and 53-tone, just, the harmonics, La Monte Young's, Lou
  Harrison's, the shrutis and Partch's 43 notes. The pitch knobs land on the Tuning's notes, the screen names the
  interval between the drones in the Tuning's own terms, and Partner, Shift, Wander and Chord follow it. A sound
  carries its Tuning. Tune A from 427 to 453 Hz.
- **Banks by number:** six of your own and two of presets, picked with SEL and a gesture key: 48 scenes of yours. A
  scene reads as 3.5 (bank 3, key 5).
- **New sounds:** a Shimmer reverb (one sparkling octave that washes in and out); Grain and Self delays whose echoes
  move their own time; a drive after the delay; cross-FM and Snarl, the drones bending each other's pitch; a Feedback
  that sings; each drone's own sub wave; pitch down to 2 Hz and the sub to 4 octaves down.
- **The LFO:** the stepped AND and OR waves; its slowest rate a cycle in 100 s; X-Wave and resonance turn
  at their ends, so every part of a sweep is heard.
- **MIDI clock:** the Swell, the LFO, the delay, Wander and Scene time follow it; Sync on Setup 1 lets the drone run
  free of it.
- **Pages:** HOME opens Drones (the levels and cutoffs), FX opens Space (the effects' amounts). Feedback moved to
  KNOB 1 on Life, Cross-mod to KNOB 4 on Mods, Tune to KNOB 2 on Setup 2 (a tip says so, once).
- **The motion loop** records gestures and scenes too.
- **Screen reader:** the screen as words, for Charles Vestal's FM-1 Screen Reader.
- **The installer** saves your sound and scenes before it installs, and its "Your sounds and scenes" card puts them
  back; a restore that is cut short finishes at the next start.
- **The manual** is now the site's own pages: Play it, Recipes, Reference, Shortcuts and Help, and feedback without an
  account.

## 0.2.1 (2026-11)

Getting on and off Niagara Drift, on every FM-1. The sound is the same as 0.2's, and an update from 0.2 keeps your
sound and scenes. Tested on an older FM-1; the newer FM-1s' memory chip hasn't been tried here yet.

- **Newer FM-1s:** 0.2 didn't recognize the memory chip of some newer FM-1s, so on those it couldn't save and ignored
  every install (it just started again). 0.2.1 works with any standard memory chip, and never ignores an install. An
  FM-1 like that still on 0.2 needs [M-Flasher](https://github.com/jvitkauskas/m-flasher) once to leave it: the
  install page's "Trouble installing?" shows how.
- **Back to M-VAVE's V16 or V15,** whichever bootloader the FM-1 has (0.2 took back only the version whose bootloader
  it already had, so an FM-1 with V15's refused V16). Charles Vestal's fix, from felucca-bsp.
- **The installer takes M-VAVE's V16** as well as V15 (M-VAVE's link now gives V16; V15 is linked on the Internet
  Archive). From 0.2, "Back to M-VAVE's firmware" updates Niagara Drift to 0.2.1 first, then writes M-VAVE's: one
  button.
- **"Trouble installing?"** on the install page, and in the manual: what to do when an install doesn't take.

## 0.2 (2026-10)

A calmer, deeper instrument: slow movement by default, gestures and presets to play, scenes in banks you can
crossfade with pressure. Tested on one FM-1. An update from 0.1 keeps your sound and scenes (scenes 1–12 go to
bank A, 13–16 to B1–B4).

- **A new starting sound** (Preset P1, Niagara): slow and breathing, the filters swept by the LFO, the Swell on,
  delay and reverb in.
- **Twelve Presets** (SEL + G5), fixed: Niagara, Abyss, Eerie, Glass, Heaven, Tanpura, Tape, Whistle, Howl,
  Cathedral, Metal, Clean; each its own sound, movement and effects, levelled to each other. With Pitch lock on they
  keep your pitch. A new FM-1 starts on them.
- **Gestures on D5–G5:** Weight (a full, warm bass), Shift (both drones move, up to a 5th either way), Clean (the
  dirt out, as loud), Wash (into the effects). Hold: in while held, out as slowly as you held it; tap: all the way,
  tap again to let go; SEL as you let go keeps it where it is. PRESETS sets **Gesture time** (x0.1–x10).
- **Scenes in banks:** 12 a bank on F3–C5; banks A, B, C and the Presets (SEL + D5..G5). A tap goes there over the
  Scene time.
- **Crossfade by pressure:** hold a scene key and press harder to move further into its scene; let go and the sound
  glides back. Press all the way to land in the scene (the key flashes); SEL while holding keeps the blend between
  the two. Pressure sensitivity is on Setup 2. The crossfade was Quixotic7's idea; the key pressure is read with
  MONK-1's method (Charles Vestal), from Velo's sensing.
- **Pitch lock** (black key 4), on at start: the pitch knobs and scenes leave the pitch alone.
- **The left encoders, always live:** SELECT the LFO rate, ALGORITHM Movement, PRESETS Gesture time; OCT− / OCT+
  pick LFO Wave I / II. Two pages on most page buttons (a button opens the one you last used).
- **New sounds and moves:** Age (tape: darker, hiss, wow and flutter), Wander (drone II's slow random melody on a
  scale), Pitch glide, Shift's move, the 17 partner intervals (each tempered, then just), a noise color blend.
- **New effects,** after ChoralRoot's (Quixotic7), written anew: a stereo delay (Tape, Wide, Ping-pong, Clean) and
  an eight-line reverb (Room, Hall, Cathedral, Chorus hall; length to Inf, a freeze). Feedback rings in key and holds
  its loudness.
- **The speaker and headphones:** the FM-1 hears which is in use; the speaker gets a low cut, headphones the full
  range. MASTER's top fifth drives the output harder at the same loudness.
- **Level** is an audio taper (saved sounds keep their loudness; the numbers read higher). Band-pass and high-pass
  keep their loudness at high resonance.
- **The screen** in the site's colors: what's turning shown large; SEL held draws the black keys as on the
  keyboard, and touching one names it. Lights at several brightnesses: the OCT lights pulse with the LFO waves, ARP
  breathes with the Swell.
- **Knobs** catch every click on slow, paused turns.
- **Saving and backups:** autosave 4 s after the last change, at most every 30 s. `fm1_install.py --backup` saves
  your sound, scenes and settings to a file and `--restore FILE` puts them back; installing over Niagara Drift from
  the terminal saves a backup first, in `~/niagara-drift-backups/` (the web installer doesn't yet).
- **The website:** the emulator's FM-1 labeled with what every control does, the manual in the order you meet it
  (presets, gestures, scenes first), a link preview and an icon.

Thanks to [ChoralRoot](https://github.com/Quixotic7/ChoralRootFM1) (Quixotic7) for the effects' design, the crossfade
idea and the idea of a backup before installing, and to [MONK-1](https://github.com/charlesvestal/fm1-monk) (Charles Vestal) for
reading key pressure.

## 0.1 beta (2026-10)

The first public version, tested on one FM-1.

- Two drones, each with X-Wave (sine → triangle → saw → square), pulse width, a partner oscillator (interval,
  detune, equal or just tuning), a sub (−1, −2 octaves, ⅓, ⅕), white or pink noise, a 12 dB low-, band- or
  high-pass filter and drive.
- Links: pitch link, hard sync, cross-mod (drone I moves drone II's cutoff).
- The Ultra LFO: one rate (a cycle in 50 s to 70 Hz), two waves of eight shapes, routed to pitch / X-Wave
  and cutoff / resonance; rate mod; lock to the Swell. Movement (OCT− / OCT+) scales every depth 0–200 %.
- The Swell: both drones breathing in time, with swing.
- Effects: a PT2399-style delay into a reverb (Room, Plate, Hall, Chorus hall); Feedback; Character; a Speaker
  low cut.
- Drift, Morph, 16 scenes on the white keys (the current one's key blinks), a 5-minute motion loop.
- SAVE writes at once, even while playing (the sound dips for ~50 ms); autosave when stopped.
- A browser emulator running the same code, and a web installer that can also put M-VAVE's firmware back.

Built on FoMni and X0X (Charles Vestal) and Felucca's FM-1 platform (Leo Kuroshita, Hügelton Instruments).
FoMni's own versions are kept as the tags `fomni-v0.1` … `fomni-v0.3.2`.
