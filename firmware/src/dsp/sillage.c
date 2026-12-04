/* SPDX-License-Identifier: GPL-3.0-only */
/* Sillage v0.2 DSP, Mathematical Harmonic Brain & Euclidean/Generative Sequencer.
 * Included directly by drone.c (unity compilation unit at -O2 -ffp-contract=off).
 * Single-precision float only (no libm, no double). */
#include "sillage.h"

sil_state_t sil;

const char *const SIL_TR_NAME[SIL_NTRACKS] = {"Motif", "Kick", "Snare", "Hat", "Perc"};
const char *const SIL_VOICE_NAME[SIL_NVOICES] = {
    "Analog 3", "Pluck", "Bell FM", "LoFi Key", "Warm Ld", "Chip OST", "Glass", "Tape Pno", "Bowed",
    "MusicBox", "Organ", "Harp", "Sub Bass"
};
const char *const SIL_KIT_NAME[SIL_NKITS] = {
    "LoFi Tape", "Cinematic", "Micro IDM", "Tribal", "Analog 808", "Vinyl Jazz", "Dark Dub", "Chiptune"
};
const char *const SIL_SCALE_NAME[SIL_NSCALES] = {
    "Minor", "Dorian", "Lydian", "Hirajoshi", "Pent Min", "Pent Maj", "Whole", "Harm Min"
};
const char *const SIL_PROG_NAME[SIL_NPROGS] = {
    "Hold", "Cinema", "LoFi Jazz", "Ghibli", "Ambient", "Dark OST", "Epic"
};
const char *const SIL_DEG_NAME[7] = {"I", "II", "III", "IV", "V", "VI", "VII"};
const char *const SIL_CONTOUR_NAME[SIL_NCONTOURS] = {
    "Ostinato", "Arp", "Pendulum", "Drift", "Call-Rsp", "Fifths"
};
const char *const SIL_DIV_NAME[SIL_NDIVS] = {"1/16", "1/8", "1/8T", "1/4", "1/2", "1 bar", "1/12"};
const char *const SIL_EVERY_NAME[SIL_NEVERY] = {"Off", "1 bar", "2 bars", "4 bars", "8 bars"};
const char *const SIL_PRESET_NAME[SIL_NPRESETS] = {
    /* 0..7: LO-FI */
    "LoFi Rain", "LoFi Study", "LoFi Vinyl", "LoFi Tokyo", "LoFi Coffe", "LoFi Tape", "LoFi Soul", "LoFi 808",
    /* 8..15: CINEMA */
    "Cine Drama", "Cine Roman", "Cine Horr", "Cine Noir", "Cine SciFi", "Cine Actn", "Cine West", "Cine Epic",
    /* 16..23: GAMES */
    "Game Quest", "Game Boss", "Game Town", "Game Dung", "Game Cyber", "Ghibli Box", "Game Retro", "Game Steal",
    /* 24..31: AMBIENT */
    "Amb Mist", "Amb Space", "Amb Forest", "Temple Zen", "Mid Dub", "Amb Ocean", "Afro Pulse", "IDM Glitch",
    /* 32..39: ELECTRO */
    "Synthwave", "Berlin Sch", "Trip-Hop", "Downtempo", "Dream Pop", "Vaporwave", "Krautrock", "Acid Drift",
    /* 40..47: WORLD */
    "Nordic Ice", "Celtic 6/8", "Desert", "Gamelan", "Bossa LoFi", "Balkan 7/8", "Medieval", "Tibetan",
    /* 48..55: FOCUS */
    "Deep Sleep", "Rain Drops", "Night Trn", "Dawn Light", "Submerge", "Alpha Flow", "Cloud Nine", "Zero Grav"
};

/* Compact 32-theme preset table in Flash (4 categories x 8, 0 bytes RAM!) */
typedef struct {
    uint8_t bpm, scale, prog, cbars, contour, mood;
    uint8_t m_lvl, m_voice, m_tone, m_dec, m_send;
    int8_t  m_oct;
    uint8_t p_lvl, p_kit, p_tone, p_dec, p_send;
    uint8_t tr[SIL_NTRACKS][6]; /* len, hits, rot, div, prob, mute */
} sil_preset_def_t;

static const sil_preset_def_t SIL_PRESETS[SIL_NPRESETS] = {
    /* === 0..7: LO-FI (Nujabes / J Dilla / Lofi Girl: 72..88 BPM) === */
    {78, 1, 2, 2, 4, 52, 62, SIL_V_TAPE_PNO, 48, 64, 62, 1, 46, SIL_KIT_LOFI, 42, 45, 25,
     {{16,5,0,1,82,0}, {16,3,0,0,90,0}, {16,2,4,0,85,0}, {16,5,1,0,62,0}, {12,3,2,1,52,0}}},
    {84, 5, 3, 2, 0, 55, 60, SIL_V_LOFI, 52, 58, 52, 1, 48, SIL_KIT_LOFI, 46, 42, 20,
     {{16,6,0,1,84,0}, {16,4,0,0,92,0}, {16,2,4,0,90,0}, {16,7,0,0,66,0}, {16,3,3,1,48,0}}},
    {74, 0, 4, 4, 3, 44, 60, SIL_V_ORGAN, 42, 76, 68, 0, 42, SIL_KIT_JAZZ, 40, 52, 32,
     {{12,4,0,1,78,0}, {12,2,0,1,80,0}, {12,2,3,1,72,0}, {12,5,1,1,58,0}, {12,3,2,1,48,0}}},
    {82, 3, 2, 2, 4, 50, 62, SIL_V_MBOX, 54, 68, 64, 1, 44, SIL_KIT_LOFI, 44, 46, 28,
     {{16,5,1,1,82,0}, {16,3,0,0,88,0}, {16,2,4,0,84,0}, {16,6,2,0,60,0}, {12,3,1,1,54,0}}},
    {80, 5, 2, 2, 2, 48, 64, SIL_V_LOFI, 48, 66, 56, 1, 42, SIL_KIT_JAZZ, 46, 48, 26,
     {{16,6,0,1,82,0}, {16,3,0,0,84,0}, {16,2,4,0,80,0}, {16,6,1,0,62,0}, {16,3,2,1,50,0}}},
    {72, 1, 4, 4, 3, 40, 62, SIL_V_TAPE_PNO, 40, 78, 72, 0, 40, SIL_KIT_LOFI, 36, 54, 34,
     {{16,4,0,1,78,0}, {16,2,0,0,84,0}, {16,2,4,0,78,0}, {16,5,2,0,54,0}, {12,2,3,1,46,0}}},
    {78, 4, 2, 2, 4, 54, 64, SIL_V_ORGAN, 50, 70, 58, 0, 46, SIL_KIT_JAZZ, 48, 52, 24,
     {{12,5,0,1,84,0}, {12,3,0,0,88,0}, {12,2,3,0,84,0}, {12,6,1,0,66,0}, {12,3,2,1,54,0}}},
    {88, 4, 1, 2, 0, 65, 62, SIL_V_ANALOG3, 54, 62, 38, 0, 52, SIL_KIT_808, 56, 68, 20,
     {{16,5,0,0,88,0}, {16,3,0,0,94,0}, {16,2,4,0,88,0}, {16,7,0,0,72,0}, {16,3,2,0,56,0}}},

    /* === 8..15: CINEMA (Zimmer / Vangelis / Richter / Morricone) === */
    {68, 2, 1, 4, 5, 48, 62, SIL_V_BOWED, 56, 82, 82, 1, 42, SIL_KIT_CINE, 38, 70, 55,
     {{12,5,0,3,85,0}, {16,2,0,1,88,0}, {16,1,8,1,72,0}, {16,4,2,0,46,0}, {11,3,1,1,60,0}}},
    {74, 5, 3, 2, 2, 42, 64, SIL_V_TAPE_PNO, 58, 78, 78, 1, 34, SIL_KIT_JAZZ, 50, 60, 42,
     {{12,6,0,1,86,0}, {12,2,0,1,72,0}, {12,2,4,1,65,0}, {12,4,2,1,52,0}, {12,3,1,1,54,0}}},
    {58, 6, 5, 4, 3, 38, 58, SIL_V_GLASS, 44, 90, 90, 0, 44, SIL_KIT_CINE, 32, 82, 74,
     {{13,3,0,3,68,0}, {16,2,0,3,82,0}, {16,1,9,1,55,0}, {15,4,3,1,42,0}, {11,3,2,1,64,0}}},
    {74, 7, 5, 4, 4, 46, 60, SIL_V_BOWED, 46, 72, 74, 0, 42, SIL_KIT_JAZZ, 44, 58, 48,
     {{16,5,1,1,80,0}, {16,3,0,0,82,0}, {16,3,4,0,76,0}, {16,6,2,0,60,0}, {12,2,3,1,50,0}}},
    /* Cine SciFi: Blade Runner / Vangelis atmospheric analog brass + deep cinematic pulse */
    {72, 1, 4, 4, 1, 52, 62, SIL_V_ANALOG3, 52, 76, 80, 0, 38, SIL_KIT_CINE, 38, 64, 60,
     {{16,6,0,1,82,0}, {16,2,0,1,84,0}, {16,1,8,1,72,0}, {16,4,2,1,44,0}, {13,3,2,1,54,0}}},
    {126, 0, 6, 2, 0, 80, 64, SIL_V_ANALOG3, 66, 46, 48, 0, 50, SIL_KIT_CINE, 58, 62, 38,
     {{16,9,0,0,92,0}, {16,5,0,0,95,0}, {16,4,2,0,90,0}, {16,8,0,0,72,0}, {16,4,1,0,68,0}}},
    {92, 7, 5, 2, 5, 60, 64, SIL_V_HARP, 62, 64, 68, 1, 46, SIL_KIT_OST, 54, 52, 46,
     {{12,5,0,1,86,0}, {12,4,0,0,90,0}, {12,2,3,0,84,0}, {12,6,1,0,66,0}, {12,4,2,0,70,0}}},
    {100, 0, 6, 4, 5, 76, 64, SIL_V_BOWED, 64, 76, 72, 1, 48, SIL_KIT_CINE, 54, 74, 52,
     {{16,6,0,1,90,0}, {16,4,0,0,94,0}, {16,3,4,0,86,0}, {16,7,0,0,66,0}, {12,4,2,1,70,0}}},

    /* === 16..23: GAMES (Zelda / Celeste / Chrono Trigger / Cyberpunk / Hisaishi) === */
    {112, 0, 6, 2, 1, 72, 62, SIL_V_CHIP, 64, 48, 45, 1, 46, SIL_KIT_CHIP, 56, 50, 32,
     {{16,7,0,0,88,0}, {16,4,0,0,92,0}, {16,2,4,0,85,0}, {16,7,0,0,70,0}, {12,4,1,0,68,0}}},
    {138, 7, 5, 1, 1, 88, 62, SIL_V_ANALOG3, 74, 40, 36, 0, 50, SIL_KIT_CHIP, 66, 46, 24,
     {{16,11,0,0,95,0}, {16,6,0,0,96,0}, {16,4,4,0,92,0}, {16,10,0,0,78,0}, {14,5,1,0,74,0}}},
    {96, 2, 3, 2, 2, 52, 62, SIL_V_MBOX, 64, 68, 64, 2, 38, SIL_KIT_JAZZ, 54, 50, 34,
     {{16,7,0,1,88,0}, {16,3,0,0,80,0}, {16,2,4,0,76,0}, {16,6,1,0,60,0}, {12,4,2,1,62,0}}},
    {68, 0, 5, 4, 3, 36, 60, SIL_V_BELL, 50, 86, 88, 1, 40, SIL_KIT_CINE, 36, 78, 72,
     {{15,4,0,1,74,0}, {16,2,0,1,78,0}, {16,1,7,1,58,0}, {16,3,2,1,44,0}, {13,3,1,1,62,0}}},
    {118, 1, 1, 2, 0, 76, 64, SIL_V_ANALOG3, 68, 50, 52, 0, 48, SIL_KIT_808, 62, 48, 34,
     {{16,9,0,0,92,0}, {16,4,0,0,96,0}, {16,2,4,0,92,0}, {16,9,1,0,74,0}, {16,4,3,0,62,0}}},
    {76, 2, 3, 2, 2, 46, 64, SIL_V_MBOX, 62, 76, 76, 2, 36, SIL_KIT_JAZZ, 52, 58, 38,
     {{12,6,0,1,86,0}, {12,2,0,1,76,0}, {12,2,3,1,70,0}, {12,5,1,1,58,0}, {12,3,2,1,54,0}}},
    {126, 5, 3, 2, 1, 74, 62, SIL_V_CHIP, 70, 42, 34, 1, 46, SIL_KIT_CHIP, 62, 44, 22,
     {{16,9,0,0,92,0}, {16,4,0,0,94,0}, {16,2,4,0,90,0}, {16,8,0,0,74,0}, {16,5,2,0,70,0}}},
    {96, 0, 5, 4, 0, 52, 60, SIL_V_SUBBASS, 46, 56, 54, -1, 44, SIL_KIT_MICRO, 52, 40, 42,
     {{16,6,0,0,84,0}, {16,3,0,0,86,0}, {16,2,6,0,74,0}, {16,8,1,0,62,0}, {13,3,2,0,58,0}}},

    /* === 24..31: AMBIENT (Eno / Stars of the Lid / Dub / Afrobeat / Aphex) === */
    {60, 3, 4, 4, 3, 26, 58, SIL_V_GLASS, 52, 88, 88, 1, 28, SIL_KIT_MICRO, 52, 40, 68,
     {{13,4,0,3,72,0}, {16,1,0,3,60,1}, {16,2,5,1,42,0}, {15,4,3,1,42,0}, {16,3,2,1,54,0}}},
    {54, 2, 0, 8, 5, 22, 60, SIL_V_GLASS, 46, 94, 94, 1, 28, SIL_KIT_CINE, 34, 80, 85,
     {{16,3,0,4,70,0}, {16,1,0,4,50,1}, {16,1,8,4,40,1}, {16,2,3,3,42,0}, {13,2,1,3,52,0}}},
    {66, 5, 4, 4, 3, 38, 60, SIL_V_HARP, 56, 80, 82, 1, 34, SIL_KIT_OST, 52, 56, 56,
     {{13,5,0,1,78,0}, {16,2,0,1,68,0}, {16,2,5,1,52,0}, {15,5,2,1,50,0}, {11,4,1,1,66,0}}},
    {62, 3, 4, 4, 5, 36, 62, SIL_V_HARP, 58, 84, 84, 1, 36, SIL_KIT_OST, 48, 64, 54,
     {{13,5,0,1,80,0}, {16,2,0,1,76,0}, {16,2,5,1,55,0}, {15,4,2,1,48,0}, {11,3,1,1,64,0}}},
    {72, 0, 5, 4, 4, 56, 60, SIL_V_LOFI, 44, 58, 78, 0, 48, SIL_KIT_DUB, 50, 52, 58,
     {{16,4,2,1,78,0}, {16,3,0,0,92,0}, {16,2,6,0,80,0}, {16,6,1,0,62,0}, {16,3,3,1,58,0}}},
    {56, 1, 4, 8, 2, 24, 60, SIL_V_BOWED, 44, 92, 90, 0, 28, SIL_KIT_JAZZ, 42, 74, 78,
     {{16,4,0,3,72,0}, {16,1,0,4,55,1}, {16,2,6,3,48,0}, {12,3,1,3,44,0}, {14,3,2,3,54,0}}},
    {114, 1, 0, 4, 0, 74, 60, SIL_V_PLUCK, 62, 50, 44, 1, 48, SIL_KIT_OST, 58, 52, 30,
     {{16,7,0,0,88,0}, {16,5,0,0,92,0}, {16,3,2,0,84,0}, {16,9,1,0,72,0}, {16,5,3,0,78,0}}},
    {128, 0, 1, 2, 3, 72, 58, SIL_V_BELL, 68, 46, 56, 1, 46, SIL_KIT_MICRO, 64, 36, 44,
     {{11,5,0,0,84,0}, {13,4,0,0,88,0}, {15,4,3,0,80,0}, {11,6,1,0,68,0}, {13,5,2,0,66,0}}},

    /* === 32..39: ELECTRO (Kavinsky / Tangerine Dream / Massive Attack / Bonobo / Neu! / 303) === */
    {106, 0, 1, 2, 0, 74, 64, SIL_V_ANALOG3, 66, 54, 54, 0, 48, SIL_KIT_808, 60, 56, 36,
     {{16,8,0,0,92,0}, {16,4,0,0,96,0}, {16,2,4,0,92,0}, {16,8,1,0,72,0}, {16,3,2,1,58,0}}},
    {110, 1, 0, 4, 1, 64, 64, SIL_V_ANALOG3, 58, 58, 72, 0, 36, SIL_KIT_808, 48, 52, 54,
     {{16,11,0,0,90,0}, {16,2,0,1,80,0}, {16,2,4,1,66,0}, {16,6,0,0,58,0}, {12,3,1,1,52,0}}},
    {78, 0, 5, 4, 4, 56, 60, SIL_V_LOFI, 42, 66, 72, 0, 48, SIL_KIT_LOFI, 40, 56, 46,
     {{16,4,1,1,80,0}, {16,3,0,0,92,0}, {16,2,4,0,88,0}, {16,6,1,0,60,0}, {16,3,3,1,54,0}}},
    {92, 1, 4, 4, 2, 58, 62, SIL_V_ORGAN, 50, 72, 68, 0, 44, SIL_KIT_DUB, 48, 52, 44,
     {{16,6,0,1,84,0}, {16,3,0,0,90,0}, {16,2,4,0,84,0}, {16,7,1,0,64,0}, {12,4,2,1,60,0}}},
    {98, 2, 3, 4, 5, 52, 64, SIL_V_BOWED, 60, 82, 82, 1, 40, SIL_KIT_JAZZ, 54, 62, 54,
     {{16,6,0,1,86,0}, {16,3,0,0,82,0}, {16,2,4,0,76,0}, {16,7,0,0,60,0}, {12,3,1,1,54,0}}},
    {74, 5, 2, 4, 3, 42, 62, SIL_V_LOFI, 42, 80, 82, 0, 40, SIL_KIT_JAZZ, 38, 60, 52,
     {{16,5,0,1,80,0}, {16,2,0,0,84,0}, {16,2,4,0,78,0}, {16,5,2,0,56,0}, {12,3,1,1,52,0}}},
    {122, 1, 0, 4, 0, 72, 64, SIL_V_ANALOG3, 62, 48, 52, 0, 48, SIL_KIT_LOFI, 58, 44, 32,
     {{16,8,0,0,90,0}, {16,4,0,0,96,0}, {16,4,2,0,90,0}, {16,8,0,0,76,0}, {16,4,1,0,58,0}}},
    {124, 0, 1, 2, 1, 78, 64, SIL_V_ANALOG3, 72, 44, 48, -1, 48, SIL_KIT_808, 62, 62, 28,
     {{16,11,0,0,92,0}, {16,4,0,0,96,0}, {16,2,4,0,90,0}, {16,9,1,0,74,0}, {16,4,2,0,62,0}}},

    /* === 40..47: WORLD (Wardruna / Celtic / Desert / Gamelan / Jobim Bossa / Balkan / Tibetan) === */
    {64, 0, 4, 4, 5, 44, 62, SIL_V_BOWED, 48, 86, 84, 0, 44, SIL_KIT_CINE, 36, 78, 62,
     {{12,4,0,3,80,0}, {16,2,0,1,88,0}, {16,1,8,1,68,0}, {16,3,2,1,44,0}, {12,3,1,1,62,0}}},
    {92, 1, 1, 2, 2, 58, 64, SIL_V_HARP, 62, 68, 62, 1, 44, SIL_KIT_OST, 54, 54, 42,
     {{12,7,0,1,88,0}, {12,3,0,0,88,0}, {12,2,3,0,80,0}, {12,6,1,0,64,0}, {12,4,2,1,66,0}}},
    {96, 7, 5, 4, 3, 62, 62, SIL_V_HARP, 60, 62, 64, 1, 46, SIL_KIT_OST, 56, 52, 46,
     {{16,6,0,1,86,0}, {16,4,0,0,90,0}, {16,3,3,0,82,0}, {16,7,1,0,66,0}, {12,5,2,0,70,0}}},
    {102, 3, 0, 4, 1, 64, 62, SIL_V_BELL, 66, 68, 66, 1, 44, SIL_KIT_OST, 60, 62, 48,
     {{16,7,0,0,88,0}, {16,3,0,1,82,0}, {12,4,1,0,76,0}, {16,7,2,0,64,0}, {12,7,0,0,80,0}}},
    {116, 5, 2, 2, 4, 56, 62, SIL_V_TAPE_PNO, 56, 64, 54, 1, 42, SIL_KIT_JAZZ, 54, 48, 30,
     {{16,5,0,1,86,0}, {16,4,0,0,90,0}, {16,5,2,0,84,0}, {16,8,0,0,70,0}, {16,3,3,1,56,0}}},
    {122, 7, 5, 2, 0, 74, 62, SIL_V_PLUCK, 64, 50, 48, 1, 48, SIL_KIT_OST, 60, 50, 34,
     {{14,7,0,0,90,0}, {14,4,0,0,94,0}, {14,3,3,0,86,0}, {14,7,1,0,72,0}, {14,5,2,0,74,0}}},
    {104, 1, 4, 2, 2, 56, 64, SIL_V_HARP, 58, 70, 64, 1, 44, SIL_KIT_OST, 50, 58, 44,
     {{12,6,0,1,86,0}, {12,3,0,0,86,0}, {12,2,4,0,78,0}, {12,5,1,0,58,0}, {12,4,2,1,64,0}}},
    {52, 3, 0, 8, 5, 24, 60, SIL_V_GLASS, 44, 94, 92, 0, 34, SIL_KIT_CINE, 34, 88, 82,
     {{16,3,0,4,70,0}, {16,1,0,4,65,0}, {16,1,8,4,40,1}, {16,2,3,3,40,0}, {13,2,1,3,68,0}}},

    /* === 48..55: FOCUS (Max Richter Sleep / Nils Frahm / Deep Work) === */
    {50, 5, 0, 8, 3, 18, 56, SIL_V_GLASS, 38, 95, 92, 0, 22, SIL_KIT_MICRO, 34, 60, 82,
     {{16,3,0,4,68,0}, {16,1,0,4,40,1}, {16,1,8,4,35,1}, {16,2,3,4,38,1}, {13,2,1,4,48,0}}},
    {62, 1, 4, 4, 3, 28, 58, SIL_V_TAPE_PNO, 46, 82, 82, 1, 28, SIL_KIT_MICRO, 48, 38, 72,
     {{13,4,0,3,74,0}, {16,1,0,3,50,1}, {16,2,5,1,40,0}, {15,5,2,1,44,0}, {13,4,1,1,54,0}}},
    {84, 1, 2, 4, 0, 46, 60, SIL_V_ORGAN, 46, 72, 68, 0, 38, SIL_KIT_JAZZ, 44, 46, 40,
     {{16,5,0,1,82,0}, {16,2,0,0,82,0}, {16,2,4,0,74,0}, {16,8,0,0,64,0}, {16,3,2,1,48,0}}},
    {66, 2, 3, 4, 2, 34, 60, SIL_V_MBOX, 56, 82, 80, 2, 28, SIL_KIT_JAZZ, 48, 58, 52,
     {{12,5,0,3,80,0}, {12,1,0,3,55,1}, {12,2,4,3,50,0}, {12,4,1,1,46,0}, {12,3,2,1,52,0}}},
    {54, 0, 4, 8, 3, 22, 58, SIL_V_SUBBASS, 32, 88, 86, -1, 28, SIL_KIT_CINE, 26, 74, 78,
     {{16,3,0,3,72,0}, {16,1,0,3,62,0}, {16,1,8,3,38,1}, {16,2,3,3,38,0}, {13,2,1,3,50,0}}},
    {70, 5, 3, 4, 1, 38, 60, SIL_V_PLUCK, 50, 74, 72, 1, 34, SIL_KIT_LOFI, 44, 48, 44,
     {{16,5,0,1,82,0}, {16,2,0,0,76,0}, {16,2,4,0,68,0}, {16,5,1,0,52,0}, {12,3,2,1,52,0}}},
    {58, 5, 3, 4, 5, 30, 60, SIL_V_HARP, 54, 86, 86, 1, 28, SIL_KIT_JAZZ, 46, 62, 62,
     {{12,4,0,3,78,0}, {12,1,0,3,50,1}, {12,2,4,3,48,0}, {12,4,2,1,44,0}, {12,3,1,3,52,0}}},
    {48, 2, 0, 8, 5, 16, 58, SIL_V_GLASS, 42, 96, 94, 1, 22, SIL_KIT_CINE, 32, 84, 86,
     {{16,2,0,5,66,0}, {16,1,0,5,40,1}, {16,1,8,5,35,1}, {16,2,3,4,38,0}, {13,2,1,4,48,0}}}
};
const char *const SIL_ARP_NAME[SIL_NARPMODES] = {"Off", "Arp Up", "Arp Dn", "Pendul", "Chord", "Random"};
const char *const SIL_VOICING_NAME[SIL_NVOICINGS] = {"Open", "Triad", "7th", "Sus2", "Octaves"};
const char *const SIL_EVO_NAME[SIL_NEVOTIMERS] = {"Off", "10s", "30s", "1 min", "2 min", "5 min", "10 min"};
const char *const SIL_EVO_MODE_NAME[3] = {"Mutate", "Reseed", "Drift"};
const char *const SIL_JRNY_NAME[3] = {"Off", "Cat", "All"};
const char *const SIL_A3W_NAME[5] = {"Saw", "Tri", "Square", "Pulse", "Sine"};
const char *const SIL_LAY_NAME[SIL_NLAYERS] = {"DRONES", "SYNTH", "DRUMS", "FX"};
volatile uint8_t sil_journey_req = 0;
static const uint16_t SIL_EVO_SEC[SIL_NEVOTIMERS] = {0, 10, 30, 60, 120, 300, 600};

/* Scale tables in Flash (intervals in semitones, count per scale) */
static const uint8_t SIL_SC_N[SIL_NSCALES] = {7, 7, 7, 5, 5, 5, 6, 7};
static const uint8_t SIL_SC_INT[SIL_NSCALES][7] = {
    {0, 2, 3, 5, 7, 8, 10}, /* Minor (Aeolian) */
    {0, 2, 3, 5, 7, 9, 10}, /* Dorian */
    {0, 2, 4, 6, 7, 9, 11}, /* Lydian */
    {0, 2, 3, 7, 8, 0,  0}, /* Hirajoshi (Japanese) */
    {0, 3, 5, 7, 10, 0, 0}, /* Minor Pentatonic */
    {0, 2, 4, 7, 9, 0,  0}, /* Major Pentatonic */
    {0, 2, 4, 6, 8, 10, 0}, /* Whole Tone */
    {0, 2, 3, 5, 7, 8, 11}  /* Harmonic Minor */
};

/* 7 Musical 4-Chord Progressions (scale degrees 0..6 = I..VII) in Flash */
static const uint8_t SIL_PROGS[SIL_NPROGS][4] = {
    {0, 0, 0, 0}, /* Hold: I - I - I - I */
    {0, 5, 2, 6}, /* Cinema: i - VI - III - VII */
    {1, 4, 0, 5}, /* LoFi Jazz: ii - V - I - vi */
    {0, 1, 3, 0}, /* Ghibli: I - II - IV - I */
    {0, 3, 5, 4}, /* Ambient: i - iv - VI - v */
    {0, 5, 3, 4}, /* Dark OST: i - VI - iv - V */
    {5, 6, 0, 0}  /* Epic: VI - VII - i - i */
};

/* Division multipliers relative to a quarter note */
static const float SIL_DIV_BEATS[SIL_NDIVS] = {
    0.25f, 0.5f, 0.3333333f, 1.0f, 2.0f, 4.0f, 0.1666667f
};
static const uint8_t SIL_EVERY_BARS[SIL_NEVERY] = {0, 1, 2, 4, 8};

/* Fast xorshift32 PRNG */
static uint32_t sil_rng_s = 0x51A9E001u;
static inline uint32_t sil_rand(uint32_t *st)
{
    uint32_t x = *st ? *st : 0xA511E9B3u;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *st = x;
    return x;
}
static inline float sil_randf(uint32_t *st)
{
    return (float)(sil_rand(st) & 0xFFFFu) * (1.0f / 65536.0f);
}
static inline float sil_noisef(uint32_t *st)
{
    return (float)((int32_t)(sil_rand(st) & 0xFFFFu) - 32768) * (1.0f / 32768.0f);
}

static inline float sil_tanh_fast(float x)
{
    float x2 = x * x;
    return x * (27.0f + x2) / (27.0f + 9.0f * x2);
}

/* Ultra-fast inline sine on phase [0..1] (<0.001 error, zero function calls: safe in DR_RAM_CODE!) */
static inline float sil_sin1(float ph)
{
    ph -= (float)(int)ph;
    if (ph < 0.0f) ph += 1.0f;
    float x = ph < 0.5f ? (ph * 2.0f) : ((ph - 0.5f) * 2.0f);
    float y = 4.0f * x * (1.0f - x);
    y = 0.225f * (y * y - y) + y;
    return ph < 0.5f ? y : -y;
}

static inline float sil_midi_hz(float note)
{
    return 440.0f * fm_exp2f((note - 69.0f) * (1.0f / 12.0f));
}

int sil_euclid_hit(int step, int len, int hits, int rot)
{
    if (len < 1) len = 1;
    if (hits <= 0) return 0;
    if (hits >= len) return 1;
    int s = (step - rot) % len;
    if (s < 0) s += len;
    return ((s * hits) % len) < hits;
}

int sil_scale_note(int root_midi, int scale, int degree)
{
    if (scale < 0 || scale >= SIL_NSCALES) scale = 0;
    int n = SIL_SC_N[scale];
    int oct = 0;
    while (degree < 0) { degree += n; oct--; }
    while (degree >= n) { degree -= n; oct++; }
    return root_midi + oct * 12 + SIL_SC_INT[scale][degree];
}

/* Smooth harmonic transposition for Drone Harmonic Lock (CPU1 writes sil_harm_next; CPU0 latches harm_semi_cur) */
static float harm_semi_cur = 0.0f;
static float sil_harm_next = 0.0f;
float sil_drone_harm_semi(void)
{
    return harm_semi_cur;
}

void sil_chord_set(int deg)
{
    if (deg < 0) {
        sil.chord_ovr = -1;
    } else {
        sil.chord_ovr = (int8_t)(deg % 7);
        sil.chord_deg = (uint8_t)sil.chord_ovr;
    }
}

/* -------------------------------------------------------------------------
 * DSP Voice States (~520 bytes static RAM)
 * ------------------------------------------------------------------------- */
#define SIL_MV 2
typedef struct {
    float ph1, ph2, ph3;
    float freq, cur_freq;
    float env;
    float fenv;
    float atk;
    float vel;
    float dec_mul;    /* the Arp's gate: >1 a longer note, <1 a shorter one (1 for the sequencer/live keys) */
    float lp, bp;
    float l1, l2, l3, l4; /* 24dB 4-pole Ladder filter state for Analog 3 */
    uint8_t active;
    uint8_t voice;
} sil_mvoice_t;

typedef struct {
    float ph, ph2;
    float freq, freq_end;
    float env, penv, atk;
    float vel;
    float lp, bp, hp;
    uint8_t active;
    uint8_t kit;
} sil_pvoice_t;

static sil_mvoice_t mvoice[SIL_MV];
static uint8_t mvoice_rr = 0;
static sil_pvoice_t pvoice[4];
static float sil_wobble_ph = 0.0f;
static float sil_mlvl_s = 0.0f, sil_plvl_s = 0.0f; /* smoothed levels to avoid zipper/click */

/* Sequencer timing state */
static float tr_phase[SIL_NTRACKS];
static uint8_t ratch_rem[SIL_NTRACKS];
static float ratch_ph[SIL_NTRACKS];
static int8_t ratch_deg[SIL_NTRACKS];
static float arp_phase = 0.0f;
static uint8_t arp_step = 0;
static uint8_t arp_rep = 0;            /* arp ratchet repeats left in this step */
static float arp_rep_ph = 0.0f;
static int16_t arp_idx_lock = 0;       /* the index a ratchet repeats */
static int16_t arp_base_lock = 0;
static int16_t arp_root_lock = 48;
static uint8_t arp_sc_lock = 7;
static uint8_t arp_span_lock = 2;
static float bar_phase = 0.0f;
static float evo_acc_s = 0.0f;
static float evo_drift_ph = 0.0f;
static uint32_t bar_count = 0;
static int8_t motif_walk_deg = 0;
static uint8_t motif_arp_idx = 0;
static float last_root_midi = 48.0f;

/* Lock-free live trigger ring buffer (UI -> Audio) */
#define SIL_Q_N 16u
typedef struct {
    uint8_t type;   /* 0=motif, 1..4=perc track */
    int8_t  deg;
    uint8_t vel;
} sil_ev_t;
static volatile uint8_t sil_qw = 0, sil_qr = 0;
static volatile uint8_t sil_busy = 0; /* ISR race-free guard during main-loop preset/dice/mutate/load */
static float live_motif_s = 0.0f;     /* live keyboard / Arp takeover timer: auto-Motif yields to player */
static float next_dec_mul = 1.0f;     /* the next start_motif_note's gate (the Arp sets it) */
static sil_ev_t sil_q[SIL_Q_N];

void sil_trig_motif(int degree, float vel)
{
    uint8_t w = sil_qw, nw = (uint8_t)((w + 1u) & (SIL_Q_N - 1u));
    if (nw == sil_qr) return;
    sil_q[w].type = 0;
    sil_q[w].deg = (int8_t)degree;
    sil_q[w].vel = (uint8_t)(fm_clampf(vel, 0.05f, 1.0f) * 127.0f);
    sil_qw = nw;
    live_motif_s = 4.0f;
    ratch_rem[SIL_TR_MOTIF] = 0;
}

void sil_trig_perc(int tr_idx, int degree, float vel)
{
    if (tr_idx < SIL_TR_KICK || tr_idx > SIL_TR_PERC) return;
    uint8_t w = sil_qw, nw = (uint8_t)((w + 1u) & (SIL_Q_N - 1u));
    if (nw == sil_qr) return;
    sil_q[w].type = (uint8_t)tr_idx;
    sil_q[w].deg = (int8_t)degree;
    sil_q[w].vel = (uint8_t)(fm_clampf(vel, 0.05f, 1.0f) * 127.0f);
    sil_qw = nw;
}

static void start_motif_note(int midi_note, float vel)
{
    /* Analog 3 uses mono voice 0 for true Minimoog-style legato glide; others round-robin 2 voices */
    int slot = (sil.m_voice == SIL_V_ANALOG3) ? 0 : (int)mvoice_rr;
    if (sil.m_voice != SIL_V_ANALOG3)
        mvoice_rr = (uint8_t)((mvoice_rr + 1u) % SIL_MV);
    sil_mvoice_t *v = &mvoice[slot];
    if (midi_note < 24) midi_note = 24;
    if (midi_note > 108) midi_note = 108;
    float new_f = sil_midi_hz((float)midi_note);
    if (!v->active || v->cur_freq < 20.0f || sil.m_voice != SIL_V_ANALOG3 || sil.a3_glide == 0) {
        v->cur_freq = new_f;
    }
    v->freq = new_f;
    if (!v->active) {
        v->ph1 = 0.0f;
        v->ph2 = 0.0f;
        v->ph3 = 0.0f;
        v->lp = v->bp = 0.0f;
        v->l1 = v->l2 = v->l3 = v->l4 = 0.0f;
        v->atk = 0.0f;
    } else if (sil.m_voice != SIL_V_ANALOG3) {
        /* Keep filter state continuous on retrigger and ramp softly from 0.15 -> 1 (zero click!) */
        v->atk = 0.15f;
    }
    v->env = 1.0f;
    v->fenv = 1.0f;
    v->vel = vel;
    v->dec_mul = next_dec_mul;
    next_dec_mul = 1.0f;
    v->voice = sil.m_voice;
    v->active = 1;
    sil.last_note = (uint8_t)midi_note;
    sil.trig_flash[SIL_TR_MOTIF] = 255;
}

static void start_perc_hit(int tr_idx, int degree, float vel)
{
    int idx = tr_idx - 1;
    if (idx < 0 || idx > 3) return;
    sil_pvoice_t *p = &pvoice[idx];
    uint8_t kit = sil.p_kit;
    p->kit = kit;
    p->vel = vel;
    p->env = 1.0f;
    p->penv = 1.0f;
    p->atk = 0.0f; /* 2.5 ms micro-attack eliminates retrigger clicks */
    if (!p->active) {
        p->ph = 0.0f;
        p->ph2 = 0.0f;
        p->lp = 0.0f;
    }
    p->active = 1;

    if (idx == 0) {
        /* KICK: kit-specific pitch sweep & weight */
        static const float KF0[SIL_NKITS] = {125.0f,  92.0f, 195.0f, 138.0f, 155.0f, 108.0f, 130.0f, 165.0f};
        static const float KF1[SIL_NKITS] = { 44.0f,  34.0f,  60.0f,  52.0f,  38.0f,  48.0f,  40.0f,  46.0f};
        p->freq = KF0[kit];
        p->freq_end = KF1[kit];
    } else if (idx == 1) {
        /* SNARE / RIM / BRUSH / CLAP */
        static const float SF0[SIL_NKITS] = {195.0f, 135.0f, 340.0f, 260.0f, 185.0f, 220.0f, 410.0f, 240.0f};
        p->freq = SF0[kit];
        p->freq_end = p->freq * 0.62f;
    } else if (idx == 2) {
        /* HAT / SHAKER / RIDE / CLICK (high silky air frequencies, no harsh 2kHz video-game rings) */
        static const float HF0[SIL_NKITS] = {5400.0f, 6200.0f, 7100.0f, 5800.0f, 6400.0f, 6800.0f, 3600.0f, 5600.0f};
        p->freq = HF0[kit];
        p->freq_end = HF0[kit] * 1.37f;
    } else {
        /* PERC VOICE: kit-authentic character (deep Taiko/Tom for Cine/808/Dub, warm wood for LoFi/Jazz,
         * soft tactile click for Micro, woody marimba for OST, retro pulse ONLY for Chip!) */
        static const int8_t CT[4] = {0, 2, 4, 7};
        static const float PRAT[SIL_NKITS] = {1.5f, 1.0f, 1.5f, 1.0f, 2.0f, 2.5f, 2.0f, 1.0f};
        int root;
        if (kit == SIL_KIT_CINE || kit == SIL_KIT_808 || kit == SIL_KIT_DUB) {
            /* Warm low-mid pitched Tom / Cinematic Taiko (not a high piercing bell!) */
            root = (int)(last_root_midi + 0.5f);
            while (root < 36) root += 12;
            while (root > 50) root -= 12;
        } else if (kit == SIL_KIT_LOFI || kit == SIL_KIT_JAZZ) {
            /* Warm wooden rim / muted conga register */
            root = (int)(last_root_midi + 0.5f) + 7;
            while (root < 45) root += 12;
            while (root > 59) root -= 12;
        } else {
            root = (int)(last_root_midi + 0.5f) + 12;
            if (root < 48) root += 12;
            if (root > 68) root -= 12;
        }
        int deg = (int)sil.chord_deg + CT[degree & 3];
        int note = sil_scale_note(root, sil.scale, deg);
        p->freq = sil_midi_hz((float)note);
        p->freq_end = PRAT[kit];
    }
    sil.trig_flash[tr_idx] = 255;
}

/* -------------------------------------------------------------------------
 * Anchor, Mutation, Dice & Presets
 * ------------------------------------------------------------------------- */
void sil_anchor_save(int tr_idx)
{
    int a = (tr_idx < 0) ? 0 : tr_idx;
    int b = (tr_idx < 0) ? SIL_NTRACKS - 1 : tr_idx;
    for (int i = a; i <= b; i++) {
        sil.tr[i].anc_len  = sil.tr[i].len;
        sil.tr[i].anc_hits = sil.tr[i].hits;
        sil.tr[i].anc_rot  = sil.tr[i].rot;
        sil.tr[i].anc_seed = sil.tr[i].seed;
    }
    if (tr_idx < 0) sil.mutated = 0;
}

void sil_sanitize(void)
{
    sil_busy = 1;
    if (sil.bpm < 40) sil.bpm = 40;
    if (sil.bpm > 160) sil.bpm = 160;
    if (sil.scale >= SIL_NSCALES) sil.scale = 0;
    if (sil.prog >= SIL_NPROGS) sil.prog = 0;
    if (sil.chord_bars < 1 || sil.chord_bars > 8) sil.chord_bars = 2;
    sil.harm_lock = sil.harm_lock ? 1 : 0;
    if (sil.contour >= SIL_NCONTOURS) sil.contour = 0;
    if (sil.mood > 100) sil.mood = 50;
    if (sil.sel_tr > SIL_TR_ALL) sil.sel_tr = 0;
    if (sil.preset_id >= SIL_NPRESETS) sil.preset_id = 0;
    if (sil.show_manual > 1) sil.show_manual = 1;
    if (sil.lang > 1) sil.lang = 0;
    if (sil.drone_cnt > 1) sil.drone_cnt = 0;
    if (sil.evo_target > SIL_TR_ALL) sil.evo_target = SIL_TR_ALL;
    if (sil.evo_journey > 2) sil.evo_journey = 0;
    if (sil.m_level > 100) sil.m_level = 58;
    if (sil.m_voice >= SIL_NVOICES) sil.m_voice = 0;
    if (sil.m_tone > 100) sil.m_tone = 50;
    if (sil.m_decay > 100) sil.m_decay = 60;
    if (sil.m_send > 100) sil.m_send = 60;
    if (sil.m_oct < -2) sil.m_oct = -2;
    if (sil.m_oct > 2) sil.m_oct = 2;
    if (sil.a3_detune > 100) sil.a3_detune = 32;
    if (sil.a3_sub > 100) sil.a3_sub = 55;
    if (sil.a3_cut > 100) sil.a3_cut = 62;
    if (sil.a3_reso > 100) sil.a3_reso = 35;
    if (sil.a3_drive > 100) sil.a3_drive = 42;
    if (sil.a3_glide > 100) sil.a3_glide = 24;
    if (sil.arp_mode >= SIL_NARPMODES) sil.arp_mode = 0;
    if (sil.arp_div >= SIL_NDIVS) sil.arp_div = 1;
    if (sil.arp_span < 1 || sil.arp_span > 3) sil.arp_span = 2;
    sil.arp_latch = sil.arp_latch ? 1 : 0;
    if (sil.arp_gate < 5 || sil.arp_gate > 100) sil.arp_gate = 70;
    if (sil.arp_ratchet < 1 || sil.arp_ratchet > 4) sil.arp_ratchet = 1;
    if (sil.arp_accent > 100) sil.arp_accent = 45;
    if (sil.arp_voicing >= SIL_NVOICINGS) sil.arp_voicing = 1;
    sil.lay_mute &= (1u << SIL_NLAYERS) - 1u;
    if (sil.mel_density > 100) sil.mel_density = 45;
    if (sil.drum_density > 100) sil.drum_density = 50;
    if (sil.evo_timer >= SIL_NEVOTIMERS) sil.evo_timer = 0;
    if (sil.evo_mel > 100) sil.evo_mel = 40;
    if (sil.evo_perc > 100) sil.evo_perc = 35;
    if (sil.evo_harm > 100) sil.evo_harm = 25;
    if (sil.evo_sound > 100) sil.evo_sound = 20;
    if (sil.evo_mode > SIL_EVO_DRIFT) sil.evo_mode = SIL_EVO_MUTATE;
    if (sil.evo_drift > 100) sil.evo_drift = 25;
    if (sil.p_level > 100) sil.p_level = 42;
    if (sil.p_kit >= SIL_NKITS) sil.p_kit = 0;
    if (sil.p_tone > 100) sil.p_tone = 45;
    if (sil.p_decay > 100) sil.p_decay = 50;
    if (sil.p_send > 100) sil.p_send = 30;
    for (int i = 0; i < SIL_NTRACKS; i++) {
        if (sil.tr[i].len < 1 || sil.tr[i].len > 32) sil.tr[i].len = 16;
        if (sil.tr[i].hits > sil.tr[i].len) sil.tr[i].hits = sil.tr[i].len;
        if (sil.tr[i].rot >= sil.tr[i].len) sil.tr[i].rot = 0;
        if (sil.tr[i].div >= SIL_NDIVS) sil.tr[i].div = 0;
        if (sil.tr[i].prob > 100) sil.tr[i].prob = 80;
        if (sil.tr[i].every >= SIL_NEVERY) sil.tr[i].every = 0;
        if (sil.tr[i].accent > 100) sil.tr[i].accent = 45;
        if (sil.tr[i].ghost > 100) sil.tr[i].ghost = 20;
        if (sil.tr[i].ratchet > 100) sil.tr[i].ratchet = 10;
        if (sil.tr[i].anc_len < 1 || sil.tr[i].anc_len > 32) sil.tr[i].anc_len = sil.tr[i].len;
        sil.tr[i].step = 0;
    }
    if (sil.swing > 50) sil.swing = 0;
    if (sil.a3_sel > 2) sil.a3_sel = 0;
    for (int o = 0; o < 3; o++) {
        if (sil.a3_wave[o] > 4) sil.a3_wave[o] = 0;
        if (sil.a3_oct[o] < -2 || sil.a3_oct[o] > 2) sil.a3_oct[o] = (o == 2 ? -1 : 0);
        if (sil.a3_det[o] < -50 || sil.a3_det[o] > 50) sil.a3_det[o] = 0;
        if (sil.a3_lvl[o] > 100) sil.a3_lvl[o] = 80;
    }
    sil.run = 0;      /* always boot silent until PLAY */
    sil.arp_held = 0;
    sil.chord_ovr = -1;
    sil.chord_idx = 0;
    sil.chord_deg = SIL_PROGS[sil.prog][0];
    sil_busy = 0;
}

void sil_anchor_restore(int tr_idx)
{
    sil_busy = 1;
    int a = (tr_idx < 0) ? 0 : tr_idx;
    int b = (tr_idx < 0) ? SIL_NTRACKS - 1 : tr_idx;
    for (int i = a; i <= b; i++) {
        sil.tr[i].len  = sil.tr[i].anc_len < 1 ? 16 : sil.tr[i].anc_len;
        sil.tr[i].hits = sil.tr[i].anc_hits > sil.tr[i].len ? sil.tr[i].len : sil.tr[i].anc_hits;
        sil.tr[i].rot  = sil.tr[i].anc_rot >= sil.tr[i].len ? 0 : sil.tr[i].anc_rot;
        sil.tr[i].seed = sil.tr[i].anc_seed;
    }
    sil.mutated = 0;
    sil_busy = 0;
}

void sil_mutate(int tr_idx)
{
    sil_busy = 1;
    int a = (tr_idx < 0) ? 0 : tr_idx;
    int b = (tr_idx < 0) ? SIL_NTRACKS - 1 : tr_idx;
    for (int i = a; i <= b; i++) {
        sil_track_t *t = &sil.tr[i];
        int len = t->len < 1 ? 16 : t->len;
        uint32_t r = sil_rand(&sil_rng_s);
        int dh = (int)(r % 3u) - 1;
        int dr = (int)((r >> 4) % 3u) - 1;
        int nh = (int)t->hits + dh;
        if (nh < 1 && t->anc_hits > 0) nh = 1;
        if (nh > len) nh = len;
        t->hits = (uint8_t)nh;
        int nr = (int)t->rot + dr;
        if (nr < 0) nr += len;
        if (nr >= len) nr %= len;
        t->rot = (uint8_t)nr;
        t->seed ^= (r * 2654435761u);
    }
    sil.mutated = 1;
    sil_busy = 0;
}

static uint8_t evo_turn = 0;
static const uint8_t EVO_ORDER[SIL_NTRACKS] = {
    SIL_TR_HAT, SIL_TR_MOTIF, SIL_TR_PERC, SIL_TR_SNARE, SIL_TR_KICK
};

uint8_t sil_evo_next(void)
{
    return sil.evo_target < SIL_NTRACKS ? sil.evo_target : EVO_ORDER[evo_turn % SIL_NTRACKS];
}

void sil_evolve_now(void)
{
    /* Smooth instrument-by-instrument progressive seed evolution (ALL),
     * or targeted single-track evolution when evo_target is 0..4! */
    uint32_t r = sil_rand(&sil_rng_s);
    int changed = 0;
    int single = (sil.evo_target < SIL_NTRACKS);
    int max_tries = single ? 1 : SIL_NTRACKS;

    for (int tries = 0; tries < max_tries && !changed; tries++) {
        int ti;
        if (single) {
            ti = (int)sil.evo_target;
        } else {
            ti = EVO_ORDER[evo_turn % SIL_NTRACKS];
            evo_turn = (uint8_t)((evo_turn + 1u) % SIL_NTRACKS);
        }

        if (ti == SIL_TR_MOTIF) {
            if (single || (sil.evo_mel > 0 && (int)(r % 100u) < (int)sil.evo_mel)) {
                if (sil.evo_mode == SIL_EVO_RESEED) {
                    int mlen = sil.tr[SIL_TR_MOTIF].len < 1 ? 1 : sil.tr[SIL_TR_MOTIF].len;
                    sil.tr[SIL_TR_MOTIF].seed = sil_rand(&sil_rng_s);
                    sil.tr[SIL_TR_MOTIF].hits = (uint8_t)(1u + sil_rand(&sil_rng_s) % (uint32_t)mlen);
                } else if (sil.evo_mode == SIL_EVO_DRIFT) {
                    sil.tr[SIL_TR_MOTIF].seed ^= sil_rand(&sil_rng_s) & 0x00FFFFFFu;
                } else {
                    sil_mutate(SIL_TR_MOTIF);
                    sil.tr[SIL_TR_MOTIF].seed = sil_rand(&sil_rng_s);
                }
                if (sil.evo_harm > 0 && ((r >> 8) % 100u) < (uint32_t)sil.evo_harm) {
                    sil.contour = (uint8_t)((sil.contour + 1u + ((r >> 12) % 2u)) % SIL_NCONTOURS);
                    if (sil.chord_ovr < 0 && sil.evo_harm >= 45)
                        sil.prog = (uint8_t)(1u + ((sil.prog + ((r >> 20) % 2u)) % (SIL_NPROGS - 1u)));
                }
                changed = 1;
            }
        } else {
            if (single || (sil.evo_perc > 0 && !sil.tr[ti].mute && (int)((r >> 4) % 100u) < (int)sil.evo_perc)) {
                if (sil.evo_mode == SIL_EVO_RESEED) {
                    int dlen = sil.tr[ti].len < 1 ? 1 : sil.tr[ti].len;
                    sil.tr[ti].seed = sil_rand(&sil_rng_s);
                    sil.tr[ti].hits = (uint8_t)(1u + sil_rand(&sil_rng_s) % (uint32_t)dlen);
                    sil.tr[ti].rot = (uint8_t)(sil_rand(&sil_rng_s) % (uint32_t)dlen);
                } else if (sil.evo_mode == SIL_EVO_DRIFT) {
                    int rlen = sil.tr[ti].len < 1 ? 1 : sil.tr[ti].len;
                    sil.tr[ti].seed ^= sil_rand(&sil_rng_s) & 0x00FFFFFFu;
                    sil.tr[ti].rot = (uint8_t)((sil.tr[ti].rot + 1u) % (uint32_t)rlen);
                } else {
                    sil_mutate(ti);
                    sil.tr[ti].seed = sil_rand(&sil_rng_s);
                }
                /* Gentle groove breath on that single instrument */
                int gh = (int)sil.tr[ti].ghost + ((int)((r >> 14) % 9u) - 4);
                sil.tr[ti].ghost = (uint8_t)(gh < 0 ? 0 : gh > 75 ? 75 : gh);
                changed = 1;
            }
        }
        r = sil_rand(&sil_rng_s);
    }

    /* The sound itself can move too: a slow colour drift on the live voices, never a reset. */
    if (sil.evo_sound > 0 && (int)(r % 100u) < (int)sil.evo_sound) {
        int d = (int)((r >> 8) % 9u) - 4;
        int which = (int)((r >> 16) % 4u);
        if (which == 0) {
            int v = (int)sil.m_tone + d;
            sil.m_tone = (uint8_t)(v < 12 ? 12 : v > 96 ? 96 : v);
        } else if (which == 1) {
            int v = (int)sil.p_tone + d;
            sil.p_tone = (uint8_t)(v < 12 ? 12 : v > 96 ? 96 : v);
        } else if (which == 2) {
            int v = (int)sil.a3_cut + d;
            sil.a3_cut = (uint8_t)(v < 12 ? 12 : v > 96 ? 96 : v);
        } else {
            int v = (int)sil.m_decay + d;
            sil.m_decay = (uint8_t)(v < 12 ? 12 : v > 96 ? 96 : v);
        }
        changed = 1;
    }

    if (changed) {
        sil.evo_cnt++;
        if (sil.evo_journey > 0 && (sil.evo_cnt % 3u) == 0u)
            sil_journey_req = 1;
    }
    evo_acc_s = 0.0f;
}

void sil_dice(void)
{
    sil_busy = 1;
    uint32_t r = sil_rand(&sil_rng_s);
    int m = sil.mood;
    static const uint8_t LENS[6] = {8, 12, 16, 16, 11, 13};

    sil.tr[0].len  = LENS[r % 6u];
    sil.tr[0].hits = (uint8_t)(2 + ((m * (sil.tr[0].len - 3)) / 140) + ((r >> 3) % 3u));
    if (sil.tr[0].hits > sil.tr[0].len) sil.tr[0].hits = sil.tr[0].len;
    sil.tr[0].rot  = (uint8_t)((r >> 6) % sil.tr[0].len);
    sil.tr[0].prob = (uint8_t)(65 + (m / 4));
    sil.tr[0].seed = sil_rand(&sil_rng_s);

    sil.tr[1].len  = (m < 35) ? 16 : 8;
    sil.tr[1].hits = (uint8_t)(m < 25 ? 2 : (2 + (m / 35)));
    sil.tr[1].rot  = 0;
    sil.tr[1].prob = (uint8_t)(75 + (m / 5));

    sil.tr[2].len  = 16;
    sil.tr[2].hits = (uint8_t)(m < 30 ? 1 : (2 + ((r >> 9) % 2u)));
    sil.tr[2].rot  = (uint8_t)(m < 30 ? 4 : 4 + ((r >> 11) % 3u));
    sil.tr[2].prob = (uint8_t)(65 + (m / 4));

    sil.tr[3].len  = (r & 1u) ? 16 : 12;
    sil.tr[3].hits = (uint8_t)(3 + (m / 12));
    if (sil.tr[3].hits > sil.tr[3].len) sil.tr[3].hits = sil.tr[3].len;
    sil.tr[3].rot  = (uint8_t)((r >> 13) % sil.tr[3].len);
    sil.tr[3].prob = (uint8_t)(50 + (m / 3));

    sil.tr[4].len  = LENS[(r >> 15) % 6u];
    sil.tr[4].hits = (uint8_t)(2 + (m / 25));
    if (sil.tr[4].hits > sil.tr[4].len) sil.tr[4].hits = sil.tr[4].len;
    sil.tr[4].rot  = (uint8_t)((r >> 18) % sil.tr[4].len);
    sil.tr[4].prob = (uint8_t)(55 + (m / 3));
    sil.tr[4].seed = sil_rand(&sil_rng_s);

    sil.contour = (uint8_t)((r >> 21) % SIL_NCONTOURS);
    sil_anchor_save(-1);
    sil_busy = 0;
}

void sil_reseed(uint32_t entropy)
{
    sil_rng_s ^= entropy * 0x9E3779B9u + 0x517CC1B7u;
    (void)sil_rand(&sil_rng_s);
}

void sil_preset(int idx)
{
    sil_busy = 1;
    if (idx < 0 || idx >= SIL_NPRESETS) idx = 0;
    const sil_preset_def_t *p = &SIL_PRESETS[idx];
    /* Advance RNG so every selection of a World generates a unique musical take within its DNA! */
    (void)sil_rand(&sil_rng_s);
    sil.preset_id = (uint8_t)idx;
    sil.chord_ovr = -1;
    sil.chord_idx = (uint8_t)(sil_rand(&sil_rng_s) & 3u);
    sil.bpm = p->bpm; /* stay faithful to each genre's canonical tempo pocket */
    sil.scale = p->scale;
    sil.prog = p->prog;
    sil.chord_bars = p->cbars;
    sil.harm_lock = 1;
    sil.lay_mute = 0;
    sil.mel_density = 50;
    sil.drum_density = 50;
    sil.contour = ((sil_rand(&sil_rng_s) % 100u) < 65u) ? p->contour : (uint8_t)(sil_rand(&sil_rng_s) % SIL_NCONTOURS);
    {
        int md = (int)p->mood + ((int)(sil_rand(&sil_rng_s) % 13u) - 6);
        sil.mood = (uint8_t)(md < 15 ? 15 : md > 95 ? 95 : md);
    }
    sil.m_level = p->m_lvl;
    sil.m_voice = p->m_voice;
    {
        int mt = (int)p->m_tone + ((int)(sil_rand(&sil_rng_s) % 17u) - 8);
        sil.m_tone = (uint8_t)(mt < 20 ? 20 : mt > 92 ? 92 : mt);
    }
    sil.m_decay = p->m_dec;
    sil.m_send = p->m_send;
    sil.m_oct = p->m_oct;
    sil.p_level = p->p_lvl;
    sil.p_kit = p->p_kit;
    sil.p_tone = p->p_tone;
    sil.p_decay = p->p_dec;
    sil.p_send = p->p_send;
    int cat = idx >> 3; /* 0:LoFi, 1:Cinema, 2:Games, 3:Ambient, 4:Electro, 5:World, 6:Focus */
    sil.swing = (cat == 0) ? 18 : (cat == 4 ? 12 : (cat == 5 ? 10 : 0));
    for (int i = 0; i < SIL_NTRACKS; i++) {
        tr_phase[i] = 0.0f;
        ratch_rem[i] = 0;
        int len = (int)p->tr[i][0];
        int hits = (int)p->tr[i][1];
        int rot = (int)p->tr[i][2];
        /* Keep Kick/Snare backbone faithful; subtly vary Motif/Hat/Perc density & rotation */
        if (i == SIL_TR_MOTIF || i == SIL_TR_HAT || i == SIL_TR_PERC) {
            hits += (int)(sil_rand(&sil_rng_s) % 3u) - 1;
            if (hits < 1) hits = 1;
            if (hits >= len) hits = len > 1 ? len - 1 : 1;
            rot = (rot + (int)(sil_rand(&sil_rng_s) % (i == SIL_TR_MOTIF ? 4u : 3u))) % (len > 0 ? len : 1);
        }
        sil.tr[i].len     = (uint8_t)len;
        sil.tr[i].hits    = (uint8_t)hits;
        sil.tr[i].rot     = (uint8_t)rot;
        sil.tr[i].div     = p->tr[i][3];
        sil.tr[i].prob    = p->tr[i][4];
        sil.tr[i].every   = (i == 0 || i == 4) ? 3 : (i == 3 ? 2 : 0);
        sil.tr[i].mute    = p->tr[i][5];
        int acc = ((i == 1 || i == 2) ? 55 : 40) + ((int)(sil_rand(&sil_rng_s) % 13u) - 6);
        int gh  = ((cat == 6) ? 0 : (i == 2 || i == 3 ? (cat == 0 ? 28 : 16) : (i == 0 ? 12 : 0)));
        if (gh > 0) gh += (int)(sil_rand(&sil_rng_s) % 11u) - 5;
        int rt  = (idx == 31 || idx == 33 || idx == 39) ? 28 : (i == 3 ? 12 : (i == 0 && (sil_rand(&sil_rng_s) & 3u) == 0 ? 14 : 0));
        sil.tr[i].accent  = (uint8_t)(acc < 0 ? 0 : acc > 100 ? 100 : acc);
        sil.tr[i].ghost   = (uint8_t)(gh < 0 ? 0 : gh > 100 ? 100 : gh);
        sil.tr[i].ratchet = (uint8_t)(rt < 0 ? 0 : rt > 100 ? 100 : rt);
        sil.tr[i].step    = 0;
        sil.tr[i].seed    = sil_rand(&sil_rng_s) ^ ((uint32_t)(idx + 1) * 0x9E3779B9u) ^ ((uint32_t)i * 0x85EBCA6Bu);
    }
    sil.chord_deg = SIL_PROGS[sil.prog][sil.chord_idx & 3u];
    sil_anchor_save(-1);
    sil_busy = 0;
}

void sil_init(void)
{
    for (int i = 0; i < SIL_MV; i++) {
        mvoice[i] = (sil_mvoice_t){0};
    }
    for (int i = 0; i < 4; i++) pvoice[i].active = 0;
    sil.run = 0;
    sil.sel_tr = SIL_TR_MOTIF;
    sil.show_manual = 1; /* on-screen shortcut hints ON by default (toggle in GLO > Cfg) */
    sil.lang = 0;        /* 0 = EN (default), 1 = FR (toggle in GLO > Cfg SEL+K1) */
    sil.drone_cnt = 0;   /* 0 = 1 Drone ECO (default, optimal CPU), 1 = 2 Drones (high CPU warning) */
    sil.a3_detune = 32;
    sil.a3_sub = 55;
    sil.a3_cut = 62;
    sil.a3_reso = 35;
    sil.a3_drive = 42;
    sil.a3_glide = 24;
    sil.a3_sel = 0;
    sil.a3_wave[0] = 0; sil.a3_wave[1] = 0; sil.a3_wave[2] = 2; /* Saw, Saw, Square Sub */
    sil.a3_oct[0]  = 0; sil.a3_oct[1]  = 0; sil.a3_oct[2]  = -1;
    sil.a3_det[0]  = 0; sil.a3_det[1]  = 9; sil.a3_det[2]  = -4;
    sil.a3_lvl[0]  = 90; sil.a3_lvl[1] = 80; sil.a3_lvl[2] = 60;
    sil.arp_mode = SIL_ARP_OFF;
    sil.arp_div = 1;  /* 1/8 */
    sil.arp_span = 2; /* 2 octaves */
    sil.arp_latch = 0;
    sil.arp_gate = 70;
    sil.arp_ratchet = 1;
    sil.arp_accent = 45;
    sil.arp_voicing = 1;
    sil.arp_root = 0;
    sil.arp_held = 0;
    sil.lay_mute = 0;
    sil.mel_density = 45;
    sil.drum_density = 50;
    sil.evo_timer = 2;  /* Smooth 30s default progressive evolution (configurable Off, 10s..10m on SEQ > Evolve) */
    sil.evo_target = SIL_TR_ALL; /* ALL tracks by default (or pick a single track on SEQ > Evolve) */
    sil.evo_journey = 0; /* Off by default; turn to Cat or All on SEQ > Evolve (SEL+K2) */
    sil.evo_mel = 45;
    sil.evo_perc = 35;
    sil.evo_harm = 25;
    sil.evo_sound = 20;
    sil.evo_mode = SIL_EVO_MUTATE;
    sil.evo_drift = 35;
    sil.evo_rem_s = 30;
    sil.evo_cnt = 0;
    evo_acc_s = 0.0f;
    evo_drift_ph = 0.0f;
    harm_semi_cur = 0.0f;
    sil_harm_next = 0.0f;
    sil_preset(0);
}

/* -------------------------------------------------------------------------
 * Mathematical Harmonic Motif Picker (Chord-Tone Gravity!)
 * ------------------------------------------------------------------------- */
static int pick_motif_degree(int step, uint32_t seed)
{
    uint32_t h = (uint32_t)(step * 2654435761u) ^ seed;
    h ^= h >> 15;
    h *= 2246822519u;
    int cd = (int)sil.chord_deg;
    int sc_n = SIL_SC_N[sil.scale];
    int strong = ((step & 3) == 0);
    /* Chord tones over current degree: Root, 3rd, 5th, 7th, Octave */
    static const int8_t CHORD_T[5] = {0, 2, 4, 6, 7};

    if (strong) {
        /* Downbeat / strong pulse: anchor mathematically on chord root/3rd/5th */
        return cd + CHORD_T[h % 3u];
    }

    switch (sil.contour) {
    case 0: { /* Ostinato over active chord */
        static const int8_t OST[4] = {0, 2, 4, 2};
        return cd + OST[step & 3] + ((h & 3u) == 0 ? 1 : 0);
    }
    case 1: { /* Arpeggio on active chord triad + 7th/9th */
        static const int8_t ARP[6] = {0, 2, 4, 6, 4, 2};
        motif_arp_idx = (uint8_t)((motif_arp_idx + 1u) % 6u);
        return cd + ARP[motif_arp_idx];
    }
    case 2: { /* Pendulum around chord */
        int p = step % 8;
        int off = p < 4 ? p : (7 - p);
        return cd + off;
    }
    case 3: { /* Drift: voice-led walk gravitating toward chord tones */
        int mv = (int)(h % 3u) - 1;
        motif_walk_deg = (int8_t)(motif_walk_deg + mv);
        if (motif_walk_deg < -2) motif_walk_deg = 0;
        if (motif_walk_deg > sc_n) motif_walk_deg = (int8_t)(sc_n - 2);
        return cd + motif_walk_deg;
    }
    case 4: { /* Call-Response */
        if ((step & 7) < 4) return cd + CHORD_T[h % 5u];
        return cd + ((h & 1u) ? 0 : 4); /* calm resolution to root/5th */
    }
    default: { /* Fifths (cinematic open intervals) */
        static const int8_t F5[5] = {0, 4, 7, 11, 4};
        return cd + F5[h % 5u];
    }
    }
}

/* -------------------------------------------------------------------------
 * Sequencer Stepper & Harmonic Progression Clock
 * ------------------------------------------------------------------------- */
static void arp_fire(int idx, int first)
{
    static const int8_t CT[4] = {0, 2, 4, 6};
    static const int8_t VOI[SIL_NVOICINGS][4] = {
        {0, 4, 2, 6},   /* Open: root + fifth, then third + seventh */
        {0, 2, 4, 2},   /* Triad: root + third, then fifth + third */
        {0, 2, 4, 6},   /* Seventh: root + third, then fifth + seventh */
        {0, 1, 4, 1},   /* Sus2: root + second, then fifth + second */
        {0, 7, 4, 11},  /* Octaves: root + octave, then third + octave */
    };
    if (sil.lay_mute & (1u << SIL_LAY_SYNTH))
        return;
    const int span = arp_span_lock < 1 ? 1 : arp_span_lock > 3 ? 3 : arp_span_lock;
    const int total = 4 * span;
    float acc = 1.0f + (first ? (float)sil.arp_accent * 0.0035f : 0.0f);
    /* Scale note duration cleanly: gate 5 -> 0.18x staccato, 70 -> 0.96x full, 100 -> 1.32x legato */
    float gate = 0.12f + (float)sil.arp_gate * 0.012f;
    if (idx < 0 || idx >= total) idx = 0;
    next_dec_mul = gate;
    if (sil.arp_mode == SIL_ARP_CHORD) {
        const int v = sil.arp_voicing < SIL_NVOICINGS ? (int)sil.arp_voicing : 1;
        const int pair = (idx & 1) * 2;
        int d1 = arp_base_lock + VOI[v][pair];
        int d2 = arp_base_lock + VOI[v][pair + 1];
        start_motif_note(sil_scale_note(arp_root_lock, sil.scale, d1), fm_minf(0.86f * acc, 1.0f));
        next_dec_mul = gate;
        start_motif_note(sil_scale_note(arp_root_lock, sil.scale, d2), fm_minf(0.70f * acc, 1.0f));
        next_dec_mul = 1.0f;
    } else {
        int oct = idx / 4;
        int deg = arp_base_lock + CT[idx & 3] + oct * arp_sc_lock;
        float vel = (idx == 0 ? 0.88f : 0.72f) * acc;
        start_motif_note(sil_scale_note(arp_root_lock, sil.scale, deg), fm_minf(vel, 1.0f));
        next_dec_mul = 1.0f;
    }
}

static void sil_seq_advance(uint32_t k, float root_midi)
{
    if (sil_busy) return; /* main loop updating preset/dice/load: skip 1.4ms block safely */
    /* Drain live keyboard triggers (always active!) */
    while (sil_qr != sil_qw) {
        sil_ev_t ev = sil_q[sil_qr];
        sil_qr = (uint8_t)((sil_qr + 1u) & (SIL_Q_N - 1u));
        float vel = (float)ev.vel * (1.0f / 127.0f);
        if (ev.type == 0) {
            int root = (int)(root_midi + 0.5f) + (int)sil.m_oct * 12;
            int note = sil_scale_note(root, sil.scale, ev.deg);
            start_motif_note(note, vel);
        } else {
            start_perc_hit(ev.type, ev.deg, vel);
        }
    }

    /* Update smooth Drone Harmonic Lock offset */
    {
        float tgt = 0.0f;
        if (sil.harm_lock && (sil.run || sil.chord_ovr >= 0)) {
            int sc = sil.scale < SIL_NSCALES ? sil.scale : 0;
            int n = SIL_SC_N[sc];
            int semi = (int)SIL_SC_INT[sc][sil.chord_deg % n];
            if (semi > 7) semi -= 12; /* keep drones in their warm sweet spot [-4 .. +7] */
            tgt = (float)semi;
        }
        float rate = fm_minf((float)k / (0.18f * DR_SR), 1.0f);
        sil_harm_next += (tgt - sil_harm_next) * rate;
    }

    for (int i = 0; i < SIL_NTRACKS; i++) {
        if (sil.trig_flash[i] > 18) sil.trig_flash[i] -= 18;
        else sil.trig_flash[i] = 0;
    }

    float bpm = (float)sil.bpm;
    if (bpm < 40.0f) bpm = 40.0f;
    float beats_per_blk = (dr_ext_spb > 100.0f)
        ? ((float)k / dr_ext_spb)
        : ((bpm * (1.0f / 60.0f)) * ((float)k * (1.0f / DR_SR)));

    /* Dedicated Oscillator Arpeggiator & Permanent Chord Engine (runs even if EUCLID seq is stopped!) */
    if (sil.arp_mode != SIL_ARP_OFF && (sil.arp_held || sil.arp_latch)) {
        live_motif_s = 2.5f;
        uint8_t adv = sil.arp_div < SIL_NDIVS ? sil.arp_div : 1;
        uint8_t ratchet = sil.arp_ratchet < 1 ? 1 : sil.arp_ratchet > 4 ? 4 : sil.arp_ratchet;
        int sc_n = SIL_SC_N[sil.scale < SIL_NSCALES ? sil.scale : 0];
        int span = sil.arp_span < 1 ? 1 : sil.arp_span > 3 ? 3 : sil.arp_span;
        int total = 4 * span;

        /* ratchet: re-strike at 1/N of the step (multiply rate by ratchet!) */
        if (arp_rep > 0) {
            arp_rep_ph += (beats_per_blk * (float)ratchet) / SIL_DIV_BEATS[adv];
            if (arp_rep_ph >= 1.0f) {
                arp_rep_ph -= 1.0f;
                arp_rep--;
                arp_fire(arp_idx_lock, 0);
            }
        }
        arp_phase += beats_per_blk / SIL_DIV_BEATS[adv];
        if (arp_phase >= 1.0f) {
            arp_phase -= 1.0f;
            int base_deg = (int)sil.arp_root + (int)sil.chord_deg;
            int root = (int)(root_midi + 0.5f) + (int)sil.m_oct * 12;
            int idx;
            if (sil.arp_mode == SIL_ARP_UP) {
                idx = arp_step % total;
            } else if (sil.arp_mode == SIL_ARP_DN) {
                idx = (total - 1) - (arp_step % total);
            } else if (sil.arp_mode == SIL_ARP_RANDOM) {
                idx = (int)(sil_rand(&sil_rng_s) % (uint32_t)total);
            } else { /* PENDULUM / CHORD alternate their voicing by step too */
                int cyc = total > 1 ? (2 * total - 2) : 1;
                int p = arp_step % cyc;
                idx = p < total ? p : (cyc - p);
            }
            arp_base_lock = (int16_t)base_deg;
            arp_root_lock = (int16_t)root;
            arp_sc_lock = (uint8_t)sc_n;
            arp_span_lock = (uint8_t)span;
            arp_idx_lock = (int16_t)idx;
            arp_rep = (uint8_t)(ratchet - 1u);
            arp_rep_ph = 0.0f;
            arp_fire(idx, 1);
            if (sil.arp_mode == SIL_ARP_CHORD)
                arp_step = (uint8_t)((arp_step + 1u) & 7u);
            else
                arp_step = (uint8_t)((arp_step + 1u) % 24u);
        }
    } else {
        arp_phase = 0.99f; /* trigger immediately on next key press / latch */
        arp_step = 0;
        arp_rep = 0;
        arp_rep_ph = 0.0f;
    }

    if (!sil.run) {
        sil.evo_rem_s = SIL_EVO_SEC[sil.evo_timer < SIL_NEVOTIMERS ? sil.evo_timer : 0];
        return;
    }

    /* Timed Musical Evolution clock (10s, 30s, 1m, 2m, 5m, 10m) */
    {
        float dt_s = (float)k * (1.0f / DR_SR);
        uint16_t lim = SIL_EVO_SEC[sil.evo_timer < SIL_NEVOTIMERS ? sil.evo_timer : 0];
        if (lim > 0) {
            evo_acc_s += dt_s;
            if (evo_acc_s >= (float)lim) {
                sil_evolve_now();
            }
            int rem = (int)lim - (int)evo_acc_s;
            sil.evo_rem_s = (uint16_t)(rem > 0 ? rem : 0);
        } else {
            evo_acc_s = 0.0f;
            sil.evo_rem_s = 0;
        }
        /* Subtle organic energy breathing (evo_drift) */
        evo_drift_ph += dt_s * 0.018f; /* ~55s slow breath cycle */
        if (evo_drift_ph >= 1.0f) evo_drift_ph -= 1.0f;
    }

    bar_phase += beats_per_blk * 0.25f;
    if (bar_phase >= 1.0f) {
        bar_phase -= 1.0f;
        bar_count++;

        /* Advance Harmonic Chord Progression */
        uint8_t cb = sil.chord_bars < 1 ? 1 : sil.chord_bars;
        if (sil.chord_ovr < 0 && (bar_count % cb) == 0u) {
            sil.chord_idx = (uint8_t)((sil.chord_idx + 1u) & 3u);
            sil.chord_deg = SIL_PROGS[sil.prog < SIL_NPROGS ? sil.prog : 0][sil.chord_idx];
        }

        /* Auto-mutation (EVERY N bars) */
        for (int i = 0; i < SIL_NTRACKS; i++) {
            uint8_t evb = SIL_EVERY_BARS[sil.tr[i].every < SIL_NEVERY ? sil.tr[i].every : 0];
            if (evb && (bar_count % evb) == 0u) {
                sil_mutate(i);
            }
        }
    }
    sil.bar_pos = (uint8_t)((int)(bar_phase * 16.0f) & 15);

    /* Live Energy conductor macro (0..100) + gentle organic evo_drift breathing */
    int energy = (int)sil.mood;
    if (sil.evo_drift > 0) {
        int d_off = (int)(sil_sin1(evo_drift_ph) * (float)sil.evo_drift * 0.22f);
        energy += d_off;
        if (energy < 5) energy = 5;
        if (energy > 100) energy = 100;
    }

    if (live_motif_s > 0.0f) {
        live_motif_s -= (float)k * (1.0f / DR_SR);
        if (live_motif_s < 0.0f) live_motif_s = 0.0f;
    }

    for (int i = 0; i < SIL_NTRACKS; i++) {
        sil_track_t *t = &sil.tr[i];
        int lay_muted = (i == SIL_TR_MOTIF) ? (sil.lay_mute & (1u << SIL_LAY_SYNTH)) != 0
                      : (sil.lay_mute & (1u << SIL_LAY_DRUMS)) != 0;
        int tr_muted = t->mute || lay_muted || (i == SIL_TR_MOTIF && live_motif_s > 0.0f);
        uint8_t dv = t->div < SIL_NDIVS ? t->div : 0;
        float step_beats = SIL_DIV_BEATS[dv];

        /* Sub-step Ratchet retriggers (2x / 3x micro-rolls!) */
        if (ratch_rem[i] > 0) {
            ratch_ph[i] += beats_per_blk / (step_beats * 0.3333f);
            if (ratch_ph[i] >= 1.0f) {
                ratch_ph[i] -= 1.0f;
                ratch_rem[i]--;
                if (!tr_muted) {
                    float rvel = 0.55f + 0.15f * (float)ratch_rem[i];
                    if (i == SIL_TR_MOTIF) {
                        int root = (int)(root_midi + 0.5f) + (int)sil.m_oct * 12;
                        int mdeg = ratch_deg[i] + (ratch_rem[i] == 0 ? 2 : 1);
                        start_motif_note(sil_scale_note(root, sil.scale, mdeg), rvel);
                    } else {
                        start_perc_hit(i, ratch_deg[i], rvel);
                    }
                }
            }
        }

        /* Swing: even steps slightly longer, odd steps slightly shorter */
        float sw = (float)sil.swing * 0.008f; /* 0..0.40 */
        float cur_beats = step_beats * ((t->step & 1u) ? (1.0f - sw) : (1.0f + sw));
        if (cur_beats < 0.05f) cur_beats = 0.05f;
        tr_phase[i] += beats_per_blk / cur_beats;
        if (tr_phase[i] >= 1.0f) {
            tr_phase[i] -= 1.0f;
            int len = t->len < 1 ? 1 : t->len;
            int st = (int)t->step;
            if (st >= len) st = 0;

            if (!tr_muted) {
                /* Live Presence / Dispersion (mel_density for Motif, drum_density for Drums):
                 * 0 = silent/completely sparse, 1..49 = progressively fewer Euclidean hits & lower probability,
                 * 50 = exact Euclidean pattern, 51..100 = denser Euclidean hits + extra ghost/passing notes! */
                int dens = (i == SIL_TR_MOTIF) ? (int)sil.mel_density : (int)sil.drum_density;
                int eff_hits = (int)t->hits;
                int ghost_amt = (int)t->ghost;
                if (dens <= 0) {
                    eff_hits = 0;
                    ghost_amt = 0;
                } else if (dens < 50) {
                    eff_hits = (eff_hits * dens + 25) / 50;
                    if (t->hits > 0 && dens >= 10 && eff_hits < 1) eff_hits = 1;
                    ghost_amt = (ghost_amt * dens) / 50;
                } else if (dens > 50) {
                    int extra = ((len - eff_hits) * (dens - 50)) / 65;
                    eff_hits += extra;
                    if (eff_hits > len) eff_hits = len;
                    ghost_amt += ((dens - 50) * (i == SIL_TR_MOTIF ? 55 : 40)) / 50;
                    if (ghost_amt > 95) ghost_amt = 95;
                }
                int is_hit = (eff_hits > 0) ? sil_euclid_hit(st, len, eff_hits, t->rot) : 0;
                int is_ghost = 0;
                if (!is_hit && ghost_amt > 0 && dens > 0) {
                    if ((int)(sil_rand(&sil_rng_s) % 100u) < ghost_amt)
                        is_ghost = 1;
                }
                if (is_hit || is_ghost) {
                    int pr = is_ghost ? 100 : (int)t->prob;
                    if (!is_ghost) {
                        if (i == SIL_TR_KICK || i == SIL_TR_SNARE) {
                            if (energy < 22) pr = 0;
                            else pr = pr * (energy + 35) / 100;
                        } else {
                            pr = pr * (energy + 55) / 105;
                        }
                        if (dens < 50)
                            pr = (pr * (28 + (dens * 72) / 50)) / 100;
                        if (pr > 100) pr = 100;
                    } else if (energy < 22 && (i == SIL_TR_KICK || i == SIL_TR_SNARE)) {
                        pr = 0;
                    }

                    if ((int)(sil_rand(&sil_rng_s) % 100u) < pr) {
                        float vel;
                        if (is_ghost) {
                            vel = 0.32f + 0.16f * sil_randf(&sil_rng_s);
                        } else {
                            vel = (0.46f + 0.30f * (float)energy * 0.01f) + 0.18f * sil_randf(&sil_rng_s);
                            /* Accent on strong beats (step 0 or every 4th step) */
                            if ((st & 3) == 0 && t->accent > 0) {
                                float ab = (float)t->accent * 0.0045f * (st == 0 ? 1.0f : 0.65f);
                                if (i != SIL_TR_MOTIF)
                                    ab += (float)((int)sil.drum_density - 50) * 0.0025f;
                                vel += ab;
                            }
                        }
                        if (vel > 1.0f) vel = 1.0f;

                        int deg;
                        if (i == SIL_TR_MOTIF) {
                            deg = pick_motif_degree(st, t->seed);
                            int root = (int)(root_midi + 0.5f) + (int)sil.m_oct * 12;
                            start_motif_note(sil_scale_note(root, sil.scale, deg), vel);
                        } else {
                            deg = (int)((sil_rand(&sil_rng_s) ^ t->seed) % 7u);
                            start_perc_hit(i, deg, vel);
                        }

                        /* Ratchet roll check on main hits */
                        if (is_hit && t->ratchet > 0 && (int)(sil_rand(&sil_rng_s) % 100u) < (int)t->ratchet) {
                            ratch_rem[i] = (sil_rand(&sil_rng_s) & 1u) ? 2 : 1; /* 2x or 3x roll */
                            ratch_ph[i] = 0.0f;
                            ratch_deg[i] = (int8_t)deg;
                        }
                    }
                }
            }
            t->step = (uint8_t)((st + 1) % len);
        }
    }
}

/* -------------------------------------------------------------------------
 * Audio Render (called per block from dr_render)
 * ------------------------------------------------------------------------- */
int sil_is_active(void)
{
    if (sil.run && (sil.m_level > 0 || sil.p_level > 0)) return 1;
    if (sil.arp_mode != SIL_ARP_OFF && (sil.arp_held || sil.arp_latch) && sil.m_level > 0) return 1;
    if (sil_qr != sil_qw) return 1;
    for (int i = 0; i < SIL_MV; i++) if (mvoice[i].active) return 1;
    for (int i = 0; i < 4; i++) if (pvoice[i].active) return 1;
    return 0;
}

typedef struct {
    float m_lvl, p_lvl, m_send, p_send, m_dry, p_dry;
    float m_dec_c, m_fdec_c, m_tone_f, p_tone_f;
    float k_dec, k_dec_long, k_pdec, s_dec, h_dec, h_dec_long, tp_dec;
    float a3_gc, a3_drv, a3_r[3], a3_m[3];
    uint8_t a3_w[3];
    float mv_fcoef[SIL_MV], mv_q[SIL_MV], mv_dec_c[SIL_MV];
} sil_blk_p_t;

static inline float sil_osc_wave(float ph, uint8_t w)
{
    switch (w) {
    case 1: return 4.0f * fm_fabsf(ph - 0.5f) - 1.0f;
    case 2: return ph < 0.5f ? 0.85f : -0.85f;
    case 3: return ph < 0.25f ? 0.85f : -0.85f;
    case 4: return sil_sin1(ph);
    default: return 2.0f * ph - 1.0f;
    }
}

/* Hot per-sample DSP loop in SRAM (DR_RAM_CODE): zero Flash XIP contention with CPU1 during drone transitions! */
static void sil_dsp_blk(float *mixl, float *mixr, float *dryl, float *dryr, uint32_t k, const sil_blk_p_t *bp)
{
    const float patk_r = 1.0f / (0.0025f * DR_SR); /* 2.5 ms clickless perc attack */
    for (uint32_t j = 0; j < k; j++) {
        float ml = 0.0f, mr = 0.0f;
        float pl = 0.0f, pr = 0.0f;

        sil_wobble_ph += 1.45f * (1.0f / DR_SR);
        if (sil_wobble_ph >= 1.0f) sil_wobble_ph -= 1.0f;
        float wob = sil_sin1(sil_wobble_ph);

        if (bp->m_lvl > 0.0001f) {
            for (int vi = 0; vi < SIL_MV; vi++) {
                sil_mvoice_t *v = &mvoice[vi];
                if (!v->active) continue;

                float f = v->freq;
                if (v->voice == SIL_V_ANALOG3) {
                    v->cur_freq += (v->freq - v->cur_freq) * bp->a3_gc;
                    f = v->cur_freq * (1.0f + 0.0022f * wob);
                } else if (v->voice == SIL_V_LOFI || v->voice == SIL_V_TAPE_PNO) f *= (1.0f + 0.0045f * wob);
                else if (v->voice == SIL_V_LEAD || v->voice == SIL_V_BOWED) f *= (1.0f + 0.0035f * wob);

                float dp = f * (1.0f / DR_SR);
                if (v->voice != SIL_V_ANALOG3) {
                    v->ph1 += dp;
                    if (v->ph1 >= 1.0f) v->ph1 -= 1.0f;
                }

                float sig = 0.0f;
                switch (v->voice) {
                case SIL_V_ANALOG3: {
                    v->ph1 += dp * bp->a3_r[0];
                    if (v->ph1 >= 1.0f) v->ph1 -= (float)(int)v->ph1;
                    v->ph2 += dp * bp->a3_r[1];
                    if (v->ph2 >= 1.0f) v->ph2 -= (float)(int)v->ph2;
                    v->ph3 += dp * bp->a3_r[2];
                    if (v->ph3 >= 1.0f) v->ph3 -= (float)(int)v->ph3;
                    float o1 = sil_osc_wave(v->ph1, bp->a3_w[0]) * bp->a3_m[0];
                    float o2 = sil_osc_wave(v->ph2, bp->a3_w[1]) * bp->a3_m[1];
                    float o3 = sil_osc_wave(v->ph3, bp->a3_w[2]) * bp->a3_m[2];
                    sig = sil_tanh_fast((o1 + o2 + o3) * bp->a3_drv);
                    break;
                }
                case SIL_V_PLUCK: {
                    float saw = 2.0f * v->ph1 - 1.0f;
                    float tri = 4.0f * fm_fabsf(v->ph1 - 0.5f) - 1.0f;
                    sig = 0.65f * saw + 0.35f * tri;
                    break;
                }
                case SIL_V_BELL: {
                    v->ph2 += dp * 3.5f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float mod = sil_sin1(v->ph2) * (0.28f * v->fenv * bp->m_tone_f);
                    sig = sil_sin1(v->ph1 + mod);
                    break;
                }
                case SIL_V_LOFI: {
                    v->ph2 += dp * 4.0f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float body = sil_sin1(v->ph1);
                    float tine = sil_sin1(v->ph2) * v->fenv * v->fenv * 0.28f;
                    sig = sil_tanh_fast((body + tine) * 1.35f);
                    break;
                }
                case SIL_V_LEAD: {
                    v->ph2 += dp * 1.006f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    sig = 0.5f * ((2.0f * v->ph1 - 1.0f) + (2.0f * v->ph2 - 1.0f));
                    break;
                }
                case SIL_V_CHIP: {
                    v->ph2 += dp * 0.5f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float sq = (v->ph1 < 0.25f) ? 0.8f : -0.8f;
                    float sub = 4.0f * fm_fabsf(v->ph2 - 0.5f) - 1.0f;
                    sig = 0.65f * sq + 0.35f * sub;
                    break;
                }
                case SIL_V_GLASS: {
                    v->ph2 += dp * 1.4983f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    sig = 0.62f * sil_sin1(v->ph1) + 0.38f * sil_sin1(v->ph2);
                    break;
                }
                case SIL_V_TAPE_PNO: {
                    v->ph2 += dp * 2.002f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float s1 = sil_sin1(v->ph1);
                    float s2 = sil_sin1(v->ph2) * (0.42f * v->fenv);
                    float tri = (4.0f * fm_fabsf(v->ph1 - 0.5f) - 1.0f) * 0.22f * v->fenv;
                    sig = sil_tanh_fast((s1 + s2 + tri) * 1.25f);
                    break;
                }
                case SIL_V_BOWED: {
                    v->ph2 += dp * 0.996f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    sig = 0.45f * ((2.0f * v->ph1 - 1.0f) + (2.0f * v->ph2 - 1.0f));
                    break;
                }
                case SIL_V_MBOX: {
                    v->ph2 += dp * 5.0f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float mod = sil_sin1(v->ph2) * (0.18f * v->fenv * v->fenv);
                    sig = sil_sin1(v->ph1 + mod) * 0.92f;
                    break;
                }
                case SIL_V_ORGAN: {
                    v->ph2 += dp * 2.0f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float s1 = sil_sin1(v->ph1);
                    float s2 = sil_sin1(v->ph2) * 0.52f;
                    float s3 = sil_sin1(v->ph1 * 3.0f) * 0.28f;
                    sig = sil_tanh_fast((s1 + s2 + s3) * 0.95f);
                    break;
                }
                case SIL_V_HARP: {
                    v->ph2 += dp * 3.0f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float f1 = sil_sin1(v->ph1);
                    float plk = (2.0f * v->ph1 - 1.0f) * 0.55f * v->fenv + sil_sin1(v->ph2) * 0.25f * v->fenv;
                    sig = 0.65f * f1 + plk;
                    break;
                }
                default: {
                    v->ph2 += dp * 0.5f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float sub = sil_sin1(v->ph2);
                    float saw = 2.0f * v->ph1 - 1.0f;
                    sig = sil_tanh_fast((0.72f * sub + 0.48f * saw) * 1.45f);
                    break;
                }
                }

                float atk_rate = (v->voice == SIL_V_GLASS || v->voice == SIL_V_BOWED || v->voice == SIL_V_ORGAN)
                                     ? (1.0f / (0.14f * DR_SR))
                                     : (1.0f / (0.005f * DR_SR));
                if (v->atk < 1.0f) {
                    v->atk += atk_rate;
                    if (v->atk > 1.0f) v->atk = 1.0f;
                }
                v->env *= bp->mv_dec_c[vi];
                v->fenv *= bp->m_fdec_c;
                if (v->env < 0.0005f) {
                    v->active = 0;
                    continue;
                }

                float filt_out;
                if (v->voice == SIL_V_ANALOG3) {
                    float g = bp->mv_fcoef[vi];
                    float u = sil_tanh_fast(sig - bp->mv_q[vi] * v->l4);
                    v->l1 += g * (u - v->l1);
                    v->l2 += g * (v->l1 - v->l2);
                    v->l3 += g * (v->l2 - v->l3);
                    v->l4 += g * (v->l3 - v->l4);
                    filt_out = fm_clampf(v->l4 * 1.25f, -1.4f, 1.4f);
                } else {
                    float fcoef = bp->mv_fcoef[vi];
                    float hp = sig - v->lp - bp->mv_q[vi] * v->bp;
                    v->bp = fm_clampf(v->bp + fcoef * hp, -1.8f, 1.8f);
                    v->lp = fm_clampf(v->lp + fcoef * v->bp, -1.8f, 1.8f);
                    filt_out = v->lp;
                }

                float out_v = filt_out * v->atk * v->env * v->vel * bp->m_lvl;
                float pan = vi ? 0.60f : 0.40f;
                ml += out_v * (1.0f - pan);
                mr += out_v * pan;
            }
        }

        if (bp->p_lvl > 0.0001f) {
            if (pvoice[0].active) {
                sil_pvoice_t *p = &pvoice[0];
                if (p->atk < 1.0f) { p->atk += patk_r; if (p->atk > 1.0f) p->atk = 1.0f; }
                float f = p->freq_end + (p->freq - p->freq_end) * p->penv;
                p->ph += f * (1.0f / DR_SR);
                if (p->ph >= 1.0f) p->ph -= 1.0f;
                float body = (p->kit == SIL_KIT_CHIP) ? (4.0f * fm_fabsf(p->ph - 0.5f) - 1.0f) : sil_sin1(p->ph);
                float click = sil_noisef(&sil_rng_s) * p->penv * p->penv * (p->kit == SIL_KIT_CINE ? 0.36f : 0.20f) * bp->p_tone_f;
                float drv = (p->kit == SIL_KIT_808 || p->kit == SIL_KIT_DUB) ? 1.65f : (p->kit == SIL_KIT_JAZZ ? 1.05f : 1.35f);
                float kd = (p->kit == SIL_KIT_808 || p->kit == SIL_KIT_CINE) ? bp->k_dec_long : bp->k_dec;
                float s = sil_tanh_fast((body + click) * drv) * p->atk * p->env * p->vel * bp->p_lvl * 1.05f;
                pl += s; pr += s;
                p->env *= kd; p->penv *= bp->k_pdec;
                if (p->env < 0.0008f) p->active = 0;
            }
            if (pvoice[1].active) {
                sil_pvoice_t *p = &pvoice[1];
                if (p->atk < 1.0f) { p->atk += patk_r; if (p->atk > 1.0f) p->atk = 1.0f; }
                p->ph += p->freq * (1.0f / DR_SR);
                if (p->ph >= 1.0f) p->ph -= 1.0f;
                float nz = sil_noisef(&sil_rng_s);
                float fc = 0.08f + 0.38f * bp->p_tone_f;
                p->lp += fc * (nz - p->lp);
                float body = sil_sin1(p->ph) * p->penv;
                float sig;
                if (p->kit == SIL_KIT_JAZZ) {
                    float br_env = p->env * (1.0f - p->penv * 0.7f);
                    sig = (nz - p->lp * 0.65f) * br_env * 0.90f;
                } else if (p->kit == SIL_KIT_DUB || p->kit == SIL_KIT_OST) {
                    sig = (0.68f * body + 0.42f * (nz - p->lp * 0.5f)) * p->env;
                } else if (p->kit == SIL_KIT_MICRO) {
                    float burst = (p->penv > 0.45f && p->penv < 0.68f) ? 1.25f : 1.0f;
                    sig = (0.32f * body + 0.78f * (nz - p->lp * 0.4f)) * p->env * burst;
                } else if (p->kit == SIL_KIT_CHIP) {
                    sig = ((nz > 0.0f ? 0.65f : -0.65f) * 0.62f + 0.35f * body) * p->env;
                } else {
                    sig = (0.45f * body + 0.72f * (nz - p->lp * 0.5f)) * p->env;
                }
                float s = sig * p->atk * p->vel * bp->p_lvl * 0.92f;
                pl += s * 0.92f; pr += s * 1.08f;
                p->env *= bp->s_dec; p->penv *= bp->k_pdec;
                if (p->env < 0.0008f) p->active = 0;
            }
            if (pvoice[2].active) {
                sil_pvoice_t *p = &pvoice[2];
                /* Soft brush/shaker attack on Jazz/Cine/LoFi; crisp snap on 808/Micro/Chip */
                float hat_atk = (p->kit == SIL_KIT_JAZZ || p->kit == SIL_KIT_CINE || p->kit == SIL_KIT_LOFI)
                                    ? (1.0f / (0.008f * DR_SR)) : patk_r;
                if (p->atk < 1.0f) { p->atk += hat_atk; if (p->atk > 1.0f) p->atk = 1.0f; }
                float nz = sil_noisef(&sil_rng_s);
                /* 2-stage silky air filter: removes harsh mid screech, leaves warm brushed air */
                float hp1 = nz - p->lp;
                p->lp += (0.48f + 0.34f * bp->p_tone_f) * hp1;
                float sig = hp1;
                if (p->kit == SIL_KIT_CHIP) {
                    sig = (hp1 > 0.0f ? 0.55f : -0.55f); /* intentional retro hat ONLY on Chip kit */
                } else if (p->kit == SIL_KIT_808 || p->kit == SIL_KIT_JAZZ || p->kit == SIL_KIT_CINE) {
                    /* Subtle high-frequency cymbal air shimmer (12% max, never video-gamey) */
                    p->ph += p->freq * (1.0f / DR_SR);
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    p->ph2 += p->freq_end * (1.0f / DR_SR);
                    if (p->ph2 >= 1.0f) p->ph2 -= 1.0f;
                    float metal = sil_sin1(p->ph) * sil_sin1(p->ph2);
                    sig = 0.88f * hp1 + 0.12f * metal;
                } else {
                    /* Warm taped shaker / soft hi-hat */
                    sig = hp1 * (0.72f + 0.25f * bp->p_tone_f);
                }
                float hd = (p->kit == SIL_KIT_JAZZ || p->kit == SIL_KIT_CINE) ? bp->h_dec_long : bp->h_dec;
                float s = sig * p->atk * p->env * p->vel * bp->p_lvl * 0.36f;
                pl += s * 1.08f; pr += s * 0.92f;
                p->env *= hd;
                if (p->env < 0.0008f) p->active = 0;
            }
            if (pvoice[3].active) {
                sil_pvoice_t *p = &pvoice[3];
                if (p->atk < 1.0f) { p->atk += patk_r; if (p->atk > 1.0f) p->atk = 1.0f; }
                float sig;
                float dec = bp->tp_dec;
                if (p->kit == SIL_KIT_CHIP) {
                    float dp = p->freq * (1.0f / DR_SR);
                    p->ph += dp;
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    sig = (p->ph < 0.25f ? 0.55f : -0.55f);
                } else if (p->kit == SIL_KIT_CINE || p->kit == SIL_KIT_808 || p->kit == SIL_KIT_DUB) {
                    /* Warm resonant Tom / Cinematic Taiko: organic pitch drop + soft body, zero tinny bell! */
                    float f = p->freq * (1.0f + 0.42f * p->penv);
                    p->ph += f * (1.0f / DR_SR);
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    float skin = sil_noisef(&sil_rng_s) * p->penv * p->penv * 0.16f * bp->p_tone_f;
                    sig = sil_tanh_fast((sil_sin1(p->ph) + skin) * 1.25f);
                } else if (p->kit == SIL_KIT_LOFI || p->kit == SIL_KIT_JAZZ || p->kit == SIL_KIT_MICRO) {
                    /* Warm wooden rim / tactile micro-perc: short woody knock, no loud ringing bell */
                    float f = p->freq * (1.0f + 0.28f * p->penv);
                    float dp = f * (1.0f / DR_SR);
                    p->ph += dp;
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    float nz = sil_noisef(&sil_rng_s);
                    p->lp += 0.28f * (nz - p->lp);
                    sig = (0.72f * sil_sin1(p->ph) + 0.28f * p->lp * p->penv);
                    dec = bp->s_dec; /* crisp short woody decay */
                } else {
                    /* OST kit: warm soft woody marimba / kalimba */
                    float dp = p->freq * (1.0f / DR_SR);
                    p->ph += dp;
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    p->ph2 += dp * p->freq_end;
                    if (p->ph2 >= 1.0f) p->ph2 -= 1.0f;
                    float mod = sil_sin1(p->ph2) * (0.14f * p->penv * bp->p_tone_f);
                    sig = sil_sin1(p->ph + mod) * 0.85f;
                }
                float s = sig * p->atk * p->env * p->vel * bp->p_lvl * 0.52f;
                pl += s * 0.88f; pr += s * 1.12f;
                p->env *= dec; p->penv *= bp->k_pdec;
                if (p->env < 0.0008f) p->active = 0;
            }
        }

        /* Warm bus glue saturator: prevents digital crackling even when all 5 tracks + drones hit together */
        float sl = sil_tanh_fast((ml * bp->m_send + pl * bp->p_send) * 1.1f) * 0.85f;
        float sr = sil_tanh_fast((mr * bp->m_send + pr * bp->p_send) * 1.1f) * 0.85f;
        float dl = sil_tanh_fast((ml * bp->m_dry + pl * bp->p_dry) * 1.1f) * 0.85f;
        float dr = sil_tanh_fast((mr * bp->m_dry + pr * bp->p_dry) * 1.1f) * 0.85f;

        mixl[j] += sl;
        mixr[j] += sr;
        dryl[j] = dl;
        dryr[j] = dr;
    }
}

void sil_render_pre_fx(float *mixl, float *mixr, float *dryl, float *dryr, uint32_t k, float drone1_midi)
{
    float rm = drone1_midi - sil_harm_next;
    while (rm < 36.0f) rm += 12.0f;
    while (rm > 60.0f) rm -= 12.0f;
    last_root_midi = rm;

    sil_seq_advance(k, rm);

    /* Smooth Motif & Perc levels per block (eliminates zipper/crackles on knob turns) */
    float m_tgt = (sil.lay_mute & (1u << SIL_LAY_SYNTH)) ? 0.0f : (float)sil.m_level * 0.0038f;
    float p_tgt = (sil.lay_mute & (1u << SIL_LAY_DRUMS)) ? 0.0f : (float)sil.p_level * 0.0034f;
    sil_mlvl_s += (m_tgt - sil_mlvl_s) * 0.25f;
    sil_plvl_s += (p_tgt - sil_plvl_s) * 0.25f;

    float energy_f = (float)sil.mood * 0.01f;
    static sil_blk_p_t bp; /* static to keep CPU1 job stack lean */
    bp.m_lvl = sil_mlvl_s;
    bp.p_lvl = sil_plvl_s;
    bp.m_send = (sil.lay_mute & (1u << SIL_LAY_FX)) ? 0.0f : (float)sil.m_send * 0.01f;
    bp.p_send = (sil.lay_mute & (1u << SIL_LAY_FX)) ? 0.0f : (float)sil.p_send * 0.01f;
    bp.m_dry = 1.0f - bp.m_send * 0.65f;
    bp.p_dry = 1.0f - bp.p_send * 0.55f;

    float m_dec_s = 0.08f + 2.8f * ((float)sil.m_decay * 0.01f) * ((float)sil.m_decay * 0.01f);
    bp.m_dec_c = fm_exp2f(-1.4427f / (m_dec_s * DR_SR));
    bp.m_fdec_c = fm_exp2f(-1.4427f / ((0.04f + 0.5f * m_dec_s) * DR_SR));
    bp.m_tone_f = (float)sil.m_tone * 0.012f + 0.25f;
    float tone_eff = fm_clampf((float)sil.m_tone * (0.75f + 0.45f * energy_f), 5.0f, 100.0f);
    float m_cut_base = 180.0f * fm_exp2f(tone_eff * 0.062f);

    float p_dec_s = 0.04f + 0.65f * ((float)sil.p_decay * 0.01f) * ((float)sil.p_decay * 0.01f);
    bp.p_tone_f = 0.15f + 0.85f * ((float)sil.p_tone * 0.01f) * (0.75f + 0.35f * energy_f);
    bp.k_dec = fm_exp2f(-1.4427f / ((0.12f + p_dec_s * 0.9f) * DR_SR));
    bp.k_dec_long = fm_exp2f(-1.4427f / ((0.28f + p_dec_s * 1.4f) * DR_SR));
    bp.k_pdec = fm_exp2f(-1.4427f / (0.022f * DR_SR));
    bp.s_dec = fm_exp2f(-1.4427f / ((0.06f + p_dec_s * 0.55f) * DR_SR));
    bp.h_dec = fm_exp2f(-1.4427f / ((0.018f + p_dec_s * 0.25f) * DR_SR));
    bp.h_dec_long = fm_exp2f(-1.4427f / ((0.08f + p_dec_s * 0.6f) * DR_SR));
    bp.tp_dec = fm_exp2f(-1.4427f / ((0.09f + p_dec_s * 1.1f) * DR_SR));

    float a3_cut_base = 110.0f * fm_exp2f(fm_clampf((float)sil.a3_cut * (0.72f + 0.45f * energy_f), 4.0f, 100.0f) * 0.068f);
    float a3_res = (float)sil.a3_reso * 0.034f;
    float a3_gs = 0.002f + 0.25f * ((float)sil.a3_glide * 0.01f) * ((float)sil.a3_glide * 0.01f);
    bp.a3_gc = fm_minf(1.0f / (a3_gs * DR_SR), 1.0f);
    bp.a3_drv = 1.0f + (float)sil.a3_drive * 0.025f;
    for (int o = 0; o < 3; o++) {
        float semi = (float)sil.a3_oct[o] * 12.0f + (float)sil.a3_det[o] * 0.01f;
        if (o == 1 && sil.a3_detune > 60)
            semi += (sil.a3_detune <= 85) ? 7.0f : 12.0f;
        bp.a3_r[o] = fm_exp2f(semi * (1.0f / 12.0f));
        bp.a3_w[o] = sil.a3_wave[o] <= 4 ? sil.a3_wave[o] : 0;
        float lvl = (float)sil.a3_lvl[o] * 0.0052f;
        if (o == 2) lvl *= (0.35f + 0.65f * (float)sil.a3_sub * 0.01f);
        bp.a3_m[o] = lvl;
    }

    for (int vi = 0; vi < SIL_MV; vi++) {
        sil_mvoice_t *v = &mvoice[vi];
        if (!v->active) { bp.mv_fcoef[vi] = 0.2f; bp.mv_q[vi] = 0.8f; bp.mv_dec_c[vi] = bp.m_dec_c; continue; }
        float gmul = v->dec_mul > 0.05f ? v->dec_mul : 1.0f;
        bp.mv_dec_c[vi] = fm_clampf(1.0f - (1.0f - bp.m_dec_c) / gmul, 0.9900f, 0.99998f);
        if (v->voice == SIL_V_ANALOG3) {
            float lfc = fm_clampf(a3_cut_base * (0.32f + 2.4f * v->fenv), 60.0f, 12000.0f);
            bp.mv_fcoef[vi] = fm_minf(2.0f * fm_sinf(FM_PI * lfc * (1.0f / DR_SR)), 0.68f);
            bp.mv_q[vi] = a3_res;
        } else {
            float fc = fm_clampf(m_cut_base * (0.35f + 2.2f * v->fenv), 80.0f, 13500.0f);
            bp.mv_fcoef[vi] = fm_minf(2.0f * fm_sinf(FM_PI * fc * (1.0f / DR_SR)), 0.82f);
            bp.mv_q[vi] = (v->voice == SIL_V_LEAD || v->voice == SIL_V_BOWED) ? 0.65f : 0.82f;
        }
    }

    sil_dsp_blk(mixl, mixr, dryl, dryr, k, &bp);
}
