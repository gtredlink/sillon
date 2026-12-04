# Sillage · Style & Form Guide

This is the musical brief behind the Worlds, the seed/stream system and the long-form director. It is
deliberately constrained: **the style decides the rules, the seed chooses a take, the director shapes time**.

## 1. Seeds and independent streams

A World take is `World + Seed` (`000000–999999`). The same pair rebuilds the same piece. Each musical role
draws from its own deterministic stream:

```
stream(role, use) = hash(world_seed, world, role, use)
```

Roles: harmony, motif/lead, kick, snare, hat, perc, arp, sound/FX, evolve.
Uses: pattern, pitch, humanisation, mutation, sound.

Consequences:
- mutating HAT cannot move MOTIF, KICK or the harmony;
- a saved seed always means the same original take;
- `DICE` is a performance gesture, not a silent redefinition of the seed;
- the last eight cores (progression, bass map, groove) can be protected from repetition.

## 2. What each style needs

The rules below come from the genre's own practice, not from a generic "random notes" model.

### Lo-Fi
- 70–90 BPM, swing 30–45 %, softer on the kick, late snare.
- 2–4 bar loop, seventh/ninth chords, ii–V–I or falling progressions.
- one element at a time, 4/8-bar blocks; no big drop.
- intro (chords), A (drums+bass), B (melody), break (drums out), A (one change), outro.
- low-pass, tape/vinyl noise, low loudness, leave gaps.

### Cinema / OST
- leitmotif first: a short, recognisable idea, transformed by orchestration, harmony and register.
- pedal points, ostinati, 4–8 bar harmonic rhythm, long legato; tension/release through dynamics.
- form: intro → theme → build → climax/drop → contrast → break → return → outro.
- silence is an instrument; no constant lead.

### Games
- clean loops, short stingers, vertical layers; changes on bar/beat boundaries.
- straight timing by default: a swing percentage fights the Euclidean grid and makes the kit
  and the lead disagree.
- electronic kits are deterministic: kick, snare and hat do not drop steps, ghost or ratchet at
  random; only the perc gets a little air. A groove must be the same every bar to lock with the bass.

- clear 2-chord or 4-chord foundation, memorable 8th-note hook.
- intro → A → B → break → A' → outro; layers add/remove rather than hard cuts.
- must survive the hundredth repetition: small variations, not constant novelty.

### Ambient
- field, not narrative: long loops, incommensurate cycles, silence at least as long as sound.
- open fifths/sus2, slow attacks/releases, low note density, wide register, long reverb.
- no hard drop; changes are gradual and timbral more than melodic.
- intro/A/B/break/A/outro with very small variation on return.

### Electro
- 4/4, 8/16/32-bar phrases, pulse and syncopation.
- intro → groove → breakdown → build → drop → outro; one or two drops.
- tension through filter, riser, snare roll and space before the drop; not through random notes.
- second drop must add or vary something, never a copy.

### World
- modal, cyclic, ostinato-based; 6/8, 7/8, 3+3+2 and call-and-response are structural, not decoration.
- layered interlocking patterns; one pattern may vary while the others hold.
- intro → A → B → percussion break → A' → outro.
- ornamentation and micro-timing carry the life, not harmonic density.

### Focus
- steady, predictable, low cognitive load; 60–90 BPM, restrained dynamics.
- repetition with subtle variation; no catchy lead that steals attention.
- long A/B sections, very slow timbral movement, low density, long tails.
- avoid constant novelty and avoid dramatic drops.

## 3. Long-form director

The director owns **time and macro-dynamics**, never the stored player values:

- sections: `INTRO · A · B · BREAK · BUILD · DROP/CLIMAX · OUTRO`
- section lengths: 4/8/16/32 bars, style-dependent
- offsets: energy, melody density, drum density, mute mask, FX
- transitions on the bar line; targets smoothed over a few blocks
- repeated sections get a small variation (`dir_var`), but Ambient/Focus/Lo-Fi stay almost imperceptible
- user knobs are biases, not overwritten values;
- a **one-bar breath** at phrase ends removes an element (drums in the rhythmic styles, melody in Ambient/Focus)
  and lets the last tail ring: the form phrases instead of merely continuing;
- Evolve's **GRAVITY** is the distance limit: high gravity turns a reseed into a core-preserving mutation and
  stops harmonic jumps; low gravity lets the take travel;
- the last eight automatic cores are remembered, so the machine cannot hand back a World you just heard.

### Melodic development

A loop repeats; a player develops. Sillage now does both, with rules:

- **One harmonic frame.** A chord is root, third, fifth and seventh in semitones, found back in the scale.
  `degree + 2 / + 4` is not a triad on a five-note scale, and pretending it is was the source of many
  incoherences.
- **Progression in real pitch, and consonant.** A seven-note progression degree is mapped to the nearest
  degree of the chosen scale by pitch class; `VI` does not collapse to `I` on a pentatonic World. Diminished
  and augmented roots are skipped when a consonant degree is near, because the drone's fixed fifth cannot
  support them. Games use all four chords, not a two-chord shortcut: the bass must move with the melody.
- **Note ordinal, not metrical step.** A sparse Euclidean grid must still hear the whole contour, so the
  motif advances by notes played. The contour rotates a little each bar.
- **Phrase starts on the chord frame.** Root, then third, then fifth, then root at the cadence: the melody
  states the same foundation as the bass/drone without repeating one note forever.
- **Variation periods.** Two bars on the fast styles, eight in Cinema. Most passing notes move by one scale
  degree; every fourth phrase opens the tail by two.
- **Per-World dosage.** Each style has its own amount (Lo-Fi 45, Cinema 35, Games 55, Ambient 20, Electro 75,
  World 50, Focus 20, ±10 by seed); `SEL + K4` on the Director trims it. Ambient/Focus keep one contour and
  only a sparse passing-note change every eight bars.
- **AUTO ARP is an accompaniment, not a second lead.** On non-Ambient Worlds a quiet chord-tone
  arpeggio fills the Motif's rests (Up/Converge/Pendulum/Thumb by style, octave down on Lo-Fi/Cinema,
  occasional octave answer on Electro). It is short and low-velocity; the Motif keeps the melody.
- **The arp is the reference.** The live arpeggiator already sounded coherent; the melody now uses the same
  chord-tone offsets, and Electro's ostinato is an actual chord-tone arp.

This is the anti-AI-slop rule: **one clear idea, stated, developed, contrasted, restated and left to breathe**.
Randomness is only allowed inside the constraints.

## 4. User Seq (the exception that proves the rule)

The generator is a fallback, not a prison. `SEQ 6/6 — User Seq` records a played melody into a 32-step grid and
loops it over the Motif. `AUTO` returns the same generated pattern that Evolve/Mutate/Dice have been shaping while
the user loop was in front. This is a deliberate escape hatch: the player can state an idea, keep it stable, and
hand the arrangement back to the director when they want the machine to breathe again.

## 5. What the other FM-1 ambient ROMs teach

- **AISLING (Irish ambient):** an explicit arc (EMERGE → FLOW → SOLO → BRIDGE), Energy that follows the arc,
  a lead that *takes the player's phrase as its theme* and develops it, and Memory that decides how long an idea
  stays. Sillage now echoes that with **HOME 3/3 Director** (arc/sections, energy) and **SEQ 6/6 User Seq** (your
  phrase becomes the Motif).
- **AMB-1 / DUB-1:** the Form page's **Energy, Vary, Motion, Drift** — variation as slow rides and moves, not
  random note churn; an eight-bar arrangement with a break and intro/main/outro. Sillage's director uses the same
  principle: section-level moves, smooth targets, and a break that removes weight instead of adding noise.
- **Tessera:** **PIECE** (a 1-minute to 4-hour shape), **CHAIN** (shared sections), **ENERGY** as a 3–6-minute
  tide with rests, **EVOLVE/GRAVITY** (mutate but stay near home). Sillage adopts the shared form and energy
  offsets; Sillage now has that **GRAVITY** (`SEQ 5/5`, `K4`) and the phrase-end breath.
- **ZEN-1:** “nothing is a loop”; rests, echoes, nature and a breathing drone do the work. Sillage's Ambient/Focus
  plans keep drums out of the intro/outro and use long, quiet sections rather than constant events.
- **AmbWave:** roles (TIDE, TEXTURE, CLOUD, PULSE, DRONE) and an autonomous drone foundation. Sillage already has
  Drones + Motif + Drums + FX; the role idea is useful for future per-World arrangement.
- **OFFWORLD / GRAV-1 / Penumbra:** space/film atmosphere comes from a pedal, slow swells and a few high-detail
  events, not from density.

What **not** to copy: a full song arranger, constant “shake all”, or dozens of simultaneous generators. Sillage is
a live instrument; it should keep one clear identity and let the director create contrast around it.

## 6. Composer rules to keep in the DNA

- **Hans Zimmer:** pedal/ostinato, additive layering, slow harmonic rhythm, long build, one rhythmic idea
  transformed by texture and register. Never busy for the sake of busy.
- **John Williams:** leitmotif first; transform it through orchestration, harmony and rhythm. Strong cadences,
  clear tonal centres, heroic fifths, counter-lines that support the theme.
- **Danny Elfman:** minor/modal colour, chromatic turns, odd accents, gothic whimsy; contrast dark and bright
  versions of the same motif.
- **Brian Eno:** ambient as a field, not a narrative; incommensurate loops, silence at least as long as sound,
  few elements, gradual timbral change.
- **Max Richter / Nils Frahm:** repetitive cells, slow emotional arc, felt/close timbre, long tails, restraint.
- **Joe Hisaishi / Vangelis / Bernard Herrmann:** lush 7th/9th harmony and nostalgic contour; broad slow swells;
  dissonant minor-major colour and ostinato for tension.

These are constraints for the generator: **state the idea, develop it, contrast it, let it breathe**.

## 7. Adding a theme or a style

A new World or section plan is allowed only if it passes all of these:

1. **Harmonic safety.** Every generated note is in the scale and the active chord; strong beats stay within one
   degree of a chord tone. No "wrong note" is possible, even after a seed change or a progression change.
2. **An identity you can hum.** The motif has a short contour and a rhythm that survives mutation and orchestration;
   the core bits are protected, the ornaments move.
3. **A real form.** Intro, statement, contrast, return and a breath. A new style must say what its intro, A, B,
   break and outro actually remove or add, not just rename a loop.
4. **Restraint.** Ambient/Focus must be listenable for hours: no constant lead, no drop, no density that keeps
   rising. Cinema may build, but it must also release.
5. **A reason to exist.** The style must differ in tempo, scale, progression, articulation or orchestration — not
   only in name. If it cannot be told apart blind, it is a variation, not a new World.
6. **It passes the ear test.** Render a two-minute take, then a ten-minute one. If the second half has nothing to
   say, the theme is not ready.

## 8. Sources consulted

- Brian Eno on ambient/generative music and incommensurate loops: The Wire 1995; Pitchfork 2017;
  "Music for Airports" analyses.
- Film music: leitmotif, thematic transformation, pedal/ostinato and tension/release (music-in-film
  teaching resources; film-music analysis on Williams/Barry/Herrmann).
- Lo-fi: 2–4 bar loops, 7th/9th harmony, 4/8-bar arrangement blocks, swing and late snare (Native
  Instruments, EDMProd, RouteNote, Zynthion guides).
- Games: horizontal re-sequencing, vertical layering, stingers and seamless loops (Berklee Online,
  Audiokinetic, Game Developer/GDC).
- Electronic: 8/16/32-bar phrases, intro/build/drop/breakdown (Ableton's *Making Music*, EDM arrangement
  guides).
- World: ostinato, cyclic form, call-and-response, interlocking patterns (World Music textbooks,
  GlobalMusix, ethnomusicology resources).
- Focus: repetition with variation, predictable pulse, low dynamic swing, no constant novelty
  (background-music/attention research summaries).
- FM-1 ambient/OST ROM manuals read for ideas only (no code copied): **AISLING** (arc, Energy, theme-taking,
  Memory), **AMB-1 / DUB-1** (Form: Energy/Vary/Motion/Drift, eight-bar arrangement, break/outro),
  **Tessera** (PIECE, CHAIN, ENERGY tide with rests, EVOLVE/GRAVITY), **ZEN-1** (rests, breathing drone,
  “nothing is a loop”), **AmbWave** (TIDE/TEXTURE/CLOUD/PULSE/DRONE roles), **OFFWORLD / Penumbra**
  (pedal, swells, few high-detail events), **Satie-1** (mood + evolve), **Sloop/Videodrome** (song sections,
  fills, voice leading), **Echofield** (performance effects, not arrangement), **ChoralRoot** (dedicated
  chord-locked bass voice + consonant chord-tone arpeggiator melodies gated by active-note percentage).
