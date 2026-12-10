---
title: Controls
intro: The 8 buttons, the left encoders, the 11 black keys and the 16 white keys
---

<!-- SPDX-License-Identifier: GPL-3.0-only -->

## 8 buttons, 8 sections

Tap a button to open its section; tap again to cycle through its pages. Hold a page button (> 0.4 s) to **peek**
at it and return to the previous page when you release.

| Button | Section | Pages |
|---|---|---|
| **HOME** | Live cockpit, layers, Director | `1/3` Sillon · `2/3` Layers · `3/3` Director |
| **SEQ** | Harmony and rhythm | `1/6` Harmony · `2/6` Euclid · `3/6` Groove · `4/6` Perc Kits · `5/6` Evolve · `6/6` User Seq |
| **EDIT** | Synth and bass | `1/4` Synth Voices · `2/4` Analog 3 · `3/4` Analog 3 Osc · `4/4` Bass Line |
| **ENV** | Drone engine | `1/5` Drones Mix · `2/5` Drones Wave · `3/5` Drones Sub · `4/5` Drones Life · `5/5` Drone Pulse |
| **ARP** | Arp and chord | `1/2` Arp · Chord · `2/2` Arp Detail |
| **FX** | Space and master FX | `1/3` Space · `2/3` FX Tone · `3/3` Live FX |
| **GLO** | Mixer and system | `1/4` Mixer · `2/4` Sillon Cfg · `3/4` MIDI · Clock · `4/4` Resources |
| **LFO** | Modulation | `1/3` LFO Matrix · `2/3` FX LFO · `3/3` Cross Mod |

![Sillon HOME 1/3](../../img/home.png)

## Global transport

| Control | What it does |
|---|---|
| **PLAY** | Starts or stops the drones and the sequencer together |
| **SEL + PLAY** | Fades drone II alone; **HOME + PLAY** fades drone I alone |
| **REC** | Motion loop: record knob moves, scenes and gestures, then loop or stop |
| **SAVE** | Saves the complete session atomically in Flash |
| **SEL + SAVE** | Undo the last scene recall |
| **OCT+ / OCT−** | On the Sillon pages: mutate / restore the anchor; **SEL + OCT** saves the anchor or rolls DICE |
| **SEL (hold > 0.45 s)** | Opens the bilingual help card for the current page |
| **SEL (with a knob)** | Fine steps and the gold `+SEL` second function |

## Left encoders

| Encoder | Where | What it does |
|---|---|---|
| **SELECT** | everywhere | Context: live chord, track, bass level, progression, evolve timer, arp mode, LFO rate on the drone pages |
| **ALGORITHM** | everywhere | Context: melody shape, bass tune, drum kit, synth voice, energy, movement |
| **PRESETS** | everywhere | Browses the 72 Worlds; **SEL + PRESETS** jumps between the 8 categories |

## Black keys 1–8

The first eight black keys are the quick actions of the current page. On **HOME** they pick chords; on **HOME 2/3**
they mute the five stems; on **SEQ** they pick tracks and mute parts; on **EDIT** they pick voices, waves and bass
intervals; on **GLO 1/4** they jump to the eight World categories. The exact labels are printed on the screen.

Black keys **9–11** are global: **9** switches the top-key bank or scene, **10** is `TEST` (solo preview), **11**
toggles `SONG` on the sequencer pages.

## White keys 1–16

On most pages the 16 white keys are a **playable synth keyboard** in the active scale. On **HOME 2/3** they are
the five stems and their mutes; on **GLO 1/4** they control drones, drums, arp latch and quick presets; on **ENV**
they recall scenes and gestures. Touch a white key while a World is playing and Sillon hands the melody to you,
then resumes after you let go.

## Screen header

![Sillon header and mixer](../../img/mixer.png)

The header shows the current page, the running state and the sound. The right side shows the World, key and
whether the sound has changed since it was saved. The footer under the screen is the live help for the four knobs.
