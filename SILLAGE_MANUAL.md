# SILLAGE v1.5.1 — Manuel complet d'utilisation (M-VAVE FM-1)

> **Astuce ultime — Aide intégrée à l'écran :** Maintenez **`SEL`** plus de **0,45 seconde** sur **n'importe quelle page** pour afficher instantanément la fiche d'aide contextuelle (touches du haut, touches du bas, encodeurs et `OCT+/-`) directement sur l'écran du FM-1 !

**Sillage** est un synthétiseur d'improvisation live et de sound design global pour le **M-VAVE FM-1**, conçu pour l'**Ambient**, le **Lo-Fi**, et la **musique de films / jeux vidéo**.
Il garantit la cohérence musicale en temps réel grâce à son **Cerveau Harmonique**, tout en offrant un moteur de nappes profondes, un synthé **3 oscillateurs analogique (`Analog 3`)**, **12 autres voix mélodiques**, un **Arpégiateur / Accord permanent**, **8 Drum Kits**, un **séquenceur euclidien 5 pistes** et un moteur **`Evolve` temporisé** (10 s à 10 min).

---

## 1. Architecture des 8 boutons (1 bouton = 1 section)

Appuyez sur un bouton pour ouvrir sa section ; appuyez à nouveau pour parcourir ses sous-pages. Maintenez un bouton > 0,4 s pour jeter un coup d'œil (*Peek*) et revenir automatiquement à la page précédente en relâchant.

| Bouton | Section | Sous-pages | KNOB 1 (+ `SEL`) | KNOB 2 (+ `SEL`) | KNOB 3 (+ `SEL`) | KNOB 4 (+ `SEL`) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **`HOME`** | **Cockpit Live** *(1/1)* | **1. `Sillage`** *(Accueil)* | `DRONE` / `+DCUT` | `MOTIF` / `+VOIC` | `PERC` / `+KIT` | `ENRGY` / `+LOCK` |
| **`ENV`** | **MOTEUR DRONES** *(1/5 → 5/5, tout regroupé)* | **1. `Drones Mix`**<br>**2. `Drones Wave`**<br>**3. `Drones Sub`**<br>**4. `Drones Life`**<br>**5. `Drone Pulse`** *(SEL+ENV)* | Level I / `+Pitch I`<br>Wave I / `+Eng I`<br>Osc/Sub I / `+SubW I`<br>Feedback / `+Noise I`<br>Rate / `+Tuning` | Cutoff I / `+Reso I`<br>PW I / `+Harm I`<br>Drive I<br>Drift / `+Color I`<br>Depth / `+440Hz` | Level II / `+Pitch II`<br>Wave II / `+Eng II`<br>Osc/Sub II / `+SubW II`<br>Character / `+Noise II`<br>Shape / `+Stereo` | Cutoff II / `+Reso II`<br>PW II / `+Harm II`<br>Drive II<br>Age / `+Color II`<br>Swing / `+Press` |
| **`EDIT`** | **SYNTHÉ & 3 OSCILLATEURS** | **1. `Synth Voices`**<br>**2. `Analog 3`** *(Ladder)*<br>**3. `Analog 3 Osc`** *(Osc 1/2/3)* | `LEVEL` / `+OCT`<br>`OSC 2` (Det/5th/Oct)<br>`WAVE` *(5 ondes)* | `VOICE` (13 voix)<br>`SUB 3` (-1 oct)<br>`OCT` *(-2..+2)* | `TONE` / `+DEC`<br>`LADDR` / `+RESO`<br>`TUNE` *(cents)* / `+CUT` | `FX` / `+LOCK`<br>`DRIVE` / `+GLID`<br>`MIX` *(0–100)* / `+RES` |
| **`ARP`** | **ARP · CHORD** *(100 % Synthé)* | **1. `Arp · Chord`** | `MODE` *(Off/Up/Dn/Pend/Chord)* | `RATE` *(1/16..1 bar)* | `SPAN` *(1–3 oct)* | `LATCH` *(Hold)* / `+PULS` |
| **`SEQ`** | **HARMONIE · EUCLID · GROOVE · PERC · EVOLVE** | **1. `Harmony`**<br>**2. `Euclid`**<br>**3. `Groove`**<br>**4. `Perc Kits`**<br>**5. `Evolve`** | `BPM` / `+BARS`<br>`LEN` *(1–32)*<br>`ACCNT` *(0–100%)*<br>`LEVEL` / `+KIT` *(8)*<br>`TIMER` / `+TGT` *(ALL/piste)* | `SCALE` *(8 gammes)*<br>`HITS` *(0–LEN)*<br>`GHOST` *(0–100%)*<br>`TONE`<br>`MEL%` / `+JRNY` *(Off/Cat/All)* | `PROG` *(7)* / `+SHP`<br>`ROT` / `+DIV`<br>`RTCHT` *(0–100%)*<br>`DECAY`<br>`PRC%` *(0–100%)* | `ENERGY` *(0–100)*<br>`PROB` / `+EVRY`<br>`SWING` *(0–50%)*<br>`FX`<br>`DRIFT` / `+NOW` |
| **`LFO`** | **MODULATION** | **1. `LFO Matrix`**<br>**2. `FX LFO`**<br>**3. `Cross Mod`** | Osc LFO I<br>Dly Time LFO<br>Speed Mod | Filt LFO I / `+Nz`<br>Dly Rep LFO<br>Source | Osc LFO II<br>Rev Mix LFO<br>*(vide)* | Filt LFO II / `+Nz`<br>Rev Damp LFO<br>Cross-Mod Amt |
| **`FX`** | **ESPACE & CORDES** | **1. `Space`**<br>**2. `FX Tone`**<br>**3. `Strings`** | Dly Repeats<br>Dly Drive<br>Strings Mix | Dly Mix<br>Dly Time / `+Type`<br>Strings Chord | Rev Length *(→Inf)*<br>Rev Damp<br>Strings Tone / `+Hol` | Rev Mix<br>Rev Type / `+Route`<br>Strings Length |
| **`GLO`** | **MIXER & RÉGLAGES FIRMWARE** *(1/3 → 3/3)* | **1. `Mixer`** *(mutes + 7 cat.)*<br>**2. `Sillage Cfg`** *(settings)*<br>**3. `MIDI · Clock`** | `DRONE` / `+MANU`<br>`MANU` *(ON/OFF)* / `+BPM`<br>MIDI Mode | `OSC`<br>`EVOLV` *(30s)* / `+LOCK`<br>Channel | `PERC`<br>`SWING` / `+DICE`<br>Split Note | `BPM` / `+ENRG`<br>`CLOCK` *(INT/SYNC)* / `+SEQ`<br>Clock Sync |

---

## 2. Contrôles globaux (toujours actifs)

| Contrôle | Action principale | Avec **`SEL`** maintenu |
| :--- | :--- | :--- |
| **`PLAY`** | Démarre / arrête **Drones + Séquenceur** ensemble | `SEL + PLAY` : Coupe / remet le Drone II · `HOME + PLAY` : Coupe / remet le Drone I |
| **`REC`** | **Motion Loop** : 1er appui = enregistre potards/scènes/gestes · 2e = boucle · 3e = stop | — |
| **`SAVE`** | Sauvegarde **tout** en Flash atomique A/B CRC-32 (Drones + toute la session Sillage : BPM, gamme, progression, Analog 3, Motif, Drum Kit, Euclid, Arp/Chord, Evolve) | `SEL + SAVE` : **UNDO** (revient avant le dernier rappel de scène) |
| **`OCT+`** | Sur pages **Sillage** (`HOME/EDIT/ARP/SEQ`) : **Mutate** *(ou **Evolve Now** sur `Evolve`)*<br>Sur pages **Drones/LFO/FX** : Forme d'onde LFO II suivante | Sur **Sillage** : **DICE** (génère un nouveau groove complet)<br>Sur **Drones** : Forme d'onde LFO II précédente |
| **`OCT-`** | Sur pages **Sillage** : **Anchor Restore** *(annule les mutations et revient à l'ancre)*<br>Sur pages **Drones/LFO/FX** : Forme d'onde LFO I suivante | Sur **Sillage** : **Save Anchor** *(sauve le motif actuel comme ancre)*<br>Sur **Drones** : Forme d'onde LFO I précédente |
| **`SELECT`** *(encodeur haut gauche)* | **Contextuel !** *(voir tableau ci-dessous : Piste Euclid, Accord Live, Progression, Timer Evolve, Octave Osc, Mode Arp — ou LFO Rate sur Drones)* | — |
| **`ALGORITHM`** *(encodeur milieu gauche)* | **Contextuel !** *(Contour mélodique, Gamme, Drum Kit 1–8, Voix Osc 1–13, Energy — ou Movement sur Drones)* | — |
| **`PRESETS`** *(encodeur bas gauche)* | **Unifié PARTOUT (100 % des pages) !** Parcourt les **56 Mondes** (7 catégories × 8) avec fondu doux ~1,6 s des Drones/FX · **`SEL` + `PRESETS`** : saute directement de catégorie (`LO-FI → CINEMA → GAMES → AMBIENT → ELECTRO → WORLD → FOCUS`) | — |

### Détail des 3 encodeurs de gauche (`SELECT`, `ALGORITHM`, `PRESETS`) selon la page

| Page active | **`SELECT`** | **`ALGORITHM`** | **`PRESETS`** |
| :--- | :--- | :--- | :--- |
| **`HOME` — `Sillage`** | **Accord Live** (`AUTO`, `I`–`VII`) | **Voix Oscillateur** (1–13) | **56 Mondes** (`SEL`: Catégorie) |
| **`SEQ 1` — `Harmony`** | **Progression d'accords** (7) | **Gamme** (8) | **56 Mondes** (`SEL`: Catégorie) |
| **`SEQ 2` — `Euclid`** | **Piste active** (`Motif → Kick → Snare → Hat → Perc`) | **Contour mélodique** (6) | **56 Mondes** (`SEL`: Catégorie) |
| **`SEQ 3` — `Groove`** | **Piste active** (`Motif → Kick → Snare → Hat → Perc`) | **Energy Macro** (0–100) | **56 Mondes** (`SEL`: Catégorie) |
| **`SEQ 4` — `Perc Kits`** | **Piste Perc** (`Kick / Snare / Hat / Perc`) | **Drum Kit** (1–8) | **56 Mondes** (`SEL`: Catégorie) |
| **`SEQ 5` — `Evolve`** | **Timer Evolve** (`Off, 10s..10m`) | **Energy Macro** (0–100) | **56 Mondes** (`SEL`: Catégorie) |
| **`EDIT` — `Osc / Analog 3`** | **Octave** (`-2` à `+2`) | **Voix Oscillateur** (1–13) | **56 Mondes** (`SEL`: Catégorie) |
| **`ARP 1` — `Arp · Chord`** | **Mode Arp/Chord** (`Off..Chord`) | **Voix Oscillateur** (1–13) | **56 Mondes** (`SEL`: Catégorie) |
| **`ENV` (Drones) / `LFO` / `FX` / `GLO`** | `LFO Rate` | `Movement` | `Gesture Time` |

---

## 3. Guide complet des 11 Touches Noires (Ligne du haut = Sélections rapides en 1 clic)

La **ligne du haut** (11 touches noires) sert de **barre de sélection rapide en 1 clic** adaptée à chaque page, tandis que la **ligne du bas** (16 touches blanches) reste le **clavier synthé jouable en live** !

| Page affichée | Touches noires (Ligne du haut, 1 à 11) |
| :--- | :--- |
| **`HOME` (`Sillage`)** | **1–7** : Accords Live `I–VII` · **8** : `AUTO PROG` · **9** : `HARM LOCK` · **10** : Mode Arp/Chord · **11** : Catégorie de Mondes suivante |
| **`EDIT 1` (`Osc Synth`)** | **1–11** : **Choix direct en 1 clic des 11 voix synthé** (`Analog 3, Pluck, Bell FM, LoFi Key, Warm Ld, Chip OST, Glass, Tape Pno, Bowed, MusicBox, Harp`) |
| **`EDIT 2` (`Analog 3`)** | **1–8** : **8 Patchs Analog 3 instantanés** *(Moog Bass, Warm Lead, Brass Pad, Acid Sq, Sub Drone, Pluck Ld, 5ths Lead, Space Gld)* · **9** : Mode Arp · **10** : Arp Latch · **11** : Harm Lock |
| **`EDIT 3` (`Analog 3 Osc`)** | **1–3** : **Choix direct `OSC 1 / OSC 2 / OSC 3`** *(indépendants façon Minimoog)* · **4–8** : **Onde** (`Saw, Tri, Square, Pulse, Sine`) · **9** : Arp · **10** : Latch · **11** : Harm Lock |
| **`ARP 1` (`Arp · Chord`)** | **1–5** : **Mode Arp/Chord en 1 clic** *(Off, Arp Up, Arp Dn, Pendul, Chord)* · **6** : Latch · **7** : Harm Lock · **8–11** : Accords rapides `I, IV, V, VI` |
| **`SEQ` (`Harmony / Euclid / Groove`)** | **1–5** : Sélection piste (`Motif..Perc` — **2e appui = `ALL`** !) · **6–10** : Mute/Unmute piste (`Motif..Perc`) · **11** : **Seq Run / Stop** |
| **`SEQ 5` (`Evolve`)** | **1–5** : Cible d'évolution (`Motif..Perc` — **2e appui = `ALL`** !) · **6–10** : Mute/Unmute piste · **11** : **Seq Run / Stop** |
| **`SEQ 4` (`Perc Kits`)** | **1–8** : **Choix direct des 8 Drum Kits en 1 clic** · **9** : Mute All Drums · **10** : Seq Run / Stop · **11** : **DICE** *(nouveau groove)* |
| **`GLO 1` (`Mixer`)** | **1–7** : **Saut direct en 1 clic vers les 7 catégories de Mondes** (`LO-FI, CINEMA, GAMES, AMBIENT, ELECTRO, WORLD, FOCUS`) · **8** : Monde suivant · **9** : Arp Latch · **10** : Seq Run · **11** : Unmute All |
| **`ENV` (Drones) / `FX` / `GLO 2–4`** | Commutateurs Drones (`Partner, Sub, Filtre I/II, Pitch Lock, LFO Reset, Pitch Link, Hard Sync, Cross-Mod`) |
| **`LFO` (`LFO Matrix / FX LFO / Cross Mod`)** | Routage LFO (`I / II / I+II` sur Osc, Filtre et FX) |

---

## 4. Guide complet des 16 Touches Blanches (Ligne du bas = Clavier Synthé & Pads)

| Menu affiché | Touches blanches 1–8 (`F3–F4`) | Touches blanches 9–12 (`G4–C5`) | Touches blanches 13–16 (`D5–G5`) |
| :--- | :--- | :--- | :--- |
| **`HOME` · `EDIT` · `ARP` · `SEQ` (`1–3, 5`) · `FX` · `LFO` · `GLO` (`2–3`)** | **Clavier synthé toujours jouable en live** sur la gamme active *(avec reprise en main intelligente sur `Analog 3` ou les 12 autres voix + Arp/Chord !)* | Suite du clavier synthé *(octave supérieure)* | Suite du clavier synthé *(aigus)* |
| **`SEQ 4` (`Perc Kits`)** | **1–4** : **Pads Live** (`Kick, Snare, Hat, Perc`)<br>**5–8** : Perc accordée sur l'accord | **9–11** : Suite perc accordée<br>**12** : Mute `Motif` | **13–16** : Mute `Kick, Snare, Hat, Perc` |
| **`GLO 1` (`Mixer`)** | **1** : Drone I · **2** : Drone II · **3** : Osc/Motif · **4** : Kick · **5** : Snare · **6** : Hat · **7** : Perc · **8** : **ALL DRUMS** | **9** : **ALL DRONES** · **10** : Arp Latch · **11** : Seq Run/Stop · **12** : **UNMUTE ALL** | **13–16** : Presets rapides 1–4 (`SEL` : 5–8) |
| **`ENV` (Drones) / `FX` / `LFO` / `GLO 2–4`** | **Scènes 1–8** *(appui = morph, pression forte = crossfade, `SAVE` + touche = mémoriser)* | **Gestes à la pression** : `Tick, Chord, Snarl, Stutter` *(`SEL` + touche = changer de banque)* | **Gestes temporels** : `Weight, Shift, Clean, Wash` *(`SEL` + touche = changer de banque)* |

---

## 4b. Les 56 Mondes / Thèmes (7 catégories × 8)

Tournez **`PRESETS`** pour parcourir, ou **`SEL` + `PRESETS`** pour sauter directement d'une catégorie à l'autre. Chaque preset est intégralement modifiable en live (`Energy`, `Euclid` `LEN / HITS / ROT / PROB`, et `Groove` `ACCNT / GHOST / RTCHT / SWING`) :

- **1. `LO-FI` (1–8)** : *LoFi Rain, LoFi Study, LoFi Vinyl, LoFi Tokyo, LoFi Coffee, LoFi Tape, LoFi Soul, LoFi 808*
- **2. `CINEMA` (9–16)** : *Cine Drama, Cine Romance, Cine Horror, Cine Noir, Cine SciFi, Cine Action, Cine Western, Cine Epic*
- **3. `GAMES` (17–24)** : *Game Quest, Game Boss, Game Town, Game Dungeon, Game Cyber, Ghibli Box, Game Retro, Game Stealth*
- **4. `AMBIENT` (25–32)** : *Amb Mist, Amb Space, Amb Forest, Temple Zen, Mid Dub, Amb Ocean, Afro Pulse, IDM Glitch*
- **5. `ELECTRO` (33–40)** : *Synthwave, Berlin School, Trip-Hop, Downtempo, Dream Pop, Vaporwave, Krautrock, Acid Drift*
- **6. `WORLD` (41–48)** : *Nordic Ice, Celtic 6/8, Desert, Gamelan, Bossa LoFi, Balkan 7/8, Medieval, Tibetan*
- **7. `FOCUS` (49–56)** : *Deep Sleep, Rain Drops, Night Train, Dawn Light, Submerge, Alpha Flow, Cloud Nine, Zero Gravity*

---

## Aperçu des écrans (Look & Feel unifié Sillage v1.5.1)

| Cockpit (`HOME`) | Drones Mix (`ENV 1/5`) | Analog 3 Osc (`EDIT 3/3`) | Aide (`SEL` maintenu) |
| :---: | :---: | :---: | :---: |
| ![Cockpit](docs/screens/home.png) | ![Drones Mix](docs/screens/drones_mix.png) | ![Analog 3 Osc](docs/screens/analog3_osc.png) | ![Aide SEL](docs/screens/help.png) |

| Euclid (`SEQ 2/5`) | Groove (`SEQ 3/5`) | Evolve (`SEQ 5/5`) | Mixer (`GLO 1/3`) |
| :---: | :---: | :---: | :---: |
| ![Euclid](docs/screens/euclid.png) | ![Groove](docs/screens/groove.png) | ![Evolve](docs/screens/evolve.png) | ![Mixer](docs/screens/mixer.png) |

---

## 5. Recettes d'improvisation live

1. **Ambient autonome qui évolue seul pendant 20 minutes** :
   - `PLAY` → `SEQ` (page 1 `Harmony`) → Touche blanche **15** (*Amb Mist*) ou `SEL` + **16** (*Temple Zen*).
   - `SEQ` (page 4 `Evolve`) → `TIMER = 30s` (ou `2 min`), `MEL% = 45`, `PRC% = 30`, `DRIFT = 40`.
   - Laisse tourner : la mélodie, les percussions et l'énergie respirent et se renouvellent sans jamais sortir de la gamme ni de l'harmonie.
2. **Solo Analog 3 (Minimoog) sur progression cinématique** :
   - `EDIT` → `Analog 3` (2e appui).
   - Main gauche sur les **touches noires 1–7** (`i → VI → III → VII`), main droite sur les **touches blanches** avec `GLIDE` (`SEL` + KNOB 4) à 35 et `LADDR` (KNOB 3) balayé en direct !
3. **Arpège / Accord permanent & Reprise en main live** :
   - Dès que tu joues sur les touches blanches (ou actives `ARP › Latch`), la mélodie automatique s'efface automatiquement pour te laisser la main sur les oscillateurs pendant que les Drones et les percussions continuent de tourner, puis revient en douceur ~4 s après avoir lâché le clavier !
   - `ARP` → `MODE = Arp Up` (ou `Chord`), `RATE = 1/8`, `LATCH = HOLD` : appuie sur une touche blanche pour lancer l'arpège, puis passe sur `EDIT` (`Analog 3` / `Analog 3 Osc`) ou `FX` pour sculpter à deux mains !
