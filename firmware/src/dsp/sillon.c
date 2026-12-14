/* SPDX-License-Identifier: GPL-3.0-only */
/* Sillon v0.2 DSP, Mathematical Harmonic Brain & Euclidean/Generative Sequencer.
 * Included directly by drone.c (unity compilation unit at -O2 -ffp-contract=off).
 * Single-precision float only (no libm, no double). */
#include "sillon.h"

sil_state_t sil;

static uint32_t sil_hash32(uint32_t x);
static uint32_t sil_part_rng(uint8_t role, uint8_t use);
#define SIL_RNG_SOUND   8u
#define SIL_RNG_HARMONY 9u
#define SIL_RNG_EVOLVE  10u

const char *const SIL_TR_NAME[SIL_NTRACKS] = {"Motif", "Kick", "Snare", "Hat", "Perc"};
const char *const SIL_VOICE_NAME[SIL_NVOICES] = {
    "Analog 3", "Pluck", "Bell FM", "LoFi Key", "Warm Ld", "Chip OST", "Glass", "Tape Pno", "Bowed",
    "MusicBox", "Organ", "Harp", "Sub Bass", "Kalimba", "Cello", "CS Brass",
    "Wobble", "FM Bass", "Choir", "Acid 303", "Reese", "Sitar", "Wurlitz", "HouseStb"
};
const char *const SIL_KIT_NAME[SIL_NKITS] = {
    "LoFi Tape", "Cinematic", "Micro IDM", "Studio OST", "Analog 808", "Vinyl Jazz", "Dark Dub", "Chiptune",
    "909 Club", "Trap 808", "Dub/DnB", "Acoustic", "AfroPerc"
};
const char *const SIL_SCALE_NAME[SIL_NSCALES] = {
    "Minor", "Dorian", "Lydian", "Hirajoshi", "Pent Min", "Pent Maj", "Whole", "Harm Min"
};
const char *const SIL_PROG_NAME[SIL_NPROGS] = {
    "Hold", "Cinema", "LoFi Jazz", "Ghibli", "Ambient", "Dark OST", "Epic",
    "Andalus", "RoyalRd", "Dorian", "Phryg", "NeoSoul", "Pop80s", "Bossa"
};
const char *const SIL_DEG_NAME[7] = {"I", "II", "III", "IV", "V", "VI", "VII"};
const char *const SIL_CONTOUR_NAME[SIL_NCONTOURS] = {
    "Ostinato", "Arp", "Pendulum", "Drift", "Call-Rsp", "Fifths", "Arp Algo"
};
const char *const SIL_DIV_NAME[SIL_NDIVS] = {"1/16", "1/8", "1/8T", "1/4", "1/2", "1 bar", "1/12"};
const char *const SIL_EVERY_NAME[SIL_NEVERY] = {"Off", "1 bar", "2 bars", "4 bars", "8 bars"};
const uint8_t SIL_CAT_START[SIL_NCATS + 1] = {0, 11, 21, 29, 36, 47, 56, 64, 72};

int sil_preset_cat(int idx)
{
    if (idx < 0) return 0;
    for (int c = 0; c < SIL_NCATS; c++) {
        if (idx < (int)SIL_CAT_START[c + 1]) return c;
    }
    return SIL_NCATS - 1;
}

const char *const SIL_PRESET_NAME[SIL_NPRESETS] = {
    /* 0..10: LO-FI (11) */
    "LoFi Rain", "LoFi Study", "LoFi Vinyl", "LoFi Tokyo", "LoFi Coffe", "LoFi Tape", "LoFi Soul", "LoFi 808",
    "LoFi Jazz", "LoFiSunset", "Neo Soul",
    /* 11..20: CINEMA (10) */
    "Cine Drama", "Cine Roman", "Cine Horr", "Cine Noir", "Cine SciFi", "Cine Actn", "Cine West", "Cine Epic",
    "Cine Inter", "Cine Abyss",
    /* 21..28: GAMES (8) */
    "Game Quest", "Game Boss", "Game Town", "Dungeon", "Game Cyber", "Ghibli Box", "Game Retro", "Stealth",
    /* 29..35: AMBIENT (7) */
    "Amb Mist", "Amb Space", "Amb Forest", "Temple Zen", "Amb Ocean", "Amb Aurora", "Amb Temple",
    /* 36..46: ELECTRO (11) */
    "Synthwave", "Berlin", "Trip-Hop", "Downtempo", "Dream Pop", "Vaporwave", "Krautrock", "Acid Drift",
    "Space Rock", "Mid Dub", "IDM Glitch",
    /* 47..55: WORLD (9) */
    "Nordic Ice", "Celtic", "Desert", "Gamelan", "Bossa LoFi", "Balkan", "Medieval", "Tibetan", "Afro Pulse",
    /* 56..63: FOCUS (8) */
    "Deep Sleep", "Rain Drops", "NightTrain", "Dawn Light", "Submerge", "Alpha Flow", "Cloud Nine", "Zero Grav",
    /* 64..71: GROOVE (8 distinct club/urban/bass Worlds — zero duplicates!) */
    "Boom-Bap", "Dark Trap", "Dubstep", "Bass House", "Liquid DnB", "UK Garage", "Techno 909", "FrenchFunk"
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
     {{16,5,0,1,82,0}, {16,3,0,0,90,0}, {16,2,4,0,85,0}, {16,5,1,0,62,0}, {16,3,2,1,52,0}}},
    {84, 5, 3, 2, 0, 55, 60, SIL_V_LOFI, 52, 58, 52, 1, 48, SIL_KIT_LOFI, 46, 42, 20,
     {{16,6,0,1,84,0}, {16,4,0,0,92,0}, {16,2,4,0,90,0}, {16,7,0,0,66,0}, {16,3,3,1,48,0}}},
    {74, 0, 4, 4, 3, 44, 60, SIL_V_ORGAN, 42, 76, 68, 0, 42, SIL_KIT_JAZZ, 40, 52, 32,
     {{12,4,0,1,78,0}, {12,2,0,1,80,0}, {12,2,3,1,72,0}, {12,5,1,1,58,0}, {12,3,2,1,48,0}}},
    {82, 3, 2, 2, 4, 50, 62, SIL_V_MBOX, 54, 68, 64, 1, 44, SIL_KIT_LOFI, 44, 46, 28,
     {{16,6,0,1,82,0}, {16,3,0,0,88,0}, {16,2,4,0,84,0}, {16,6,2,0,60,0}, {16,3,1,1,54,0}}},
    {80, 5, 2, 2, 2, 48, 64, SIL_V_LOFI, 48, 66, 56, 1, 42, SIL_KIT_JAZZ, 46, 48, 26,
     {{16,6,0,1,82,0}, {16,3,0,0,84,0}, {16,2,4,0,80,0}, {16,6,1,0,62,0}, {16,3,2,1,50,0}}},
    {72, 1, 4, 4, 3, 40, 62, SIL_V_TAPE_PNO, 40, 78, 72, 0, 40, SIL_KIT_LOFI, 36, 54, 34,
     {{16,4,0,1,78,0}, {16,2,0,0,84,0}, {16,2,4,0,78,0}, {16,5,2,0,54,0}, {16,2,3,1,46,0}}},
    {78, 4, 2, 2, 4, 54, 64, SIL_V_WURLI, 54, 72, 56, 0, 46, SIL_KIT_JAZZ, 48, 52, 24,
     {{12,5,0,1,84,0}, {12,3,0,0,88,0}, {12,2,3,0,84,0}, {12,6,1,0,66,0}, {12,3,2,1,54,0}}},
    {88, 4, 1, 2, 0, 65, 62, SIL_V_ANALOG3, 54, 62, 38, 0, 52, SIL_KIT_808, 56, 68, 20,
     {{16,5,0,0,88,0}, {16,3,0,0,94,0}, {16,2,4,0,88,0}, {16,7,0,0,72,0}, {16,3,2,0,56,0}}},
    /* LoFi Jazz, LoFiSunset, Neo Soul (8..10) */
    {76, 1, 2, 4, 4, 48, 64, SIL_V_TAPE_PNO, 50, 72, 62, 1, 42, SIL_KIT_JAZZ, 46, 50, 28,
     {{16,6,0,1,86,0}, {16,3,0,0,88,0}, {16,2,4,0,84,0}, {16,6,1,0,64,0}, {16,3,2,1,48,0}}},
    {82, 5, 3, 4, 2, 52, 64, SIL_V_KALIMBA, 58, 68, 58, 1, 44, SIL_KIT_LOFI, 46, 46, 26,
     {{16,6,0,1,86,0}, {16,3,0,0,90,0}, {16,2,4,0,86,0}, {16,6,1,0,64,0}, {16,3,2,1,52,0}}},
    {86, 1, 2, 4, 4, 54, 64, SIL_V_LOFI, 52, 68, 56, 1, 44, SIL_KIT_JAZZ, 48, 48, 26,
     {{16,6,0,1,86,0}, {16,3,0,0,90,0}, {16,2,4,0,86,0}, {16,7,1,0,66,0}, {16,3,3,1,50,0}}},

    /* === 11..20: CINEMA (10: Zimmer / Hisaishi-Morricone / Elfman / Vangelis / Williams / Silvestri) === */
    {68, 0, 1, 4, 5, 48, 64, SIL_V_CELLO, 56, 86, 84, 1, 40, SIL_KIT_CINE, 38, 68, 55,
     {{16,6,0,1,88,0}, {16,2,0,1,88,0}, {16,1,8,1,72,0}, {16,4,2,0,46,0}, {16,3,1,1,60,0}}},
    {72, 5, 3, 4, 2, 42, 64, SIL_V_TAPE_PNO, 58, 82, 80, 1, 32, SIL_KIT_JAZZ, 50, 56, 42,
     {{12,6,0,1,88,0}, {12,2,0,1,72,0}, {12,2,4,1,65,0}, {12,4,2,1,52,0}, {12,3,1,1,54,0}}},
    {62, 6, 5, 4, 3, 40, 62, SIL_V_MBOX, 48, 88, 88, 1, 38, SIL_KIT_CINE, 34, 76, 74,
     {{12,5,0,1,84,0}, {12,2,0,1,78,0}, {12,1,6,1,58,0}, {12,4,2,1,44,0}, {12,3,1,1,62,0}}},
    {74, 7, 5, 4, 4, 46, 60, SIL_V_BOWED, 46, 74, 76, 0, 42, SIL_KIT_JAZZ, 44, 56, 48,
     {{16,5,0,1,84,0}, {16,3,0,0,82,0}, {16,3,4,0,76,0}, {16,6,2,0,60,0}, {16,2,3,1,50,0}}},
    /* Cine SciFi: Blade Runner / Vangelis atmospheric CS-80 brass + deep cinematic pulse */
    {66, 1, 4, 4, 3, 52, 64, SIL_V_BRASS, 56, 84, 86, 0, 36, SIL_KIT_CINE, 38, 64, 62,
     {{16,5,0,1,86,0}, {16,2,0,1,84,0}, {16,1,8,1,72,0}, {16,4,2,1,44,0}, {16,3,2,1,54,0}}},
    {124, 0, 6, 4, 0, 80, 64, SIL_V_ANALOG3, 66, 48, 48, 0, 50, SIL_KIT_CINE, 58, 58, 38,
     {{16,8,0,0,92,0}, {16,4,0,0,96,0}, {16,2,4,0,92,0}, {16,8,0,0,76,0}, {16,4,1,0,68,0}}},
    {92, 7, 5, 4, 5, 60, 64, SIL_V_HARP, 62, 66, 68, 1, 46, SIL_KIT_OST, 54, 50, 46,
     {{12,5,0,1,88,0}, {12,4,0,0,90,0}, {12,2,3,0,84,0}, {12,6,1,0,66,0}, {12,4,2,0,70,0}}},
    {96, 0, 6, 4, 5, 76, 66, SIL_V_BOWED, 64, 78, 74, 1, 48, SIL_KIT_CINE, 54, 70, 52,
     {{16,6,0,1,92,0}, {16,4,0,0,94,0}, {16,3,4,0,86,0}, {16,7,0,0,66,0}, {16,4,2,1,70,0}}},
    /* Cine Inter, Cine Abyss (19..20) */
    {64, 0, 1, 4, 1, 48, 64, SIL_V_ORGAN, 58, 84, 84, 1, 34, SIL_KIT_CINE, 38, 72, 64,
     {{12,6,0,1,90,0}, {12,2,0,1,82,0}, {12,1,6,1,62,0}, {12,4,2,1,48,0}, {12,3,1,1,52,0}}},
    {60, 1, 4, 4, 2, 42, 64, SIL_V_CELLO, 54, 88, 86, 1, 34, SIL_KIT_CINE, 36, 76, 68,
     {{16,5,0,1,86,0}, {16,2,0,1,80,0}, {16,1,8,1,64,0}, {16,4,2,1,46,0}, {16,3,2,1,56,0}}},

    /* === 21..28: GAMES (8: Zelda / Celeste / Chrono Trigger / Cyberpunk / Hisaishi) === */
    {104, 0, 6, 4, 4, 68, 54, SIL_V_HARP, 60, 64, 58, 0, 50, SIL_KIT_OST, 54, 52, 36,
     {{16,10,0,1,92,0}, {16,4,0,0,92,0}, {16,2,4,0,85,0}, {16,7,0,0,70,0}, {16,4,1,0,68,0}}},
    {136, 7, 7, 2, 1, 86, 62, SIL_V_ANALOG3, 74, 42, 36, 0, 50, SIL_KIT_CHIP, 66, 46, 24,
     {{16,8,0,0,96,0}, {16,4,0,0,100,0}, {16,2,4,0,100,0}, {16,8,0,0,90,0}, {16,3,2,0,74,0}}},
    {96, 2, 3, 4, 2, 52, 62, SIL_V_MBOX, 64, 68, 64, 2, 38, SIL_KIT_JAZZ, 54, 50, 34,
     {{16,6,0,1,90,0}, {16,3,0,0,80,0}, {16,2,4,0,76,0}, {16,6,1,0,60,0}, {16,3,2,1,62,0}}},
    {68, 0, 5, 4, 3, 36, 60, SIL_V_BELL, 50, 86, 88, 1, 40, SIL_KIT_CINE, 36, 78, 72,
     {{16,5,0,1,84,0}, {16,2,0,1,78,0}, {16,1,7,1,58,0}, {16,3,2,1,44,0}, {16,3,1,1,62,0}}},
    {116, 1, 1, 4, 0, 74, 62, SIL_V_ANALOG3, 68, 56, 52, 0, 46, SIL_KIT_808, 60, 48, 34,
     {{16,10,0,1,94,0}, {16,4,0,0,100,0}, {16,2,4,0,100,0}, {16,8,0,0,90,0}, {16,2,4,0,65,0}}},
    {76, 2, 8, 2, 2, 46, 64, SIL_V_MBOX, 62, 76, 76, 2, 36, SIL_KIT_JAZZ, 52, 58, 38,
     {{12,6,0,1,90,0}, {12,2,0,1,76,0}, {12,2,3,1,70,0}, {12,5,1,1,58,0}, {12,3,2,1,54,0}}},
    {124, 1, 1, 4, 1, 72, 60, SIL_V_CHIP, 60, 50, 40, 0, 48, SIL_KIT_CHIP, 60, 46, 24,
     {{16,8,0,0,94,0}, {16,4,0,0,94,0}, {16,2,4,0,90,0}, {16,8,0,0,74,0}, {16,4,2,0,70,0}}},
    {96, 0, 5, 4, 0, 52, 62, SIL_V_REESE, 52, 62, 50, -1, 44, SIL_KIT_MICRO, 52, 40, 42,
     {{16,6,0,1,88,0}, {16,3,0,0,86,0}, {16,2,6,0,74,0}, {16,8,1,0,62,0}, {16,3,2,0,58,0}}},

    /* === 29..35: AMBIENT (7: Eno / Stars of the Lid / Silvestri The Abyss / Arnalds) === */
    {58, 3, 4, 8, 3, 28, 60, SIL_V_GLASS, 50, 92, 90, 1, 36, SIL_KIT_MICRO, 48, 42, 64,
     {{16,4,0,3,82,0}, {16,2,0,3,68,0}, {16,2,5,1,46,0}, {16,4,3,1,48,0}, {16,3,2,1,58,0}}},
    {54, 2, 0, 8, 5, 24, 60, SIL_V_GLASS, 46, 94, 94, 1, 38, SIL_KIT_CINE, 38, 80, 72,
     {{16,3,0,4,76,0}, {16,2,0,3,64,0}, {16,1,8,4,44,1}, {16,3,3,3,48,0}, {16,3,1,3,58,0}}},
    {66, 5, 4, 4, 3, 38, 60, SIL_V_HARP, 56, 80, 82, 1, 42, SIL_KIT_OST, 52, 54, 52,
     {{16,5,0,1,82,0}, {16,2,0,1,72,0}, {16,2,5,1,56,0}, {16,5,2,1,54,0}, {16,4,1,1,68,0}}},
    {62, 3, 4, 8, 5, 36, 62, SIL_V_HARP, 58, 84, 84, 1, 42, SIL_KIT_OST, 48, 60, 52,
     {{16,5,0,1,84,0}, {16,2,0,1,78,0}, {16,2,5,1,58,0}, {16,4,2,1,54,0}, {16,3,1,1,68,0}}},
    /* Amb Ocean: Alan Silvestri "The Abyss" — luminous underwater Lydian Glass + deep sonar pings */
    {54, 2, 4, 8, 5, 26, 62, SIL_V_GLASS, 48, 95, 94, 1, 38, SIL_KIT_CINE, 40, 82, 74,
     {{16,4,0,3,80,0}, {16,2,0,3,64,0}, {16,1,8,4,42,1}, {16,3,2,3,48,0}, {16,3,1,3,66,0}}},
    /* Amb Aurora, Amb Temple (34..35) */
    {52, 2, 3, 8, 5, 24, 60, SIL_V_GLASS, 48, 95, 94, 1, 36, SIL_KIT_MICRO, 44, 48, 70,
     {{16,3,0,4,76,0}, {16,2,0,3,62,0}, {16,1,8,4,42,1}, {16,3,2,3,48,0}, {16,3,1,3,58,0}}},
    {56, 3, 4, 8, 3, 28, 62, SIL_V_KALIMBA, 52, 88, 88, 1, 38, SIL_KIT_OST, 46, 56, 64,
     {{16,4,0,3,80,0}, {16,2,0,3,66,0}, {16,2,5,1,46,0}, {16,4,2,1,50,0}, {16,3,1,1,62,0}}},

    /* === 36..46: ELECTRO (11: Synthwave / Berlin / Trip-Hop / Dub / IDM / Space Rock) === */
    /* Synthwave: lush singing Warm Lead (Pop80s vi-IV-I-V) over driving 8th-note octave bass */
    {106, 0, 12, 2, 3, 74, 64, SIL_V_LEAD, 66, 66, 58, 0, 48, SIL_KIT_808, 60, 56, 36,
     {{16,6,0,1,94,0}, {16,4,0,0,96,0}, {16,2,4,0,92,0}, {16,8,1,0,72,0}, {16,3,2,1,58,0}}},
    {110, 1, 0, 4, 1, 64, 64, SIL_V_ANALOG3, 58, 58, 72, 0, 36, SIL_KIT_808, 48, 52, 54,
     {{16,11,0,0,90,0}, {16,2,0,1,80,0}, {16,2,4,1,66,0}, {16,6,0,0,58,0}, {16,3,1,1,52,0}}},
    {78, 0, 5, 4, 4, 56, 60, SIL_V_LOFI, 42, 66, 72, 0, 48, SIL_KIT_LOFI, 40, 56, 46,
     {{16,4,0,1,80,0}, {16,3,0,0,92,0}, {16,2,4,0,88,0}, {16,6,1,0,60,0}, {16,3,3,1,54,0}}},
    {92, 1, 11, 2, 2, 58, 62, SIL_V_WURLI, 54, 72, 64, 0, 44, SIL_KIT_DUB, 48, 52, 44,
     {{16,6,0,1,84,0}, {16,3,0,0,90,0}, {16,2,4,0,84,0}, {16,7,1,0,64,0}, {16,4,2,1,60,0}}},
    {98, 2, 12, 4, 5, 52, 64, SIL_V_CHOIR, 60, 82, 82, 1, 42, SIL_KIT_ACOUST, 54, 62, 54,
     {{16,6,0,1,86,0}, {16,3,0,0,82,0}, {16,2,4,0,76,0}, {16,7,0,0,60,0}, {16,3,1,1,54,0}}},
    {74, 5, 8, 2, 3, 42, 62, SIL_V_LEAD, 44, 80, 82, 0, 40, SIL_KIT_JAZZ, 38, 60, 52,
     {{16,5,0,1,80,0}, {16,2,0,0,84,0}, {16,2,4,0,78,0}, {16,5,2,0,56,0}, {16,3,1,1,52,0}}},
    {122, 1, 0, 4, 0, 72, 64, SIL_V_ANALOG3, 62, 48, 52, 0, 50, SIL_KIT_ACOUST, 58, 46, 32,
     {{16,8,0,0,90,0}, {16,4,0,0,96,0}, {16,2,4,0,92,0}, {16,8,0,0,76,0}, {16,4,1,0,58,0}}},
    {124, 0, 1, 2, 1, 78, 66, SIL_V_ACID, 70, 46, 44, -1, 48, SIL_KIT_808, 62, 62, 28,
     {{16,10,0,0,92,0}, {16,4,0,0,96,0}, {16,2,4,0,90,0}, {16,8,1,0,74,0}, {16,4,2,0,62,0}}},
    /* Space Rock, Mid Dub, IDM Glitch (44..46) */
    {94, 0, 6, 4, 5, 64, 64, SIL_V_BRASS, 62, 80, 76, 1, 48, SIL_KIT_ACOUST, 54, 60, 48,
     {{16,6,0,1,90,0}, {16,4,0,0,92,0}, {16,2,4,0,88,0}, {16,8,0,0,70,0}, {16,4,2,0,58,0}}},
    {72, 0, 5, 4, 4, 56, 60, SIL_V_LOFI, 44, 58, 78, 0, 48, SIL_KIT_DUB, 50, 50, 58,
     {{16,4,2,1,82,0}, {16,3,0,0,92,0}, {16,2,6,0,80,0}, {16,6,1,0,62,0}, {16,3,3,1,58,0}}},
    {128, 0, 1, 2, 3, 72, 58, SIL_V_BELL, 68, 46, 56, 1, 46, SIL_KIT_MICRO, 64, 36, 44,
     {{11,5,0,0,84,0}, {13,4,0,0,88,0}, {15,4,3,0,80,0}, {11,6,1,0,68,0}, {13,5,2,0,66,0}}},

    /* === 47..55: WORLD (9: Wardruna / Celtic / Desert / Gamelan / Bossa / Balkan / Tibetan / Afrobeat) === */
    {64, 0, 4, 4, 5, 44, 62, SIL_V_BOWED, 48, 86, 84, 0, 44, SIL_KIT_CINE, 36, 78, 62,
     {{16,4,0,3,80,0}, {16,2,0,1,88,0}, {16,1,8,1,68,0}, {16,3,2,1,44,0}, {16,3,1,1,62,0}}},
    {92, 1, 1, 2, 2, 58, 64, SIL_V_HARP, 62, 68, 62, 1, 44, SIL_KIT_OST, 54, 54, 42,
     {{12,7,0,1,88,0}, {12,3,0,0,88,0}, {12,2,3,0,80,0}, {12,6,1,0,64,0}, {12,4,2,1,66,0}}},
    {96, 7, 7, 4, 3, 62, 62, SIL_V_SITAR, 60, 66, 62, 1, 46, SIL_KIT_OST, 56, 52, 46,
     {{16,6,0,1,86,0}, {16,4,0,0,90,0}, {16,3,3,0,82,0}, {16,7,1,0,66,0}, {16,4,2,0,70,0}}},
    {102, 3, 0, 4, 1, 64, 62, SIL_V_BELL, 66, 68, 66, 1, 44, SIL_KIT_OST, 60, 62, 48,
     {{16,7,0,0,88,0}, {16,3,0,0,84,0}, {16,2,4,0,78,0}, {16,7,2,0,64,0}, {16,6,0,0,80,0}}},
    {116, 5, 13, 2, 4, 56, 62, SIL_V_TAPE_PNO, 56, 64, 54, 1, 42, SIL_KIT_JAZZ, 54, 48, 30,
     {{16,5,0,1,86,0}, {16,4,0,0,90,0}, {16,5,2,0,84,0}, {16,8,0,0,70,0}, {16,3,3,1,56,0}}},
    {122, 7, 5, 2, 0, 74, 62, SIL_V_PLUCK, 64, 50, 48, 1, 48, SIL_KIT_OST, 60, 50, 34,
     {{14,7,0,0,90,0}, {14,4,0,0,94,0}, {14,3,3,0,86,0}, {14,7,1,0,72,0}, {14,5,2,0,74,0}}},
    {104, 1, 4, 2, 2, 56, 64, SIL_V_HARP, 58, 70, 64, 1, 44, SIL_KIT_OST, 50, 58, 44,
     {{12,6,0,1,86,0}, {12,3,0,0,86,0}, {12,2,4,0,78,0}, {12,5,1,0,58,0}, {12,4,2,1,64,0}}},
    {52, 3, 0, 8, 5, 24, 60, SIL_V_GLASS, 44, 94, 92, 0, 34, SIL_KIT_CINE, 34, 88, 82,
     {{16,3,0,4,70,0}, {16,1,0,4,65,0}, {16,1,8,4,40,1}, {16,2,3,3,40,0}, {13,2,1,3,68,0}}},
    /* Afro Pulse (55) */
    {114, 1, 0, 4, 0, 74, 60, SIL_V_PLUCK, 62, 50, 44, 1, 50, SIL_KIT_AFRO, 58, 52, 28,
     {{16,7,0,0,88,0}, {16,5,0,0,92,0}, {16,3,2,0,84,0}, {16,9,1,0,72,0}, {16,5,3,0,78,0}}},

    /* === 56..63: FOCUS (8: Max Richter Sleep / Nils Frahm / Deep Work) === */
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
     {{16,5,0,1,82,0}, {16,2,0,0,76,0}, {16,2,4,0,68,0}, {16,5,1,0,52,0}, {16,3,2,1,52,0}}},
    {58, 5, 3, 4, 5, 30, 60, SIL_V_HARP, 54, 86, 86, 1, 28, SIL_KIT_JAZZ, 46, 62, 62,
     {{12,4,0,3,78,0}, {12,1,0,3,50,1}, {12,2,4,3,48,0}, {12,4,2,1,44,0}, {12,3,1,3,52,0}}},
    {48, 2, 0, 8, 5, 16, 58, SIL_V_GLASS, 42, 96, 94, 1, 22, SIL_KIT_CINE, 32, 84, 86,
     {{16,2,0,5,66,0}, {16,1,0,5,40,1}, {16,1,8,5,35,1}, {16,2,3,4,38,0}, {13,2,1,4,48,0}}},

    /* === 64..71: GROOVE (8 genuinely distinct club/urban/bass Worlds) === */
    /* 64 Boom-Bap: 90 BPM J Dilla / Premier Hip-Hop, FM Bass + Trap 808 */
    {90, 0, 11, 2, 4, 62, 66, SIL_V_FMBASS, 56, 56, 36, -1, 56, SIL_KIT_TRAP, 52, 54, 18,
     {{16,6,0,1,90,0}, {16,3,0,0,98,0}, {16,2,4,0,96,0}, {16,8,0,0,76,0}, {16,3,2,1,52,0}}},
    /* 65 Dark Trap: 140 BPM half-time (snare on beat 3 = step 8), eerie Choir + Trap 808 + cowbell */
    {140, 7, 10, 4, 3, 72, 64, SIL_V_CHOIR, 54, 78, 68, 1, 58, SIL_KIT_TRAP, 62, 68, 26,
     {{16,6,0,1,88,0}, {16,3,0,0,98,0}, {16,1,8,0,98,0}, {16,12,0,0,86,0}, {16,3,2,0,62,0}}},
    /* 66 Dubstep: 140 BPM half-time heavy 200Hz snare on beat 3 + bar-synced Ladder Wobble bass */
    {140, 0, 10, 4, 0, 82, 70, SIL_V_WOBBLE, 66, 74, 28, -1, 60, SIL_KIT_DNB, 64, 58, 22,
     {{16,4,0,1,96,0}, {16,2,0,0,100,0}, {16,1,8,0,100,0}, {16,8,0,0,84,0}, {16,2,4,0,64,0}}},
    /* 67 Bass House: Phlegmatic Dogs / Night Bass 126 BPM 909 4/4 + tight synced Ladder Wobble bass */
    {126, 0, 10, 4, 0, 80, 70, SIL_V_WOBBLE, 68, 58, 22, -1, 60, SIL_KIT_909, 64, 50, 18,
     {{16,6,0,1,96,0}, {16,4,0,0,100,0}, {16,2,4,0,100,0}, {16,8,2,0,90,0}, {16,4,2,0,62,0}}},
    /* 68 Liquid DnB: 160 BPM rolling breakbeat + lush Tape Piano & sub bass */
    {160, 1, 8, 2, 2, 74, 64, SIL_V_TAPE_PNO, 60, 72, 58, 1, 56, SIL_KIT_DNB, 60, 44, 28,
     {{16,6,0,1,90,0}, {16,3,0,0,96,0}, {16,2,4,0,96,0}, {16,8,0,0,86,0}, {16,4,2,0,66,0}}},
    /* 69 UK Garage: 128 BPM 2-step syncopated House Chord Stab + 909 Club */
    {128, 1, 9, 2, 4, 68, 64, SIL_V_STAB, 62, 52, 42, 0, 54, SIL_KIT_909, 58, 46, 24,
     {{16,8,0,1,90,0}, {16,3,0,0,96,0}, {16,2,4,0,94,0}, {16,8,1,0,82,0}, {16,3,3,0,60,0}}},
    /* 70 Techno 909: 132 BPM relentless 909 kick + squelchy Ladder Acid 303 */
    {132, 0, 10, 4, 1, 84, 66, SIL_V_ACID, 68, 48, 34, -1, 60, SIL_KIT_909, 66, 52, 24,
     {{16,8,0,0,94,0}, {16,4,0,0,100,0}, {16,2,4,0,94,0}, {16,8,2,0,88,0}, {16,4,1,0,66,0}}},
    /* 71 FrenchFunk: 116 BPM French Touch / Daft Punk FM Bass + 909 Club */
    {116, 1, 9, 2, 4, 72, 68, SIL_V_FMBASS, 66, 50, 32, -1, 56, SIL_KIT_909, 60, 48, 20,
     {{16,8,0,1,94,0}, {16,4,0,0,100,0}, {16,2,4,0,98,0}, {16,8,2,0,86,0}, {16,4,2,0,64,0}}}
};
const char *const SIL_ARP_NAME[SIL_NARPMODES] = {
    "Off", "Arp Up", "Arp Dn", "Pendul", "Chord", "Random", "Convrg", "Divrg", "CnvDiv", "Thumb"
};
const char *const SIL_VOICING_NAME[SIL_NVOICINGS] = {"Open", "Triad", "7th", "Sus2", "Octaves"};
const char *const SIL_EVO_NAME[SIL_NEVOTIMERS] = {"Off", "10s", "30s", "1 min", "2 min", "5 min", "10 min"};
const char *const SIL_EVO_MODE_NAME[3] = {"Mutate", "Reseed", "Drift"};
const char *const SIL_JRNY_NAME[3] = {"Off", "Cat", "All"};
const char *const SIL_A3W_NAME[5] = {"Saw", "Tri", "Square", "Pulse", "Sine"};
const char *const SIL_LAY_NAME[SIL_NLAYERS] = {"DRONES", "SYNTH", "DRUMS", "FX"};
const char *const SIL_FORM_NAME[SIL_NFORMS] = {"Off", "Arc 2m", "Arc 5m", "Radio"};
const char *const SIL_SEC_NAME[SIL_NSECT] = {"INTRO", "A", "B", "BREAK", "BUILD", "DROP", "OUTRO"};
const char *const SIL_USER_MODE_NAME[3] = {"AUTO", "USER", "REC"};
const char *const SIL_PFX_NAME[8] = {
    "LP Sub", "HP Drop", "Crush", "Chop 16", "Chop 8T", "Pump", "Drive", "DubWash"
};
enum { SIL_SEC_INTRO, SIL_SEC_A, SIL_SEC_B, SIL_SEC_BREAK, SIL_SEC_BUILD, SIL_SEC_DROP, SIL_SEC_OUTRO };
#define DM_DRUMS (1u << SIL_LAY_DRUMS)
#define DM_SYNTH (1u << SIL_LAY_SYNTH)
#define DM_FX    (1u << SIL_LAY_FX)
typedef struct { uint8_t type, bars; int8_t energy, mel, drum; uint8_t mute; } sil_dir_step_t;
/* Style-aware forms: the same DNA idea as the Worlds, but for time. The director applies these as offsets. */
static const sil_dir_step_t DIR_PLAN[8][9] = {
    /* LO-FI: 4/8-bar blocks, one element at a time, no hard drop (intro A B break A outro). */
    {{SIL_SEC_INTRO,4,-10,-10,-30,DM_DRUMS},{SIL_SEC_A,16,0,0,0,0},{SIL_SEC_B,8,5,5,-10,0},
     {SIL_SEC_BREAK,4,-10,-10,-40,DM_DRUMS},{SIL_SEC_A,16,0,5,0,0},{SIL_SEC_OUTRO,8,-10,-10,-20,0},{0xFF,0,0,0,0,0}},
    /* CINEMA: intro, theme, build, drop, contrast, break, return, outro */
    {{SIL_SEC_INTRO,8,-15,-15,-40,DM_DRUMS},{SIL_SEC_A,16,0,0,0,0},{SIL_SEC_BUILD,8,10,5,10,0},
     {SIL_SEC_DROP,16,20,15,20,0},{SIL_SEC_B,16,5,5,-10,0},{SIL_SEC_BREAK,8,-15,-20,-40,DM_DRUMS},
     {SIL_SEC_A,16,10,10,5,0},{SIL_SEC_OUTRO,8,-20,-25,-40,0},{0xFF,0,0,0,0,0}},
    /* GAMES: clean loops, vertical layers, a short break before the return. */
    {{SIL_SEC_INTRO,8,-10,-10,-30,DM_DRUMS},{SIL_SEC_A,16,0,0,0,0},{SIL_SEC_B,16,5,5,0,0},
     {SIL_SEC_BREAK,8,-10,-10,-40,DM_DRUMS},{SIL_SEC_A,16,10,10,10,0},{SIL_SEC_OUTRO,8,-10,-10,-20,0},{0xFF,0,0,0,0,0}},
    /* AMBIENT: long, patient arcs; drums leave room */
    {{SIL_SEC_INTRO,16,-15,-20,-50,DM_DRUMS},{SIL_SEC_A,32,0,0,0,0},{SIL_SEC_B,32,8,8,-10,0},
     {SIL_SEC_BREAK,16,-15,-20,-40,DM_DRUMS},{SIL_SEC_A,32,5,5,0,0},{SIL_SEC_OUTRO,16,-20,-25,-50,DM_DRUMS},{0xFF,0,0,0,0,0}},
    /* ELECTRO: groove, break, build, drop */
    {{SIL_SEC_INTRO,8,-10,-10,-30,DM_DRUMS},{SIL_SEC_A,32,0,0,0,0},{SIL_SEC_BREAK,8,-10,-10,-40,DM_DRUMS},
     {SIL_SEC_BUILD,8,10,10,10,0},{SIL_SEC_DROP,32,20,15,20,0},{SIL_SEC_OUTRO,8,-10,-10,-20,0},{0xFF,0,0,0,0,0}},
    /* WORLD: modal A/B with a percussion break */
    {{SIL_SEC_INTRO,8,-10,-10,-30,DM_DRUMS},{SIL_SEC_A,16,0,0,0,0},{SIL_SEC_B,16,5,5,-10,0},
     {SIL_SEC_BREAK,8,-10,-10,-40,DM_DRUMS},{SIL_SEC_A,16,5,5,0,0},{SIL_SEC_OUTRO,8,-15,-15,-30,0},{0xFF,0,0,0,0,0}},
    /* FOCUS: very long, very little drama */
    {{SIL_SEC_INTRO,16,-15,-20,-50,DM_DRUMS},{SIL_SEC_A,32,0,0,0,0},{SIL_SEC_B,32,5,5,-10,0},
     {SIL_SEC_OUTRO,16,-20,-25,-50,DM_DRUMS},{0xFF,0,0,0,0,0}},
    /* GROOVE: punchy club / hip-hop / bass arcs (intro -> groove -> break -> build -> drop!) */
    {{SIL_SEC_INTRO,8,-10,-10,-35,DM_DRUMS},{SIL_SEC_A,16,0,0,0,0},{SIL_SEC_BREAK,8,-12,-10,-40,DM_DRUMS},
     {SIL_SEC_BUILD,8,10,10,10,0},{SIL_SEC_DROP,32,20,15,20,0},{SIL_SEC_OUTRO,8,-10,-10,-20,0},{0xFF,0,0,0,0,0}},
};
static inline int sil_is_amb_world(int cat, uint8_t pid)
{
    (void)pid;
    return (cat == 3 || cat == 6);
}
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

/* 14 Musical 4-Chord Progressions (scale degrees 0..6 = I..VII) in Flash */
static const uint8_t SIL_PROGS[SIL_NPROGS][4] = {
    {0, 0, 0, 0}, /* 0  Hold:     I - I - I - I */
    {0, 5, 2, 6}, /* 1  Cinema:   i - VI - III - VII */
    {1, 4, 0, 5}, /* 2  LoFi Jazz: ii - V - I - vi */
    {0, 1, 3, 0}, /* 3  Ghibli:   I - II - IV - I */
    {0, 3, 5, 4}, /* 4  Ambient:  i - iv - VI - v */
    {0, 5, 3, 4}, /* 5  Dark OST: i - VI - iv - V */
    {5, 6, 0, 0}, /* 6  Epic:     VI - VII - i - i */
    {0, 6, 5, 4}, /* 7  Andalus:  i - VII - VI - V (Desert/Boss/Drama) */
    {3, 4, 2, 5}, /* 8  RoyalRd:  IV - V - iii - vi (J-Pop/DnB/Vaporwave) */
    {0, 3, 0, 3}, /* 9  Dorian:   i - IV - i - IV (Funk/UKG/Soul) */
    {0, 1, 0, 6}, /* 10 Phryg:    i - bII - i - VII (Trap/Techno/Dubstep) */
    {1, 4, 2, 5}, /* 11 NeoSoul:  ii - V - iii - vi (Boom-Bap/NeoSoul) */
    {5, 3, 0, 4}, /* 12 Pop80s:   vi - IV - I - V (Synthwave/Dream Pop) */
    {0, 5, 1, 4}  /* 13 Bossa:    I - vi - ii - V (Bossa/Jazz/Town) */
};

/* Per-World canonical musical key offset (semitones from D3 = MIDI 50), 0 B RAM! */
static const int8_t SIL_WORLD_KEY[SIL_NPRESETS] = {
    /* 0..10 LO-FI */     3, -2,  0,  1,  5, -5, -4, -1,  3,  2, -4,
    /* 11..20 CINEMA */   0,  3, -1,  2, -2, -5,  0,  5, -5, -2,
    /* 21..28 GAMES */    5, -1, -2,  0,  2,  3, -2, -4,
    /* 29..35 AMBIENT */  0, -5,  5,  0, -2,  3, -5,
    /* 36..46 ELECTRO */ -5,  2,  4, -2,  3,  1,  0,  5,  2, -5,  4,
    /* 47..55 WORLD */    0,  5,  2,  0,  3, -5,  0, -2, -2,
    /* 56..63 FOCUS */   -2,  3,  0,  5, -5,  2,  3, -5,
    /* 64..71 GROOVE */   1, -1,  3,  5,  2, -5,  4, -4
};

int8_t sil_world_root_semi(int idx)
{
    return (idx >= 0 && idx < SIL_NPRESETS) ? SIL_WORLD_KEY[idx] : 0;
}

uint8_t sil_world_plaits_eng(int idx)
{
    /* Assign FM-1 Plaits engines (0=X-Wave, 1=Add, 2=Strings, 4=Swarm, 5=Wavetable, 6=Formant) by World character */
    if (idx == 15 || idx == 30 || idx == 34 || idx == 63) return 5; /* SciFi / Space / Aurora / ZeroGrav: Wavetable */
    if (idx == 18 || idx == 19 || idx == 33 || idx == 40) return 2; /* Epic / Inter / Ocean / DreamPop: String Machine */
    if (idx == 13 || idx == 32 || idx == 54 || idx == 65) return 6; /* Horr / TempleZen / Tibetan / DarkTrap: Formant */
    if (idx == 36 || idx == 37 || idx == 44 || idx == 70) return 4; /* Synthwave / Berlin / SpaceRock / Techno: Swarm */
    if (idx == 29 || idx == 56 || idx == 61)              return 1; /* AmbMist / DeepSleep / AlphaFlow: Additive */
    return 0; /* Classic X-Wave analog drones */
}

uint8_t sil_world_pulse(int idx)
{
    /* Rhythmic gated Drone Pulse on Berlin / Synthwave / SciFi / Game Cyber / Techno */
    return (idx == 15 || idx == 25 || idx == 36 || idx == 37 || idx == 70) ? 1u : 0u;
}

static inline int sil_is_mono_voice(uint8_t v)
{
    return (v == SIL_V_ANALOG3 || v == SIL_V_WOBBLE || v == SIL_V_FMBASS ||
            v == SIL_V_ACID || v == SIL_V_SUBBASS || v == SIL_V_REESE);
}

static inline int sil_motif_is_bass_now(void)
{
    return (sil.m_voice == SIL_V_WOBBLE || sil.m_voice == SIL_V_FMBASS ||
            sil.m_voice == SIL_V_SUBBASS || sil.m_voice == SIL_V_REESE ||
            (sil.m_voice == SIL_V_ACID && sil.m_oct < 0));
}

uint8_t sil_bass_status(void)
{
    /* 0:ACTIVE, 1:MUTED, 2:SYNTH BASS, 3:AMB OFF, 4:USER SEQ */
    if (sil.b_level == 0 || (sil.lay_mute & (1u << SIL_LAY_BASS))) return 1;
    if (sil_is_amb_world(sil_preset_cat(sil.preset_id), sil.preset_id)) return 3;
    if (sil_motif_is_bass_now()) return 2;
    if (sil.user_mode != 0) return 4;
    return 0;
}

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

/* The harmonic frame, in the scale the player chose.
 * A chord is a root, a third, a fifth and a seventh measured in semitones, then found back in the
 * scale. Doing it in semitones (not by "degree + 2 / + 4") is what keeps a pentatonic or Hirajoshi
 * World consonant: in a five-note scale those degree steps are not a triad at all. */
static int sil_offset_for_interval(int sc, int cd, int target)
{
    int n = SIL_SC_N[sc];
    int c = ((cd % n) + n) % n;
    int root = SIL_SC_INT[sc][c];
    int best = 0, bestd = 99;
    for (int o = 0; o < n; o++) {
        int semi = SIL_SC_INT[sc][(c + o) % n] - root;
        if (semi < 0) semi += 12;
        int d = semi - target;
        if (d < 0) d = -d;
        if (d > 6) d = 12 - d;
        if (d < bestd) { bestd = d; best = o; }
    }
    return best;
}
static int sil_scale_is_minor(int sc)
{
    int t2 = SIL_SC_INT[sc][2] - SIL_SC_INT[sc][0];
    int t1 = SIL_SC_INT[sc][1] - SIL_SC_INT[sc][0];
    if (t2 < 0) t2 += 12;
    if (t1 < 0) t1 += 12;
    return (t2 == 3 || t1 == 3);
}
static void sil_chord_offsets(int sc, int cd, int out[4])
{
    int n = SIL_SC_N[sc];
    if (n == 7) {
        /* True diatonic 7th chord on 7-note scales (i, III, iv, v, VI, VII each keep their exact
         * major/minor 3rd & 7th instead of forcing minor onto major chords like VI, III, VII!). */
        out[0] = 0; out[1] = 2; out[2] = 4; out[3] = 6;
        return;
    }
    /* On 5/6-note scales, detect whether degree cd supports a major 3rd (4 st) or minor 3rd (3 st) */
    int c = ((cd % n) + n) % n;
    int root = SIL_SC_INT[sc][c];
    int has_maj3 = 0, has_min3 = 0;
    for (int o = 1; o < n; o++) {
        int semi = SIL_SC_INT[sc][(c + o) % n] - root;
        if (semi < 0) semi += 12;
        if (semi == 4) has_maj3 = 1;
        else if (semi == 3) has_min3 = 1;
    }
    int minor = has_min3 ? 1 : (has_maj3 ? 0 : sil_scale_is_minor(sc));
    static const int8_t T_MIN[4] = {0, 3, 7, 10};
    static const int8_t T_MAJ[4] = {0, 4, 7, 11};
    const int8_t *tg = minor ? T_MIN : T_MAJ;
    for (int k = 0; k < 4; k++)
        out[k] = sil_offset_for_interval(sc, cd, tg[k]);
}
/* A triad built on a scale degree can be diminished or augmented. Against a drone whose partner
 * is a fixed fifth, those roots beat and read as "out of tune"; the melody cannot repair that by
 * itself. Progressions therefore choose the nearest *consonant* degree (major/minor/quartal), not
 * the nearest degree at any cost. Whole-tone has no consonant triad, so it keeps its own colour. */
static int sil_triad_safe(int sc, int d)
{
    int n = SIL_SC_N[sc];
    int third = SIL_SC_INT[sc][(d + 2) % n] - SIL_SC_INT[sc][d % n];
    int fifth = SIL_SC_INT[sc][(d + 4) % n] - SIL_SC_INT[sc][d % n];
    if (third < 0) third += 12;
    if (fifth < 0) fifth += 12;
    if (third == 3 && fifth == 6) return 0;   /* diminished */
    if (third == 4 && fifth == 8) return 0;   /* augmented */
    return 1;
}
/* A progression degree is written in seven-note diatonic space (I..VII). Map its pitch class onto
 * the nearest consonant degree of the chosen scale instead of wrapping modulo 5 (which turned VI
 * into I) or landing on a diminished chord the drone cannot support. */
static int sil_map_prog_deg(int pd, int sc)
{
    int n = SIL_SC_N[sc];
    static const int8_t AEOL[7] = {0, 2, 3, 5, 7, 8, 10};
    static const int8_t ION[7]  = {0, 2, 4, 5, 7, 9, 11};
    const int8_t *ref = sil_scale_is_minor(sc) ? AEOL : ION;
    /* A seven-note scale already carries the real degree; only a five/six-note scale needs the
     * diatonic reference to keep the progression's function. */
    int target = (n >= 7) ? SIL_SC_INT[sc][((pd % 7) + 7) % 7]
                          : ref[((pd % 7) + 7) % 7];
    int best = -1, bestd = 99, fallback = 0, fbest = 99;
    for (int d = 0; d < n; d++) {
        int semi = SIL_SC_INT[sc][d];
        int dist = semi - target;
        if (dist < 0) dist = -dist;
        if (dist > 6) dist = 12 - dist;
        if (dist < fbest) { fbest = dist; fallback = d; }
        if (!sil_triad_safe(sc, d)) continue;
        if (dist < bestd) { bestd = dist; best = d; }
    }
    return best >= 0 ? best : fallback;
}

/* The curated contours and motif banks are written in seven-note diatonic steps. On a five- or
 * six-note scale, read them as pitch shape (a major/minor reference) and find the nearest degree
 * of the real scale. A fifth stays a fifth instead of becoming a sixth or an octave leap. */
static int sil_map_shape_deg(int off, int sc)
{
    int n = SIL_SC_N[sc];
    if (n >= 7) return off;
    static const int8_t AEOL[7] = {0, 2, 3, 5, 7, 8, 10};
    static const int8_t ION[7]  = {0, 2, 4, 5, 7, 9, 11};
    const int8_t *ref = sil_scale_is_minor(sc) ? AEOL : ION;
    int oct = off / 7, rem = off % 7;
    if (rem < 0) { rem += 7; oct--; }
    int semi = oct * 12 + ref[rem];
    int center = (off * n) / 7;
    int best = center, bestd = 999;
    for (int d = center - n; d <= center + n; d++) {
        int idx = d, o = 0;
        while (idx < 0) { idx += n; o--; }
        while (idx >= n) { idx -= n; o++; }
        int s = o * 12 + SIL_SC_INT[sc][idx];
        int dist = s - semi;
        if (dist < 0) dist = -dist;
        if (dist < bestd) { bestd = dist; best = d; }
    }
    return best;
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
        sil.chord_deg = (uint8_t)sil_map_prog_deg(sil.chord_ovr, sil.scale);
    }
}
void sil_chord_refresh(void)
{
    if (sil.chord_ovr >= 0) {
        sil.chord_deg = (uint8_t)sil_map_prog_deg(sil.chord_ovr, sil.scale);
        return;
    }
    uint8_t cslot = (sil.chord_idx & 3u);
    sil.chord_deg = (uint8_t)sil_map_prog_deg(SIL_PROGS[sil.prog < SIL_NPROGS ? sil.prog : 0][cslot], sil.scale);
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
    float ph, ph2, ph3, ph4;
    float freq, freq_end;
    float env, penv, atk;
    float vel;
    float lp, bp, hp, sh;
    uint8_t active;
    uint8_t kit;
} sil_pvoice_t;

static sil_mvoice_t mvoice[SIL_MV];
static uint8_t mvoice_rr = 0;
static sil_pvoice_t pvoice[4];

/* Dedicated ChoralRoot-style Chord-Locked Bass Voice (~40 bytes RAM, tight low end locked to Kick!) */
typedef struct {
    float ph, freq, env, fenv, atk, lp, vel, dec_c;
    uint8_t active;
} sil_bass_t;
static sil_bass_t bvoice;
static uint32_t hat_ph[6]; /* 6-oscillator integer bronze cymbal bank (TR-808 / acoustic hat ratios) */
static float sil_wobble_ph = 0.0f;
static float sil_mlvl_s = 0.0f, sil_plvl_s = 0.0f, sil_blvl_s = 0.0f; /* smoothed levels to avoid zipper/click */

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
static uint8_t motif_seq = 0;     /* notes played in the phrase, so a sparse Euclidean grid still hears the whole contour */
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
    __asm__ volatile("" ::: "memory");
    sil_qw = nw;
}

void sil_trig_perc(int tr_idx, int degree, float vel)
{
    if (tr_idx < SIL_TR_KICK || tr_idx > SIL_TR_PERC) return;
    uint8_t w = sil_qw, nw = (uint8_t)((w + 1u) & (SIL_Q_N - 1u));
    if (nw == sil_qr) return;
    sil_q[w].type = (uint8_t)tr_idx;
    sil_q[w].deg = (int8_t)degree;
    sil_q[w].vel = (uint8_t)(fm_clampf(vel, 0.05f, 1.0f) * 127.0f);
    __asm__ volatile("" ::: "memory");
    sil_qw = nw;
}

static void start_motif_note(int midi_note, float vel)
{
    /* Mono bass/lead voices use voice 0 cleanly (no muddy overlapping bass chords!) */
    int is_mono = sil_is_mono_voice(sil.m_voice);
    int slot = is_mono ? 0 : (int)mvoice_rr;
    if (!is_mono)
        mvoice_rr = (uint8_t)((mvoice_rr + 1u) % SIL_MV);
    sil_mvoice_t *v = &mvoice[slot];
    if (midi_note < 24) midi_note = 24;
    if (midi_note > 108) midi_note = 108;
    float new_f = sil_midi_hz((float)midi_note + dr_tune_semi());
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
    } else if (v->env < 0.25f) {
        /* Smooth re-attack from near-silence without downward step click */
        v->atk = v->env;
    }
    v->env = 1.0f;
    /* Velocity-to-timbre expression: soft notes play warm & intimate, forte peaks bloom open! */
    v->fenv = 0.35f + 0.65f * fm_clampf(vel, 0.1f, 1.0f);
    v->vel = vel;
    v->dec_mul = next_dec_mul;
    next_dec_mul = 1.0f;
    v->voice = sil.m_voice;
    v->active = 1;
    sil.last_note = (uint8_t)midi_note;
    sil.trig_flash[SIL_TR_MOTIF] = 255;
}

static void start_bass_note(int midi_note, float vel, float dec_s)
{
    if (sil.b_level == 0) return;
    /* Keep base bass strictly in tight sub/bass register C2..C3 (MIDI 36..48), then apply user b_tune (-12..+12 st)! */
    while (midi_note < 36) midi_note += 12;
    while (midi_note > 48) midi_note -= 12;
    midi_note += (int)sil.b_tune;
    if (midi_note < 24) midi_note = 24;
    if (midi_note > 64) midi_note = 64;
    bvoice.freq = sil_midi_hz((float)midi_note + dr_tune_semi());
    if (!bvoice.active) {
        bvoice.ph = 0.0f;
        bvoice.lp = 0.0f;
    }
    bvoice.atk = 0.0f; /* 6 ms soft attack = natural micro-sidechain letting Kick transient punch through! */
    bvoice.env = 1.0f;
    bvoice.fenv = 0.38f + 0.62f * fm_clampf(vel, 0.15f, 1.0f);
    bvoice.vel = fm_clampf(vel, 0.15f, 1.0f);
    float dmul = fm_exp2f(((float)sil.b_decay - 50.0f) * 0.032f);
    bvoice.dec_c = fm_exp2f(-1.4427f / (fm_clampf(dec_s * dmul, 0.08f, 3.2f) * DR_SR));
    bvoice.active = 1;
}

static void start_perc_hit(int tr_idx, int degree, float vel)
{
    int idx = tr_idx - 1;
    if (idx < 0 || idx > 3) return;
    sil_pvoice_t *p = &pvoice[idx];
    uint8_t kit = sil.p_kit < SIL_NKITS ? sil.p_kit : 0;
    float tmul = fm_exp2f((float)sil.p_tune[idx] * (1.0f / 12.0f));
    p->kit = kit;
    p->vel = vel;
    p->env = 1.0f;
    p->penv = 1.0f;
    p->atk = 0.0f;
    if (!p->active) {
        p->ph = 0.0f;
        p->ph2 = 0.0f;
        p->ph3 = 0.0f;
        p->ph4 = 0.0f;
        p->lp = 0.0f;
        p->bp = 0.0f;
        p->hp = 0.0f;
        p->sh = 0.0f;
    }
    p->active = 1;

    if (idx == 0) {
        /* KICK: 8 genuinely distinct kit pitch sweeps & weights, scaled by p_tune[0] */
        static const float KF0[SIL_NKITS] = {118.0f,  82.0f, 220.0f, 145.0f, 172.0f, 106.0f, 132.0f, 290.0f, 168.0f,  96.0f, 190.0f, 135.0f, 140.0f};
        static const float KF1[SIL_NKITS] = { 46.0f,  31.0f,  66.0f,  52.0f,  36.0f,  50.0f,  39.0f,  44.0f,  46.0f,  30.0f,  48.0f,  48.0f,  62.0f};
        p->freq = fm_clampf(KF0[kit] * tmul, 42.0f, 900.0f);
        p->freq_end = fm_clampf(KF1[kit] * tmul, 22.0f, 360.0f);
    } else if (idx == 1) {
        /* SNARE / RIM / BRUSH / CLAP: kit-specific body pitch scaled by p_tune[1] */
        static const float SF0[SIL_NKITS] = {180.0f, 116.0f, 375.0f, 305.0f, 195.0f, 210.0f, 465.0f, 250.0f, 240.0f, 285.0f, 200.0f, 225.0f, 410.0f};
        p->freq = fm_clampf(SF0[kit] * tmul, 65.0f, 1800.0f);
        p->freq_end = p->freq * (kit == SIL_KIT_808 || kit == SIL_KIT_909 || kit == SIL_KIT_TRAP ? 1.68f : 0.62f);
    } else if (idx == 2) {
        /* HAT / SHAKER / RIDE / MICRO-TICK: base metallic/clock pitch (SVF bandpass/HP tunes live in sil_render_pre_fx!) */
        static const float HF0[SIL_NKITS] = {580.0f, 660.0f, 820.0f, 540.0f, 540.0f, 710.0f, 460.0f, 9200.0f, 740.0f, 860.0f, 780.0f, 640.0f, 520.0f};
        p->freq = fm_clampf(HF0[kit] * tmul, 180.0f, 16500.0f);
        p->freq_end = p->freq * 1.447f;
    } else {
        /* PERC VOICE: 13 distinct kit characters, transposed by p_tune[3] semitones */
        static const int8_t CT[4] = {0, 2, 4, 7};
        static const float PRAT[SIL_NKITS] = {1.5f, 1.0f, 2.75f, 4.0f, 1.0f, 1.62f, 2.38f, 1.0f, 1.0f, 1.4815f, 1.0f, 1.0f, 1.33f};
        int root;
        if (kit == SIL_KIT_CINE) {
            root = (int)(last_root_midi + 0.5f) - 12;
            while (root < 33) root += 12;
            while (root > 46) root -= 12;
        } else if (kit == SIL_KIT_808 || kit == SIL_KIT_909 || kit == SIL_KIT_DNB || kit == SIL_KIT_DUB || kit == SIL_KIT_ACOUST) {
            root = (int)(last_root_midi + 0.5f) - 12;
            while (root < 38) root += 12;
            while (root > 48) root -= 12;
        } else if (kit == SIL_KIT_AFRO || kit == SIL_KIT_LOFI || kit == SIL_KIT_JAZZ) {
            root = (int)(last_root_midi + 0.5f);
            while (root < 45) root += 12;
            while (root > 56) root -= 12;
        } else if (kit == SIL_KIT_TRAP) {
            root = (int)(last_root_midi + 0.5f) + 12;
            while (root < 57) root += 12;
            while (root > 64) root -= 12;
        } else if (kit == SIL_KIT_MICRO) {
            root = (int)(last_root_midi + 0.5f) + 12;
            while (root < 58) root += 12;
            while (root > 70) root -= 12;
        } else {
            root = (int)(last_root_midi + 0.5f) + 12;
            while (root < 48) root += 12;
            while (root > 62) root -= 12;
        }
        int deg = (int)sil.chord_deg + CT[degree & 3];
        int note = sil_scale_note(root, sil.scale, deg) + (int)sil.p_tune[3];
        /* Keep Analog/Acoustic Toms & Congas strictly in real drum pitch range (zero laser beeps!) */
        if (kit == SIL_KIT_808 || kit == SIL_KIT_909 || kit == SIL_KIT_DNB || kit == SIL_KIT_DUB || kit == SIL_KIT_ACOUST) {
            while (note > 53) note -= 12;
            while (note < 36) note += 12;
        } else if (kit == SIL_KIT_AFRO) {
            while (note > 60) note -= 12;
            while (note < 44) note += 12;
        } else if (kit == SIL_KIT_TRAP) {
            while (note > 66) note -= 12;
            while (note < 56) note += 12;
        }
        if (note < 24) note = 24;
        if (note > 96) note = 96;
        p->freq = sil_midi_hz((float)note + dr_tune_semi());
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
    if (sil.world_seed > SIL_SEED_MAX) sil.world_seed = 0;
    if (sil.form >= SIL_NFORMS) sil.form = 0;
    if (sil.dir_energy < -50) sil.dir_energy = -50;
    if (sil.dir_energy > 50) sil.dir_energy = 50;
    if (sil.dir_drum < -50) sil.dir_drum = -50;
    if (sil.dir_drum > 50) sil.dir_drum = 50;
    if (sil.dir_mel < -50) sil.dir_mel = -50;
    if (sil.dir_mel > 50) sil.dir_mel = 50;
    if (sil.dir_sec > 8) sil.dir_sec = 0;
    if (sil.dir_bar > 1024) sil.dir_bar = 0;
    if (sil.user_mode > 2) sil.user_mode = 0;
    if (sil.user_len < 1 || sil.user_len > SIL_USER_STEPS) sil.user_len = 16;
    if (sil.user_step >= SIL_USER_STEPS) sil.user_step = 0;
    for (int i = 0; i < SIL_USER_STEPS; i++) {
        if (sil.user_note[i] < -1 || sil.user_note[i] > 15) sil.user_note[i] = -1;
        if (sil.user_vel[i] < 1) sil.user_vel[i] = 100;
        if (sil.user_vel[i] > 127) sil.user_vel[i] = 127;
    }
    if (sil.show_manual > 1) sil.show_manual = 1;
    if (sil.lang > 1) sil.lang = 0;
    if (sil.drone_cnt > 1) sil.drone_cnt = 1;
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
    if (sil.mel_density > 100) sil.mel_density = 50;
    if (sil.drum_density > 100) sil.drum_density = 50;
    if (sil.evo_timer >= SIL_NEVOTIMERS) sil.evo_timer = 0;
    if (sil.evo_mel > 100) sil.evo_mel = 40;
    if (sil.evo_perc > 100) sil.evo_perc = 35;
    if (sil.evo_harm > 100) sil.evo_harm = 25;
    if (sil.evo_sound > 100) sil.evo_sound = 20;
    if (sil.evo_mode > SIL_EVO_DRIFT) sil.evo_mode = SIL_EVO_MUTATE;
    if (sil.evo_drift > 100) sil.evo_drift = 25;
    if (sil.evo_grav > 100) sil.evo_grav = 60;
    if (sil.motif_var > 100) sil.motif_var = 50;
    if (sil.dir_synth < -50) sil.dir_synth = -50;
    if (sil.dir_synth > 50) sil.dir_synth = 50;
    if (sil.auto_arp > 1) sil.auto_arp = 1;
    if (sil.fx_crush > 100) sil.fx_crush = 0;
    if (sil.fx_filt < -50) sil.fx_filt = -50;
    if (sil.fx_filt > 50) sil.fx_filt = 50;
    if (sil.fx_reso > 100) sil.fx_reso = 25;
    if (sil.fx_pump > 100) sil.fx_pump = 0;
    if (sil.fx_width > 100) sil.fx_width = 50;
    if (sil.fx_drive > 100) sil.fx_drive = 0;
    sil.fx_punch = 0;
    if (sil.fx_latch > 1) sil.fx_latch = 0;
    if (sil.b_level > 100) sil.b_level = 75;
    if (sil.b_tune < -12) sil.b_tune = -12;
    if (sil.b_tune > 12) sil.b_tune = 12;
    if (sil.b_tone > 100) sil.b_tone = 50;
    if (sil.b_decay > 100) sil.b_decay = 50;
    if (sil.led_master > 100) sil.led_master = 100;
    if (sil.led_btn_bg > 100) sil.led_btn_bg = 15;
    if (sil.led_key_bg > 100) sil.led_key_bg = 25;
    if (sil.led_active > 100) sil.led_active = 100;
    if (sil.led_btn_hi > 100) sil.led_btn_hi = 100;
    if (sil.led_key_hi > 100) sil.led_key_hi = 100;
    if (sil.led_pulse > 100) sil.led_pulse = 100;
    if (sil.led_safe > 1) sil.led_safe = 1;
    if (sil.seed_hist_n > SIL_NHIST) sil.seed_hist_n = SIL_NHIST;
    if (sil.seed_hist_i >= SIL_NHIST) sil.seed_hist_i = 0;
    for (int i = 0; i < SIL_NHIST; i++)
        if (sil.seed_hist[i] > SIL_SEED_MAX) sil.seed_hist[i] = 0xFFFFFFFFu;
    if (sil.p_level > 100) sil.p_level = 42;
    if (sil.p_kit >= SIL_NKITS) sil.p_kit = 0;
    if (sil.p_tone > 100) sil.p_tone = 45;
    if (sil.p_decay > 100) sil.p_decay = 50;
    if (sil.p_send > 100) sil.p_send = 30;
    for (int i = 0; i < 4; i++) {
        if (sil.p_tune[i] < -24) sil.p_tune[i] = -24;
        if (sil.p_tune[i] > 24) sil.p_tune[i] = 24;
        if (sil.p_edec[i] > 100) sil.p_edec[i] = 50;
        if (sil.p_elvl[i] > 100) sil.p_elvl[i] = 80;
    }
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
    sil.chord_deg = (uint8_t)sil_map_prog_deg(SIL_PROGS[sil.prog][0], sil.scale);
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
    /* Elastic Anchor-Bounded Mutation: even after 20+ consecutive MUTATE ALL presses, every track
     * stays musically coherent around its Anchor (Kick/Snare pocket never turns into a machine-gun
     * or vanishes, Motif stays in a singable density band, Hat/Perc stay inside a tight groove!). */
    sil_busy = 1;
    int a = (tr_idx < 0) ? 0 : tr_idx;
    int b = (tr_idx < 0) ? SIL_NTRACKS - 1 : tr_idx;
    for (int i = a; i <= b; i++) {
        sil_track_t *t = &sil.tr[i];
        int len = t->len < 1 ? 16 : t->len;
        int anc = (int)t->anc_hits;
        uint32_t r = sil_hash32(t->seed ^ 0x85EBCA6Bu);   /* this track's own stream */
        int dh = (int)(r % 3u) - 1;
        int dr = (int)((r >> 4) % 3u) - 1;

        /* Elastic pull back toward Anchor if already deviated, so repeated mutations breathe instead of drifting */
        int dev = (int)t->hits - anc;
        int max_dev = (i == SIL_TR_KICK || i == SIL_TR_SNARE) ? 1 : 2;
        if (dev >= max_dev && dh > 0) dh = -1;
        else if (dev <= -max_dev && dh < 0) dh = 1;

        int lo = anc - max_dev;
        int hi = anc + max_dev;
        if (i == SIL_TR_SNARE && lo < anc) lo = anc; /* never drop the Snare backbeat below anchor */
        if (i == SIL_TR_KICK && hi > 5 && anc <= 5) hi = 5;
        if (i == SIL_TR_SNARE && hi > 3 && anc <= 3) hi = 3;
        if (i == SIL_TR_MOTIF && lo < 2 && anc >= 2) lo = 2;
        if (lo < 1 && anc > 0) lo = 1;
        if (lo < 0) lo = 0;
        if (hi > len - 1 && anc < len) hi = len - 1;
        if (hi > len) hi = len;
        if (hi < lo) hi = lo;

        int nh = (int)t->hits + dh;
        if (nh < lo) nh = lo;
        if (nh > hi) nh = hi;
        t->hits = (uint8_t)nh;

        /* Never shift Beat 1 off the downbeat (Motif/Kick) or Snare off the backbeat!
         * Bound Hat/Perc rotation to +-2 steps around anc_rot so groove pocket stays tight. */
        if (i != SIL_TR_MOTIF && i != SIL_TR_KICK && i != SIL_TR_SNARE) {
            int rdev = (int)t->rot - (int)t->anc_rot;
            if (rdev > len / 2) rdev -= len;
            if (rdev < -len / 2) rdev += len;
            if (rdev >= 2 && dr > 0) dr = -1;
            else if (rdev <= -2 && dr < 0) dr = 1;
            int nr = (int)t->rot + dr;
            if (nr < 0) nr += len;
            if (nr >= len) nr %= len;
            t->rot = (uint8_t)nr;
        }
        if (i == SIL_TR_MOTIF) {
            /* Theme-preserving musical mutation (JIANT-style): keep core motif bits (4..5) locked,
             * mutate only ornament/variation bits so the whistleable hook evolves without breaking! */
            uint32_t m = (r * 2654435761u) & ~0x30u;
            t->seed = (t->seed & 0x30u) | ((t->seed ^ m) & ~0x30u);
        } else {
            t->seed ^= (r * 2654435761u);
        }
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
     * or targeted single-track evolution when evo_target is 0..4!
     * GRAVITY pulls every move toward the current core: at 100 a RESEED becomes a
     * core-preserving mutation and harmonic jumps stop; at 0 Evolve is free. */
    uint32_t erng = sil_part_rng(SIL_RNG_EVOLVE, (uint8_t)(sil.evo_cnt & 0xFFu));
    uint32_t r = sil_rand(&erng);
    int changed = 0;
    int single = (sil.evo_target < SIL_NTRACKS);
    int max_tries = single ? 1 : SIL_NTRACKS;
    uint32_t grav = sil.evo_grav > 100 ? 100u : (uint32_t)sil.evo_grav;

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
                int mode = sil.evo_mode;
                if (mode == SIL_EVO_RESEED && (r % 100u) < grav)
                    mode = SIL_EVO_MUTATE;             /* stay near home instead of a new hook */
                if (mode == SIL_EVO_RESEED) {
                    int mlen = sil.tr[SIL_TR_MOTIF].len < 1 ? 1 : sil.tr[SIL_TR_MOTIF].len;
                    int ah = sil.tr[SIL_TR_MOTIF].anc_hits > 0 ? sil.tr[SIL_TR_MOTIF].anc_hits : 5;
                    int nh = ah + (int)(sil_rand(&erng) % 5u) - 2; /* stay within +-2 of anchor */
                    if (nh < 3) nh = 3;
                    if (nh > mlen - 2) nh = mlen - 2;
                    sil.tr[SIL_TR_MOTIF].seed = sil_rand(&erng);
                    sil.tr[SIL_TR_MOTIF].hits = (uint8_t)nh;
                } else if (mode == SIL_EVO_DRIFT) {
                    if ((r % 100u) < grav) {
                        /* Gravity keeps Beat 1 anchored: gently breathe hits +-1 around anchor. */
                        int mlen = sil.tr[SIL_TR_MOTIF].len < 1 ? 1 : sil.tr[SIL_TR_MOTIF].len;
                        int ah = sil.tr[SIL_TR_MOTIF].anc_hits > 0 ? sil.tr[SIL_TR_MOTIF].anc_hits : 5;
                        int nh = ah + ((r & 1u) ? 1 : -1);
                        if (nh < 2) nh = 2;
                        if (nh > mlen - 1) nh = mlen - 1;
                        sil.tr[SIL_TR_MOTIF].hits = (uint8_t)nh;
                    } else {
                        sil.tr[SIL_TR_MOTIF].seed ^= sil_rand(&erng) & 0x00FFFFFFu;
                    }
                } else {
                    sil_mutate(SIL_TR_MOTIF);
                    if ((r % 100u) >= grav)
                        sil.tr[SIL_TR_MOTIF].seed = sil_rand(&erng);
                }
                /* Harmonic jumps are the longest journey: they need the most freedom. */
                if (sil.evo_harm > 0 && ((r >> 8) % 100u) < (uint32_t)sil.evo_harm &&
                    ((r >> 24) % 100u) >= grav) {
                    sil.contour = (uint8_t)((sil.contour + 1u + ((r >> 12) % 2u)) % SIL_NCONTOURS);
                    if (sil.chord_ovr < 0 && sil.evo_harm >= 45)
                        sil.prog = (uint8_t)(1u + ((sil.prog + ((r >> 20) % 2u)) % (SIL_NPROGS - 1u)));
                }
                changed = 1;
            }
        } else {
            if (single || (sil.evo_perc > 0 && !sil.tr[ti].mute && (int)((r >> 4) % 100u) < (int)sil.evo_perc)) {
                int mode = sil.evo_mode;
                if (mode == SIL_EVO_RESEED && (r % 100u) < grav)
                    mode = SIL_EVO_MUTATE;
                if (mode == SIL_EVO_RESEED) {
                    int dlen = sil.tr[ti].len < 1 ? 1 : sil.tr[ti].len;
                    sil.tr[ti].seed = sil_rand(&erng);
                    sil.tr[ti].hits = (uint8_t)(1u + sil_rand(&erng) % (uint32_t)dlen);
                    sil.tr[ti].rot = (uint8_t)(sil_rand(&erng) % (uint32_t)dlen);
                } else if (mode == SIL_EVO_DRIFT) {
                    int rlen = sil.tr[ti].len < 1 ? 1 : sil.tr[ti].len;
                    if ((r % 100u) < grav) {
                        sil.tr[ti].rot = (uint8_t)((sil.tr[ti].rot + 1u) % (uint32_t)rlen);
                    } else {
                        sil.tr[ti].seed ^= sil_rand(&erng) & 0x00FFFFFFu;
                        sil.tr[ti].rot = (uint8_t)((sil.tr[ti].rot + 1u) % (uint32_t)rlen);
                    }
                } else {
                    sil_mutate(ti);
                    if ((r % 100u) >= grav)
                        sil.tr[ti].seed = sil_rand(&erng);
                }
                /* Gentle groove breath on that single instrument, scaled by Gravity. */
                if (((r >> 14) % 100u) >= grav) {
                    int gd = 9 - (int)(grav * 8u / 100u);
                    int gh = (int)sil.tr[ti].ghost + ((int)((r >> 20) % (uint32_t)gd) - gd / 2);
                    sil.tr[ti].ghost = (uint8_t)(gh < 0 ? 0 : gh > 75 ? 75 : gh);
                }
                changed = 1;
            }
        }
        r = sil_rand(&erng);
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

static uint32_t sil_part_rng(uint8_t role, uint8_t use);

void sil_dice(void)
{
    /* Mathematically safe, seed-linked musical DICE:
     * rolls a fresh World Seed (000000..999999, avoiding the last 8 takes) and derives a new
     * theme-faithful groove/contour deterministically from it — preserving the World's meter,
     * Beat-1 downbeat (Motif & Kick rot=0), Snare backbeat (rot=len/4), and curated density! */
    sil_busy = 1;
    sil_seed_roll();
    uint32_t drng = sil_part_rng(SIL_RNG_EVOLVE, 2);
    uint32_t r = sil_rand(&drng);
    const sil_preset_def_t *p = &SIL_PRESETS[sil.preset_id < SIL_NPRESETS ? sil.preset_id : 0];
    int m = sil.mood;
    uint8_t base_len = sil.tr[0].len;
    if (base_len != 12 && base_len != 14 && base_len != 8) base_len = 16;
    uint8_t backbeat = (uint8_t)(base_len / 4u);

    sil.tr[0].len  = base_len;
    {
        /* Stay faithful to the selected World's curated motif density (+-1..2 breathing room) */
        int mh = (int)p->tr[0][1] + ((int)((r >> 3) % 3u) - 1);
        if (mh < 3) mh = 3;
        if (mh > (int)base_len - 2) mh = (int)base_len - 2;
        sil.tr[0].hits = (uint8_t)mh;
    }
    sil.tr[0].rot  = 0;
    sil.tr[0].prob = (uint8_t)(84 + (m / 7));
    if (sil.tr[0].prob > 98) sil.tr[0].prob = 98;
    sil.tr[0].seed = sil_part_rng(SIL_TR_MOTIF, 1);

    sil.tr[1].len  = base_len;
    sil.tr[1].hits = (uint8_t)(m < 30 ? 2 : (m < 70 ? 3 : 4));
    sil.tr[1].rot  = 0;
    sil.tr[1].prob = (uint8_t)(86 + (m / 8));
    if (sil.tr[1].prob > 100) sil.tr[1].prob = 100;
    sil.tr[1].seed = sil_part_rng(SIL_TR_KICK, 1);

    sil.tr[2].len  = base_len;
    sil.tr[2].hits = (uint8_t)(m < 28 ? 1 : 2);
    sil.tr[2].rot  = backbeat;
    sil.tr[2].prob = (uint8_t)(82 + (m / 6));
    if (sil.tr[2].prob > 100) sil.tr[2].prob = 100;
    sil.tr[2].seed = sil_part_rng(SIL_TR_SNARE, 1);

    sil.tr[3].len  = base_len;
    {
        int hh = 4 + (m / 18);
        if (hh > (int)base_len / 2) hh = (int)base_len / 2;
        sil.tr[3].hits = (uint8_t)hh;
    }
    sil.tr[3].rot  = (uint8_t)((r >> 13) & 1u);
    sil.tr[3].prob = (uint8_t)(65 + (m / 4));
    if (sil.tr[3].prob > 95) sil.tr[3].prob = 95;
    sil.tr[3].seed = sil_part_rng(SIL_TR_HAT, 1);

    sil.tr[4].len  = base_len;
    sil.tr[4].hits = (uint8_t)(2 + (m / 36));
    if (sil.tr[4].hits > 4) sil.tr[4].hits = 4;
    sil.tr[4].rot  = (uint8_t)(1u + ((r >> 18) % (uint32_t)(base_len > 2 ? base_len - 2 : 1)));
    sil.tr[4].prob = (uint8_t)(58 + (m / 4));
    sil.tr[4].seed = sil_part_rng(SIL_TR_PERC, 1);

    /* Pick a musical contour (0..5: Ostinato, Arpeggio, Pendulum, Drift, Call-Resp, Fifths) */
    sil.contour = (uint8_t)((r >> 21) % 6u);
    for (int i = 0; i < SIL_NTRACKS; i++) {
        sil.tr[i].step = 0;
        tr_phase[i] = 0.0f;
    }
    bar_phase = 0.0f;
    bar_count = 0;
    motif_seq = 0;
    sil_rng_s = sil_part_rng(SIL_RNG_EVOLVE, 0);
    sil_anchor_save(-1);
    sil_busy = 0;
}

void sil_reseed(uint32_t entropy)
{
    sil_rng_s ^= entropy * 0x9E3779B9u + 0x517CC1B7u;
    (void)sil_rand(&sil_rng_s);
}

/* A small memory of recent takes: an automatic World roll must not hand the player the same core twice.
 * The player can still type any seed by hand; only the machine's own next roll consults this. */
static int seed_hist_has(uint32_t s)
{
    for (int i = 0; i < sil.seed_hist_n && i < SIL_NHIST; i++)
        if (sil.seed_hist[i] == s) return 1;
    return 0;
}
static void seed_hist_push(uint32_t s)
{
    if (sil.seed_hist_n < SIL_NHIST) {
        sil.seed_hist[sil.seed_hist_n++] = s;
    } else {
        sil.seed_hist[sil.seed_hist_i] = s;
        sil.seed_hist_i = (uint8_t)((sil.seed_hist_i + 1u) % SIL_NHIST);
    }
}

/* Per-part deterministic streams: the seed of a World, the part and the purpose each get their own hash.
 * Mutating HAT therefore cannot move MOTIF, KICK or the harmony, and re-entering a seed rebuilds every part. */
static uint32_t sil_hash32(uint32_t x)
{
    x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16;
    return x;
}
static uint32_t sil_part_rng(uint8_t role, uint8_t use)
{
    uint32_t x = sil.world_seed ^ ((uint32_t)sil.preset_id << 16) ^
                 ((uint32_t)role * 0x9E3779B9u) ^ ((uint32_t)use * 0x85EBCA6Bu) ^ 0xC2B2AE35u;
    uint32_t r = sil_hash32(x);
    return r ? r : 1u;
}

void sil_preset(int idx)
{
    sil_busy = 1;
    if (idx < 0 || idx >= SIL_NPRESETS) idx = 0;
    const sil_preset_def_t *p = &SIL_PRESETS[idx];
    sil.preset_id = (uint8_t)idx;
    sil.chord_ovr = -1;
    sil.chord_idx = 0; /* always start cleanly on Phrase A (Bar 1 / Chord I) */
    sil.bpm = p->bpm; /* stay faithful to each genre's canonical tempo pocket */
    sil.scale = p->scale;
    sil.prog = p->prog;
    /* Respect each World's curated harmonic rhythm (2 bars for Lo-Fi/Jazz/Funk/Bossa, 4-8 for Cinema/Ambient!) */
    sil.chord_bars = p->cbars < 1 ? 2 : p->cbars;
    /* Reset dedicated Bass Line per World so previous detuning/mutes never leak across Worlds! */
    sil.b_tune = 0;
    sil.b_level = 75;
    sil.b_tone  = (sil_preset_cat(idx) == 4 || sil_preset_cat(idx) == 7) ? 68
                : (sil_preset_cat(idx) == 1 ? 30 : 48);
    sil.b_decay = (sil_preset_cat(idx) == 1) ? 74
                : (sil_preset_cat(idx) == 4 || sil_preset_cat(idx) == 7 ? 42 : 52);
    bar_phase = 0.0f;
    bar_count = 0;
    motif_seq = 0;
    sil.harm_lock = 1;
    sil.lay_mute = 0;
    sil.mel_density = 50;
    sil.drum_density = 50;
    sil.contour = p->contour; /* always stay faithful to each World's curated musical contour */
    {
        uint32_t grng = sil_part_rng(SIL_RNG_SOUND, 0);
        int md = (int)p->mood + ((int)(sil_rand(&grng) % 13u) - 6);
        sil.mood = (uint8_t)(md < 15 ? 15 : md > 95 ? 95 : md);
        int mt = (int)p->m_tone + ((int)(sil_rand(&grng) % 17u) - 8);
        sil.m_tone = (uint8_t)(mt < 20 ? 20 : mt > 92 ? 92 : mt);
    }
    sil.m_level = p->m_lvl;
    sil.m_voice = p->m_voice;
    sil.m_decay = p->m_dec;
    sil.m_send = p->m_send;
    sil.m_oct = p->m_oct;
    {
        /* A quiet percussion bed read as too discreet in the Ambient/Focus presets:
         * lift any preset under 55, and Ambient a little more. Loud genres keep their mix. */
        int pl = p->p_lvl;
        if (pl > 0 && pl < 55) pl += (sil_preset_cat(idx) == 3) ? 12 : 8;
        if (pl > 100) pl = 100;
        sil.p_level = (uint8_t)pl;
    }
    sil.p_kit = p->p_kit;
    sil.p_tone = p->p_tone;
    sil.p_decay = p->p_dec;
    sil.p_send = p->p_send;
    int cat = sil_preset_cat(idx); /* 0:LoFi, 1:Cinema, 2:Games, 3:Ambient, 4:Electro, 5:World, 6:Focus, 7:Groove */
    /* Genre-authentic human swing pocket */
    static const uint8_t CAT_SWING[SIL_NCATS] = {22, 6, 0, 4, 14, 16, 6, 12};
    sil.swing = CAT_SWING[cat];
    if (idx == 64 || idx == 69) sil.swing = 20; /* Boom-Bap / UK Garage swing pocket */
    else if (idx == 65 || idx == 66 || idx == 67 || idx == 68 || idx == 70) sil.swing = 0; /* Trap/Dubstep/BassHouse/DnB/Techno razor-tight */

    /* World-tailored Analog 3 synth patches (gives distinct analog timbres across Worlds!) */
    if (idx == 43) { /* Acid Drift: squelchy 303 high resonance + drive */
        sil.a3_wave[0] = 0; sil.a3_wave[1] = 2; sil.a3_wave[2] = 0;
        sil.a3_cut = 44; sil.a3_reso = 74; sil.a3_drive = 58; sil.a3_glide = 24;
    } else if (idx == 36) { /* Synthwave: singing warm saw+pulse lead with smooth legato glide */
        sil.a3_wave[0] = 0; sil.a3_wave[1] = 3; sil.a3_wave[2] = 2;
        sil.a3_cut = 62; sil.a3_reso = 32; sil.a3_drive = 30; sil.a3_glide = 18;
    } else if (idx == 37 || idx == 42) { /* Berlin / Krautrock: punchy saw+pulse */
        sil.a3_wave[0] = 0; sil.a3_wave[1] = 3; sil.a3_wave[2] = 2;
        sil.a3_cut = 64; sil.a3_reso = 36; sil.a3_drive = 34; sil.a3_glide = 8;
    } else if (idx == 22 || idx == 25) { /* Game Boss / Game Cyber: crisp arcade pulse+saw */
        sil.a3_wave[0] = 3; sil.a3_wave[1] = 0; sil.a3_wave[2] = 2;
        sil.a3_cut = 72; sil.a3_reso = 42; sil.a3_drive = 38; sil.a3_glide = 4;
    } else if (idx == 7) { /* LoFi 808: warm dusty triangle + sine */
        sil.a3_wave[0] = 1; sil.a3_wave[1] = 4; sil.a3_wave[2] = 4;
        sil.a3_cut = 46; sil.a3_reso = 18; sil.a3_drive = 22; sil.a3_glide = 14;
    } else { /* Default lush Analog 3 pad/lead */
        sil.a3_wave[0] = 0; sil.a3_wave[1] = 1; sil.a3_wave[2] = 2;
        sil.a3_cut = 58; sil.a3_reso = 28; sil.a3_drive = 26; sil.a3_glide = 12;
    }
    for (int i = 0; i < SIL_NTRACKS; i++) {
        uint32_t prng = sil_part_rng((uint8_t)i, 0);     /* each track its own stream */
        tr_phase[i] = 0.0f;
        ratch_rem[i] = 0;
        int len = (int)p->tr[i][0];
        int hits = (int)p->tr[i][1];
        int rot = (int)p->tr[i][2];
        /* Align Motif to exact bar multiples (16 or 12) so chord changes ALWAYS land on Beat 1! */
        if (i == SIL_TR_MOTIF && idx != 46 && idx != 52 && len != 8 && len != 12 && len != 16)
            len = 16;
        /* Keep Kick/Snare & Motif downbeat faithful; subtly vary Hat/Perc pocket */
        if (i == SIL_TR_HAT || i == SIL_TR_PERC) {
            hits += (int)(sil_rand(&prng) % 3u) - 1;
            if (hits < 1) hits = 1;
            if (hits >= len) hits = len > 1 ? len - 1 : 1;
            rot = (rot + (int)(sil_rand(&prng) % 3u)) % (len > 0 ? len : 1);
        }
        /* Keep every World's curated Motif hit count 100% faithful as written in SIL_PRESETS */
        sil.tr[i].len     = (uint8_t)len;
        sil.tr[i].hits    = (uint8_t)hits;
        sil.tr[i].rot     = (uint8_t)rot;
        sil.tr[i].div     = p->tr[i][3];
        sil.tr[i].prob    = p->tr[i][4];
        sil.tr[i].every   = (i == 4) ? 3 : 0; /* keep Motif locked until Evolve timer, Mutate, or DICE! */
        sil.tr[i].mute    = p->tr[i][5];
        int acc = ((i == 1 || i == 2) ? 55 : 40) + ((int)(sil_rand(&prng) % 13u) - 6);
        int gh  = ((cat == 6) ? 0 : (i == 2 || i == 3 ? (cat == 0 ? 28 : 16) : (i == 0 ? 12 : 0)));
        if (gh > 0) gh += (int)(sil_rand(&prng) % 11u) - 5;
        /* Keep Motif (i == 0) clean by default (zero accidental 40ms double-note ratchets unless IDM Glitch!);
         * user can always dial RTCHT manually on SEQ 3/6 Groove. */
        int rt  = (idx == 46) ? 28 : (i == 3 && cat != 2 && cat != 4 ? 10 : 0);
        sil.tr[i].accent  = (uint8_t)(acc < 0 ? 0 : acc > 100 ? 100 : acc);
        sil.tr[i].ghost   = (uint8_t)(gh < 0 ? 0 : gh > 100 ? 100 : gh);
        sil.tr[i].ratchet = (uint8_t)(rt < 0 ? 0 : rt > 100 ? 100 : rt);
        /* Electronic & Club/Groove kits are tight: no random ghost/ratchet on kick/snare/hat and no dropped
         * steps. A little air on the perc only (Trap/DnB hats stay crisp!). */
        if ((cat == 2 || cat == 4 || cat == 7) && i != SIL_TR_MOTIF) {
            sil.tr[i].prob = 100;
            sil.tr[i].ghost = (i == SIL_TR_PERC) ? 6 : 0;
            sil.tr[i].ratchet = (idx == 65 && i == SIL_TR_HAT) ? 18 : 0; /* Dark Trap hi-hat rolls! */
        }
        sil.tr[i].step    = 0;
        sil.tr[i].seed    = sil_part_rng((uint8_t)i, 1);
    }
    sil.chord_deg = (uint8_t)sil_map_prog_deg(SIL_PROGS[sil.prog][sil.chord_idx & 3u], sil.scale);
    sil_anchor_save(-1);
    sil_rng_s = sil_part_rng(SIL_RNG_EVOLVE, 0);      /* performance stream: deterministic after a seed */
    sil_director_reset();
    sil_busy = 0;
}

void sil_seed_set(uint32_t seed)
{
    /* The seed belongs to the World, not to the performance state: keep mutes, melody density, transport and
     * the arpeggiator right where the player left them while the new take is generated. */
    uint8_t keep_run = sil.run, keep_mute = sil.lay_mute, keep_mel = sil.mel_density;
    uint8_t keep_arp_mode = sil.arp_mode, keep_arp_latch = sil.arp_latch;
    uint8_t keep_m_level = sil.m_level, keep_p_level = sil.p_level;
    uint8_t keep_m_send = sil.m_send, keep_p_send = sil.p_send;
    sil.world_seed = seed % (SIL_SEED_MAX + 1u);
    sil_preset(sil.preset_id);
    sil_busy = 1;
    sil.run = keep_run;
    sil.lay_mute = keep_mute;
    sil.mel_density = keep_mel;
    sil.arp_mode = keep_arp_mode;
    sil.arp_latch = keep_arp_latch;
    sil.m_level = keep_m_level;
    sil.p_level = keep_p_level;
    sil.m_send = keep_m_send;
    sil.p_send = keep_p_send;
    sil_busy = 0;
    if (!seed_hist_has(sil.world_seed)) seed_hist_push(sil.world_seed);
}

void sil_seed_roll(void)
{
    /* A new take when the World changes: deterministic, but never one of the last eight cores. */
    uint32_t s = sil.world_seed, prev = sil.world_seed;
    for (int tries = 0; tries < 16; tries++) {
        s = (s * 73u + 419u + (uint32_t)sil.preset_id * 131u) % (SIL_SEED_MAX + 1u);
        if (s != prev && !seed_hist_has(s)) break;
    }
    sil.world_seed = s;
    if (!seed_hist_has(s)) seed_hist_push(s);
}

/* -------------------------------------------------------------------------
 * Long-form director: style-aware sections applied as offsets, never stored into the player's values.
 * ------------------------------------------------------------------------- */
static int8_t dir_t_energy, dir_t_mel, dir_t_drum;
static uint8_t dir_t_mute, dir_mute;
static uint8_t dir_rest;                 /* a deliberate one-bar breath, never stored */
static float dir_e_s, dir_m_s, dir_d_s;

static int dir_count(void)
{
    int cat = sil_preset_cat(sil.preset_id);
    const sil_dir_step_t *row = DIR_PLAN[cat];
    int n = 0;
    while (n < 9 && row[n].type != 0xFF)
        n++;
    return n ? n : 1;
}
static const sil_dir_step_t *dir_step(int sec)
{
    int cat = sil_preset_cat(sil.preset_id);
    const sil_dir_step_t *row = DIR_PLAN[cat];
    int n = dir_count();
    if (sec < 0) sec = 0;
    return &row[sec % n];
}
static int dir_bars(const sil_dir_step_t *s)
{
    int b = s->bars;
    if (sil.form == 1)                       /* Arc 2m: shorter sections */
        b = (b + 1) / 2;
    if (b < 4) b = 4;
    return b;
}
/* The breath: at the end of a phrase the director takes one element away for a bar.
 * It is what makes a long form feel phrased rather than merely endless; the tail of the
 * last note rings through it, so it reads as silence, not as a cut. */
static void sil_dir_breath(void)
{
    dir_rest = 0;
    if (!sil.form) return;
    int cat = sil_preset_cat(sil.preset_id);
    uint8_t ty = sil_dir_type(sil.dir_sec);
    if (ty != SIL_SEC_A && ty != SIL_SEC_B)   /* never under a build or a drop: keep their momentum */
        return;
    int period = sil_is_amb_world(cat, sil.preset_id) ? 16 : 8;      /* Ambient/Focus breathe half as often */
    if ((bar_count % (uint32_t)period) == (uint32_t)(period - 1))
        dir_rest = sil_is_amb_world(cat, sil.preset_id) ? DM_SYNTH : DM_DRUMS;
}
static void sil_dir_apply(void)
{
    if (!sil.form) {
        dir_t_energy = dir_t_mel = dir_t_drum = 0;
        dir_t_mute = dir_mute = 0;
        dir_rest = 0;
        return;
    }
    const sil_dir_step_t *s = dir_step(sil.dir_sec);
    int cat = sil_preset_cat(sil.preset_id);
    /* Ambient/Focus/Lo-Fi must not "wander" every return: their variation stays almost imperceptible. */
    int vamt = sil_is_amb_world(cat, sil.preset_id) ? 1 : (cat == 0 ? 2 : 3);
    int var = (sil.dir_var & 3) ? (sil.dir_var & 1 ? vamt : -vamt) : 0;
    int e = (int)s->energy + var;
    int m = (int)s->mel + var;
    int d = (int)s->drum + var;
    dir_t_energy = (int8_t)(e < -50 ? -50 : e > 50 ? 50 : e);
    dir_t_mel    = (int8_t)(m < -50 ? -50 : m > 50 ? 50 : m);
    dir_t_drum   = (int8_t)(d < -50 ? -50 : d > 50 ? 50 : d);
    dir_t_mute = s->mute;
    dir_mute = dir_t_mute;                   /* section mutes are on the bar line */
    sil_dir_breath();
}
static uint8_t user_play_step = 0;
uint8_t sil_user_play_step(void) { return user_play_step; }
uint32_t sil_bar_count(void) { return bar_count; }
void sil_director_reset(void)
{
    uint8_t was = sil_busy;
    sil_busy = 1;
    sil.dir_sec = 0;
    sil.dir_bar = 0;
    sil.dir_var = 0;
    dir_e_s = dir_m_s = dir_d_s = 0.0f;
    dir_rest = 0;
    sil_dir_apply();
    sil_busy = was;
}
void sil_director_skip(void)
{
    if (!sil.form) return;
    uint8_t was = sil_busy;
    sil_busy = 1;
    sil.dir_sec = (uint8_t)((sil.dir_sec + 1u) % (uint8_t)dir_count());
    sil.dir_bar = 0;
    if (!sil.dir_sec) sil.dir_var++;
    sil_dir_apply();
    sil_busy = was;
}
uint8_t sil_dir_type(uint8_t sec) { return dir_step((int)sec)->type; }
uint8_t sil_dir_len(uint8_t sec) { return (uint8_t)dir_bars(dir_step((int)sec)); }
uint8_t sil_dir_next(void) { return dir_step(((int)sil.dir_sec + 1) % dir_count())->type; }

void sil_user_clear(void)
{
    for (int i = 0; i < SIL_USER_STEPS; i++) {
        sil.user_note[i] = -1;
        sil.user_vel[i] = 100;
    }
    sil.user_step = 0;
    user_play_step = 0;
}
void sil_user_record(int degree, float vel)
{
    if (degree < 0) degree = 0;
    if (degree > 15) degree = 15;
    int ulen = sil.user_len < 1 ? 1 : (sil.user_len > SIL_USER_STEPS ? SIL_USER_STEPS : sil.user_len);
    int s = (sil.run ? (int)user_play_step : (int)sil.user_step) % ulen;
    sil.user_note[s] = (int8_t)degree;
    int v = (int)(vel * 127.0f + 0.5f);
    sil.user_vel[s] = (uint8_t)(v < 1 ? 1 : v > 127 ? 127 : v);
    if (!sil.run)
        sil.user_step = (uint8_t)((s + 1) % ulen); /* step-record auto-advances when stopped! */
}

static void sil_director_tick(void)
{
    if (!sil.form) {
        dir_t_energy = dir_t_mel = dir_t_drum = 0;
        dir_t_mute = dir_mute = 0;
        dir_rest = 0;
        return;
    }
    const sil_dir_step_t *s = dir_step(sil.dir_sec);
    if (++sil.dir_bar >= (uint16_t)dir_bars(s)) {
        sil.dir_bar = 0;
        sil.dir_sec = (uint8_t)((sil.dir_sec + 1u) % (uint8_t)dir_count());
        if (sil.dir_sec == 0)
            sil.dir_var++;
        s = dir_step(sil.dir_sec);
        sil_dir_apply();
    }
    sil_dir_breath();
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
    sil.drone_cnt = 1;   /* 1 = 2 Drones (default), 0 = 1 Drone ECO */
    sil.a3_detune = 32;
    sil.a3_sub = 55;
    sil.a3_cut = 62;
    sil.a3_reso = 35;
    sil.a3_drive = 42;
    sil.a3_glide = 24;
    sil.a3_sel = 0;
    sil.a3_wave[0] = 0; sil.a3_wave[1] = 0; sil.a3_wave[2] = 2; /* Saw, Saw, Square Sub */
    sil.a3_oct[0]  = 0; sil.a3_oct[1]  = 0; sil.a3_oct[2]  = -1;
    sil.a3_det[0]  = 0; sil.a3_det[1]  = 4; sil.a3_det[2]  = -2;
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
    sil.mel_density = 50;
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
    sil.evo_grav = 60;  /* hold the core: mutations stay welcome, reseeds do not throw the tune away */
    sil.motif_var = 50; /* neutral trim on the World's own variation dosage */
    sil.dir_synth = 0;  /* the Director does not push the Synth level until asked */
    sil.auto_arp = 1;
    sil.fx_crush = 0;
    sil.fx_filt = 0;
    sil.fx_reso = 25;
    sil.fx_pump = 0;
    sil.fx_width = 50;
    sil.fx_drive = 0;
    sil.fx_punch = 0;
    sil.fx_latch = 0;   /* AUTO ARP accompanies the theme on non-Ambient Worlds */
    sil.b_level = 75;
    sil.b_tune = 0;
    sil.b_tone = 50;
    sil.b_decay = 50;
    sil.led_master = 100;
    sil.led_btn_bg = 15; /* minimal steady glow on idle buttons for black FM-1 chassis */
    sil.led_key_bg = 25;
    sil.led_active = 100;
    sil.led_btn_hi = 100;
    sil.led_key_hi = 100;
    sil.led_pulse = 100;
    sil.led_safe = 1;
    sil.evo_rem_s = 30;
    sil.evo_cnt = 0;
    sil.seed_hist_n = 0;
    sil.seed_hist_i = 0;
    for (int i = 0; i < SIL_NHIST; i++) sil.seed_hist[i] = 0xFFFFFFFFu;
    for (int i = 0; i < 4; i++) {
        sil.p_tune[i] = 0;
        sil.p_edec[i] = 50;
        sil.p_elvl[i] = 80;
    }
    evo_acc_s = 0.0f;
    evo_drift_ph = 0.0f;
    harm_semi_cur = 0.0f;
    sil_harm_next = 0.0f;
    sil.world_seed = 7; /* a known first take; the player can dial any 000000..999999 on SEQ 1/5 */
    sil.user_mode = 0;
    sil.user_len = 16;
    sil.user_step = 0;
    for (int i = 0; i < SIL_USER_STEPS; i++) {
        sil.user_note[i] = -1;
        sil.user_vel[i] = 100;
    }
    sil_preset(29); /* Boot on mystical ambient World: Amb Mist (Hirajoshi, Glass, 60 BPM) */
}

/* -------------------------------------------------------------------------
 * Master Film-Score & Genre Phrase Composer (28 Curated Motifs x 7 Genres)
 * - 7 genre-authentic motif banks (LoFi 7th/9th, Zimmer/Williams/Elfman/Vangelis,
 *   Hisaishi/Zelda/OST, Eno Ambient, Berlin/Synthwave, World Modal, Richter/Frahm)
 * - True A -> A' -> B (lift) -> A_cadence (resolution) 4-bar musical form
 * - 100% deterministic per seed: stays locked & memorable until Evolve / Mutate / DICE
 * ------------------------------------------------------------------------- */
static int pick_motif_degree(int step, uint32_t seed, float *vel_io, float *gate_io)
{
    static const int8_t MOTIFS_CAT[SIL_NCATS][4][8] = {
        /* 0: LO-FI (Nujabes / J Dilla / Bill Evans — lush 7th/9th cascades & soulful pickups) */
        {
            {0, 2, 6, 4,  3, 2, 1, 0},
            {2, 4, 6, 5,  4, 2, 1, 0},
            {0, 0, 2, 4,  6, 4, 2, 1},
            {4, 6, 4, 2,  3, 2, 0,-1},
        },
        /* 1: CINEMA (Zimmer Time/Interstellar, John Williams 5ths, Danny Elfman Gothic, Vangelis) */
        {
            {0, 4, 2, 4,  0, 4, 5, 4}, /* Zimmer pulsing pedal ostinato */
            {0, 4, 5, 4,  2, 3, 2, 0}, /* John Williams heroic 5th leap & noble cadence */
            {0, 2, 1, 0,  4, 3, 2, 0}, /* Danny Elfman gothic music-box turn */
            {4, 3, 2, 0,  2, 4, 6, 4}, /* Vangelis majestic brass horizon */
        },
        /* 2: GAMES (Joe Hisaishi Ghibli, Koji Kondo Zelda, Mitsuda Chrono, Lena Raine Celeste) */
        {
            {0, 2, 4, 6,  5, 4, 2, 0}, /* Hisaishi nostalgic 7th peak */
            {0, 2, 4, 7,  6, 4, 3, 2}, /* Kondo soaring adventure theme */
            {2, 4, 5, 4,  2, 1, 2, 0}, /* Mitsuda bittersweet arch */
            {0, 4, 3, 4,  7, 5, 4, 2}, /* Celeste sparkling cascade */
        },
        /* 3: AMBIENT (Brian Eno / Stars of the Lid / Boards of Canada — spacious open 5ths & sus2) */
        {
            {0, 4, 3, 2,  0, 2, 4, 0},
            {0, 1, 4, 2,  0, 4, 2, 0},
            {4, 2, 0, 1,  2, 4, 2, 0},
            {0, 2, 4, 1,  0,-1, 0, 2},
        },
        /* 4: ELECTRO (Kavinsky / The Midnight / Timecop1983 / Tangerine Dream — lyrical neon lead hooks) */
        {
            {0, 2, 4, 2,  5, 4, 2, 0},
            {4, 4, 5, 4,  2, 0, 2, 4},
            {0, 4, 2, 4,  6, 4, 2, 0},
            {2, 4, 5, 4,  2, 1, 2, 0},
        },
        /* 5: WORLD (Wardruna / Celtic 6/8 / Desert / Gamelan — modal fifths & exotic turns) */
        {
            {0, 1, 4, 3,  2, 1, 0,-1},
            {0, 2, 4, 5,  4, 2, 0, 4},
            {4, 3, 2, 1,  0, 2, 4, 2},
            {0, 3, 4, 2,  1, 0, 2, 0},
        },
        /* 6: FOCUS (Max Richter Sleep / Nils Frahm / Olafur Arnalds — crystalline minimalist waves) */
        {
            {0, 2, 1, 2,  4, 2, 1, 0},
            {0, 1, 2, 1,  0, 2, 4, 2},
            {2, 1, 0, 1,  2, 4, 2, 0},
            {0, 4, 2, 4,  3, 2, 1, 0},
        },
        /* 7: GROOVE (Hip-Hop / Trap / Dubstep / DnB / House / Funk — punchy syncopated bass & club hooks) */
        {
            {0, 0, 2, 4,  0, 5, 4, 2},
            {0, 2, 0, 4,  3, 2, 0, 0},
            {0, 4, 2, 0,  5, 4, 2, 0},
            {0, 0, 4, 2,  0, 2, 4, 5},
        },
    };
    const int cat = sil_preset_cat(sil.preset_id);
    const int is_amb = sil_is_amb_world(cat, sil.preset_id);
    const int sc = sil.scale < SIL_NSCALES ? (int)sil.scale : 0;
    const int sc_n = SIL_SC_N[sc];
    const int cd = (int)sil.chord_deg % sc_n;
    const int phrase = (int)(sil.chord_idx & 3u); /* 0:A, 1:A', 2:B (lift), 3:A_cadence */
    /* A theme needs time to be remembered: four bars on the fast styles, eight in Cinema,
     * sixteen in Ambient/Focus. The same motif is developed inside that phrase, not replaced. */
    uint32_t vperiod = (cat == 1) ? 8u : is_amb ? 16u : 4u;
    uint32_t vblock = bar_count / vperiod;
    const int mid = (int)((seed >> 4) & 3u);   /* one identity per World, not a bank of loops */
    uint32_t vbank = is_amb ? 0u : (uint32_t)(mid & 3);   /* one contour shape per identity */
    static const uint8_t VAR_BASE[SIL_NCATS] = {45, 35, 55, 20, 75, 50, 20, 60};
    int eff_var = (int)VAR_BASE[cat] + (int)((seed >> 24) % 21u) - 10 +
                  ((int)sil.motif_var - 50);
    if (eff_var < 0) eff_var = 0;
    if (eff_var > 100) eff_var = 100;
    const int slot = step & 7;           /* metrical slot: strong/weak beats, gravity, articulation */
    /* True 2-bar Antecedent (Bar 1) -> Consequent (Bar 2) melodic phrasing!
     * Reset cleanly on Bar-1 Beat-1 (even bars) so odd bars continue the musical answer instead of repeating identically! */
    if (step == 0 && (bar_count & 1u) == 0u) motif_seq = 0;
    int mel_step = motif_seq;
    int mel_slot = mel_step & 7;
    motif_seq++;
    int ctoff[4];
    int off;
    sil_chord_offsets(sc, cd, ctoff);

    /* Rhythmic/melodic Worlds (!is_amb):
     * - Arpeggio (1) & Arp Algo (6) use the ChoralRoot-style Chord-Locked Arpeggiator
     * - Lyrical contours (Ostinato, Pendulum, Drift, Call-Response, Fifths) play singing
     *   chord-locked melodies that unfold naturally step-by-step over the active harmony!
     * Ambient (3) & Focus (6) keep their spacious contemplative contour engine. */
    if (!is_amb && (sil.contour == 1 || sil.contour == 6)) {
        static const uint8_t CAT_ARP[SIL_NCATS][4] = {
            {SIL_ARP_THUMB, SIL_ARP_PEND,     SIL_ARP_CONVERGE, SIL_ARP_UP},       /* 0: Lo-Fi */
            {SIL_ARP_PEND,  SIL_ARP_CONVERGE, SIL_ARP_CNVDIV,   SIL_ARP_UP},       /* 1: Cinema */
            {SIL_ARP_UP,    SIL_ARP_PEND,     SIL_ARP_CNVDIV,   SIL_ARP_CONVERGE}, /* 2: Games */
            {SIL_ARP_PEND,  SIL_ARP_UP,       SIL_ARP_CONVERGE, SIL_ARP_THUMB},    /* 3: Ambient (unused) */
            {SIL_ARP_UP,    SIL_ARP_PEND,     SIL_ARP_THUMB,    SIL_ARP_CONVERGE}, /* 4: Electro (smooth, no wild leaps) */
            {SIL_ARP_PEND,  SIL_ARP_THUMB,    SIL_ARP_CONVERGE, SIL_ARP_UP},       /* 5: World */
            {SIL_ARP_PEND,  SIL_ARP_UP,       SIL_ARP_CONVERGE, SIL_ARP_THUMB},    /* 6: Focus (unused) */
            {SIL_ARP_UP,    SIL_ARP_THUMB,    SIL_ARP_PEND,     SIL_ARP_CONVERGE}, /* 7: Groove */
        };
        uint8_t amode = (sil.contour == 6 && sil.arp_mode != SIL_ARP_OFF)
                            ? sil.arp_mode
                            : CAT_ARP[cat][(mid + (int)sil.contour) & 3];
        int is_mono = sil_is_mono_voice(sil.m_voice);
        int span = (cat == 0 || cat == 5 || is_mono) ? 1 : 2;
        if (sil.contour == 6) span = sil.arp_span < 1 ? 1 : (sil.arp_span > 2 ? 2 : sil.arp_span);
        int total = 4 * span;
        int astep = mel_step;
        if (phrase == 2) astep += 1; /* gentle Bar-3 climax lift */
        else if (vblock > 0 && eff_var >= 35 && (vblock & 1u)) astep += 1;
        int idx;
        switch (amode) {
        case SIL_ARP_DN:
            idx = (total - 1) - (astep % total);
            break;
        case SIL_ARP_CONVERGE: {
            int p = astep % total;
            idx = (p & 1) ? (total - 1 - (p >> 1)) : (p >> 1);
            break;
        }
        case SIL_ARP_DIVERGE: {
            int r = total - 1 - (astep % total);
            idx = (r & 1) ? (total - 1 - (r >> 1)) : (r >> 1);
            break;
        }
        case SIL_ARP_CNVDIV: {
            int cyc = total * 2, q = astep % cyc;
            int p = q < total ? q : (cyc - 1 - q);
            idx = (p & 1) ? (total - 1 - (p >> 1)) : (p >> 1);
            break;
        }
        case SIL_ARP_THUMB: {
            int cyc = total > 1 ? (total - 1) * 2 : 1, p = astep % cyc;
            idx = (p & 1) ? (1 + (p >> 1)) : 0;
            break;
        }
        case SIL_ARP_PEND: {
            int cyc = total > 1 ? (2 * total - 2) : 1, p = astep % cyc;
            idx = p < total ? p : (cyc - p);
            break;
        }
        default:
            idx = astep % total;
            break;
        }
        int oct_off = (idx / 4) * sc_n;
        off = cd + ctoff[idx & 3] + oct_off;
        if (phrase == 3 && slot >= 6) {
            /* Tender resolution onto the chord root at the end of Bar 4 */
            off = cd + (slot == 6 ? ctoff[1] : ctoff[0]);
        } else if (sil.mutated && slot != 0 && slot != 4) {
            int mslot = (int)((seed >> 12) & 7u);
            if (slot == mslot)
                off = cd + ctoff[((idx + 1) & 3)] + oct_off;
        }
    } else if (!is_amb) {
        /* Chord-Locked Singing Lead for rhythmic/melodic Worlds (Ostinato, Pendulum, Drift, Call-Resp, Fifths):
         * unfolds smoothly within a natural vocal range, locked to the active chord cd so every
         * chord change (i - VI - III - VII, ii - V - I - vi, etc.) sings with true voice-leading! */
        int rel;
        if (sil.contour == 0) { /* Ostinato */
            static const int8_t OST_S[4][8] = {
                {0, 2, 4, 2,  0, 2, 5, 4},
                {0, 4, 2, 4,  0, 4, 5, 4},
                {0, 2, 4, 4,  2, 4, 2, 0},
                {4, 2, 0, 2,  4, 5, 4, 2},
            };
            rel = OST_S[vbank & 3u][mel_slot];
        } else if (sil.contour == 2) { /* Pendulum */
            static const int8_t PND_S[4][8] = {
                {0, 1, 2, 4,  3, 2, 1, 0},
                {0, 2, 4, 5,  4, 2, 1, 0},
                {2, 4, 5, 4,  2, 1, 2, 0},
                {0, 2, 4, 3,  2, 1, 2, 0},
            };
            rel = PND_S[vbank & 3u][mel_slot];
        } else if (sil.contour == 5) { /* Fifths */
            static const int8_t F5_S[4][8] = {
                {0, 4, 5, 4,  2, 4, 7, 4},
                {0, 5, 4, 2,  4, 5, 4, 2},
                {0, 4, 7, 5,  4, 2, 4, 0},
                {0, 2, 4, 5,  4, 2, 1, 0},
            };
            rel = F5_S[vbank & 3u][mel_slot];
        } else { /* Drift (3) & Call-Response (4) */
            rel = MOTIFS_CAT[cat][mid][mel_slot];
            if (sil.contour == 4 && mel_slot >= 4 && phrase == 3) {
                static const int8_t ANS_S[4] = {4, 2, 1, 0};
                rel = ANS_S[mel_slot - 4];
            }
        }
        /* Chord-Union Anchor + Singing Variance:
         * - Strong beats (step 0, 4, 8, 12) ALWAYS lock to pure consonant chord tones (Root/3rd/5th/7th/Oct)
         *   so the Lead NEVER clashes with the Bass (ChoralRoot Union tightness!).
         * - Passing beats unfold expressively through the genre motif + A/A'/B/Cadence arcs for rich variance! */
        if (sc_n < 7) rel = sil_map_shape_deg(rel, sc);
        if ((step & 3) == 0) {
            /* Snap strong beats strictly onto the nearest consonant chord tone of the active Bass chord! */
            int best = ctoff[0], bd = 99;
            int cand[5] = {ctoff[0], ctoff[1], ctoff[2], ctoff[3], ctoff[0] + sc_n};
            int ncand = (step == 0) ? 3 : 5; /* Beat 1 stays rock-solid on Root / 3rd / 5th */
            int target = rel + ((phrase == 2) ? 2 : 0);
            for (int c = 0; c < ncand; c++) {
                int d = target - cand[c];
                if (d < 0) d = -d;
                if (d < bd) { bd = d; best = cand[c]; }
            }
            if (phrase == 3 && step == 0) best = ctoff[0]; /* Cadence Beat 1 resolves straight to Union Root */
            rel = best;
        } else {
            /* Passing beats: melodic expression + smooth Phrase B lift & Bar 4 resolution */
            if (phrase == 1 && mel_slot >= 6) rel += 1;
            else if (phrase == 2) rel = ctoff[(mel_slot + 1) & 3];
            else if (phrase == 3 && mel_slot >= 6) rel = (mel_slot == 6) ? ctoff[1] : ctoff[0];
            if (vblock > 0 && eff_var >= 35 && (vblock & 1u) && mel_slot == 3)
                rel = ctoff[2]; /* subtle 5th variation on alternate cycles */
            if (sil.mutated && slot != 0 && slot != 4) {
                int mslot = (int)((seed >> 12) & 7u);
                if (slot == mslot)
                    rel += ((seed >> 15) & 1u) ? 1 : -1;
            }
        }
        off = cd + rel;
    } else {
    switch (sil.contour) {
    case 0: { /* Ostinato: hypnotic 4-step Zimmer / Berlin figure, four rotations.
               * Electro is driven by its chord-tone arpeggio instead: the same engine the live ARP
               * uses, so the line follows the harmony note for note rather than two fixed notes. */
        if (cat == 4) {
            int span = sil.arp_span < 1 ? 1 : sil.arp_span > 3 ? 3 : sil.arp_span;
            int total = 4 * span;
            int idx = mel_step % total;
            if (vbank & 1u) idx = total - 1 - idx;
            off = ctoff[idx & 3] + (idx / 4) * sc_n;
        } else {
            static const int8_t OST[4][4] = {
                {0, 4, 2, 4}, {0, 2, 4, 2}, {0, 4, 5, 4}, {0, 3, 2, 4},
            };
            off = OST[vbank & 3u][mel_slot & 3];
            if (phrase == 2 && (mel_slot & 3) == 3) off += 2;
            if (phrase == 3 && (mel_slot & 3) == 3) off = 0;
        }
        break;
    }
    case 1: { /* Arpeggio: lush voice-led film-score broken chord, four shapes */
        static const int8_t ARP[4][8] = {
            {0, 2, 4, 6, 4, 2, 1, 0},
            {0, 4, 2, 6, 4, 2, 4, 0},
            {0, 2, 4, 2, 1, 4, 6, 4},
            {0, 4, 6, 4, 2, 4, 2, 0},
        };
        off = ARP[vbank & 3u][mel_slot];
        if (phrase == 2 && mel_slot == 3) off += 2;
        break;
    }
    case 2: { /* Pendulum: breathing minimalist wave (Richter / Ghibli), four tides */
        static const int8_t PND[4][8] = {
            {0, 1, 2, 4, 3, 2, 1, 0},
            {0, 2, 1, 4, 2, 3, 1, 0},
            {0, 1, 4, 2, 3, 4, 2, 0},
            {0, 2, 4, 3, 2, 1, 2, 0},
        };
        off = PND[vbank & 3u][mel_slot];
        if (phrase == 2) off += 2;
        break;
    }
    case 3: { /* Drift: full 8-step genre-curated motif (A - A' - B - A_cadence) */
        off = MOTIFS_CAT[cat][mid][mel_slot];
        if (phrase == 1 && mel_slot == 7) off += 1;
        else if (phrase == 2) off += 2;
        else if (phrase == 3 && mel_slot >= 6) off = (mel_slot == 6) ? (sil.prog == 5 ? -1 : 2) : 0;
        break;
    }
    case 4: { /* Call-Response: genre motif Call (0..3) -> calm stepwise Answer (4..7) */
        if (mel_slot < 4) {
            off = MOTIFS_CAT[cat][mid][mel_slot];
            if (phrase == 2) off += 2;
        } else {
            static const int8_t ANS[4] = {3, 2, 1, 0};
            off = (phrase == 3) ? ANS[mel_slot - 4] : MOTIFS_CAT[cat][mid][mel_slot];
        }
        break;
    }
    case 6: { /* Arp Algo: the ARP page's algorithm becomes the melodic contour.
               * Same chord tones, span and direction as the live arpeggiator, but phrased A/A'/B/A_cadence. */
        const int span = sil.arp_span < 1 ? 1 : sil.arp_span > 3 ? 3 : sil.arp_span;
        const int total = 4 * span;
        int idx;
        switch (sil.arp_mode) {
        case SIL_ARP_DN:
            idx = (total - 1) - (mel_step % total);
            break;
        case SIL_ARP_RANDOM: {
            uint32_t hr = (uint32_t)(mel_step * 2654435761u) ^ seed;
            hr ^= hr >> 15;
            hr *= 2246822519u;
            idx = (int)(hr % (uint32_t)total);
            break;
        }
        case SIL_ARP_CONVERGE: {
            int p = mel_step % total;
            idx = (p & 1) ? (total - 1 - (p >> 1)) : (p >> 1);
            break;
        }
        case SIL_ARP_DIVERGE: {
            int r = total - 1 - (mel_step % total);
            idx = (r & 1) ? (total - 1 - (r >> 1)) : (r >> 1);
            break;
        }
        case SIL_ARP_CNVDIV: {
            int cyc = total * 2, q = mel_step % cyc;
            int p = q < total ? q : (cyc - 1 - q);
            idx = (p & 1) ? (total - 1 - (p >> 1)) : (p >> 1);
            break;
        }
        case SIL_ARP_THUMB: {
            int cyc = total > 1 ? (total - 1) * 2 : 1, p = mel_step % cyc;
            idx = (p & 1) ? (1 + (p >> 1)) : 0;
            break;
        }
        case SIL_ARP_PEND: {
            int cyc = total > 1 ? (2 * total - 2) : 1, p = mel_step % cyc;
            idx = p < total ? p : (cyc - p);
            break;
        }
        default: /* Up, Chord, Off: rising chord tones */
            idx = mel_step % total;
            break;
        }
        off = cd + ctoff[idx & 3] + (idx / 4) * sc_n;
        if (phrase == 2) off += 2;
        else if (phrase == 3 && mel_slot >= 6) off = (mel_slot == 6) ? cd + 2 : cd;
        break;
    }
    default: { /* Fifths: heroic John Williams / Hans Zimmer open-fifths theme, four calls */
        static const int8_t F5[4][8] = {
            {0, 4, 5, 4, 2, 4, 7, 4},
            {0, 5, 4, 2, 4, 7, 4, 2},
            {0, 4, 7, 4, 5, 4, 2, 4},
            {0, 2, 4, 5, 4, 7, 4, 0},
        };
        off = F5[vbank & 3u][mel_slot];
        if (phrase == 1 && mel_slot == 6) off += 1;
        else if (phrase == 3 && mel_slot >= 6) off = (mel_slot == 6) ? 2 : 0;
        break;
    }
    }

    /* Read the shape in the real scale (a fifth stays a fifth on a pentatonic World). */
    if (sil.contour != 6)
        off = sil_map_shape_deg(off, sc);

    /* Musical step-level ornament when mutated (1 non-structural slot shifts +-1 degree) */
    if (sil.mutated && slot != 0 && slot != 4) {
        int mslot = (int)((seed >> 12) & 7u);
        if (slot == mslot)
            off += ((seed >> 15) & 1u) ? 1 : -1;
    }

    /* Theme development for Ambient/Focus: gentle sparse passing movement */
    if (vblock > 0 && eff_var >= 15) {
        int mode = (int)(vblock & 3u);
        if (mode == 1 && slot >= 4) off += 1;
        else if (mode == 3 && slot >= 6) off = cd;
    }
    } /* end Ambient/Focus branch */

    /* Stepwise melodic continuity on Ambient/Focus contours ONLY!
     * Rhythmic/melodic Worlds (cat != 3 && cat != 6) already generate pure consonant chord-tone
     * arpeggios; clamping them to <= 2 degrees would pull chord 5ths/octaves onto non-chord tones! */
    if (is_amb) {
        static int8_t last_mdeg = 0;
        if (step == 0) {
            last_mdeg = (int8_t)off;
        } else {
            int lim = (slot == 0 || slot == 4) ? 5 : 3;
            int diff = off - (int)last_mdeg;
            if (diff > lim) off = (int)last_mdeg + lim;
            else if (diff < -lim) off = (int)last_mdeg - lim;
            last_mdeg = (int8_t)off;
        }
    }

    /* Per-genre orchestral articulation & human phrasing profile (0 bytes RAM, Flash table):
     * {long_gate, short_gate, peak_gate, dyn_depth} — turns robotic equal steps into living phrasing! */
    static const float ART[SIL_NCATS][4] = {
        {1.35f, 0.62f, 1.40f, 0.24f}, /* 0: LO-FI   (tenuto chords + clipped J Dilla passing notes) */
        {1.55f, 0.58f, 1.75f, 0.34f}, /* 1: CINEMA  (soaring orchestral legato + wide symphonic dynamics) */
        {1.38f, 0.60f, 1.45f, 0.24f}, /* 2: GAMES   (cantabile singing peaks + crisp pickups) */
        {1.65f, 1.05f, 1.95f, 0.22f}, /* 3: AMBIENT (melting glass legato, cathedral sustain) */
        {1.32f, 0.72f, 1.40f, 0.24f}, /* 4: ELECTRO (singing synthwave sustain + crisp groove) */
        {1.35f, 0.60f, 1.42f, 0.28f}, /* 5: WORLD   (living folk 6/8 lilt) */
        {1.50f, 0.82f, 1.60f, 0.20f}, /* 6: FOCUS   (intimate felt-piano pedal & soft upper touch) */
        {1.28f, 0.65f, 1.35f, 0.28f}, /* 7: GROOVE  (punchy club / hip-hop / bass dynamics) */
    };
    const float *art = ART[cat];
    float vm = 1.0f, gm = 1.0f;
    int mlen = sil.tr[SIL_TR_MOTIF].len;
    int mdiv = sil.tr[SIL_TR_MOTIF].div;
    int is_weak = (mlen == 12) ? ((step % 3) != 0) : ((step & 1) != 0);
    /* Drum-Lead Pocket Lock: align Lead accent dynamics to the Kick (Beat 1/3) & Snare (Beat 2/4)
     * grid so the melody grooves tightly WITH the drums instead of floating independently! */
    int st_bar = (mlen == 16 && mdiv == 1) ? ((step & 7) * 2) : (step & 15);
    int on_kick  = (!is_amb && mlen == 16 && (st_bar == 0 || st_bar == 8));
    int on_snare = (!is_amb && mlen == 16 && (st_bar == 4 || st_bar == 12));
    if (step == 0 || on_kick) {
        vm *= (1.0f + art[3] * 0.65f);
        gm *= art[0];
    } else if (on_snare) {
        vm *= (1.0f + art[3] * 0.35f);
        gm *= (art[0] * 0.90f);
    } else if (off >= cd + 4) {
        vm *= (1.0f + art[3] * 0.35f);
        gm *= art[2];
    } else if (slot == 7) {
        vm *= (1.0f - art[3] * 0.25f);
        gm *= art[0] * 0.94f;
    } else if (is_weak) {
        /* Smooth connected passing/pickup note: gentle velocity dip propelling into next Kick/Snare */
        vm *= (1.0f - art[3] * 0.62f);
        gm *= (art[1] + 0.14f);
    } else {
        vm *= (1.0f - art[3] * 0.15f);
        gm *= 0.96f;
    }
    /* Subtle deterministic human finger micro-variation (+-6%, consistent bar after bar!) */
    {
        int hv = (int)((((uint32_t)(step + 3) * 19u) ^ (seed >> 8)) % 13u) - 6;
        vm *= (1.0f + (float)hv * 0.01f);
    }
    if (phrase == 2) vm *= 1.10f;      /* Bar 3 symphonic crescendo lift */
    else if (phrase == 3) { vm *= 0.90f; gm *= 1.12f; } /* Bar 4 tender legato cadence */
    *vel_io = fm_clampf(*vel_io * vm, 0.24f, 1.0f);
    *gate_io = fm_clampf(gm, 0.35f, 2.0f);

    /* Common-tone harmonic gravity, now measured in real pitch classes (root, third, fifth,
     * seventh) instead of "degree + 2 / + 4". The structural beats lean to a chord tone; the
     * move is always at most one degree, so the line keeps its own shape. */
    int deg = off;
    {
        int ctpc[3];                 /* root, third, fifth: the safe strong-beat frame */
        for (int k = 0; k < 3; k++)
            ctpc[k] = SIL_SC_INT[sc][(cd + ctoff[k]) % sc_n];
        /* Anchor only structural downbeat (Beat 1) and Bar-4 cadence so stepwise passing tones
         * (2nds, 4ths, 6ths) flow naturally instead of being flattened into robotic arpeggios! */
        int snap = (step == 0 || (phrase == 3 && slot == 7));
        if (snap) {
            int dmod = ((deg % sc_n) + sc_n) % sc_n;
            int pc = SIL_SC_INT[sc][dmod];
            int is_ct = 0;
            for (int k = 0; k < 3; k++)
                if (pc == ctpc[k]) { is_ct = 1; break; }
            if (!is_ct) {
                int up = (dmod + 1) % sc_n;
                int dn = (dmod + sc_n - 1) % sc_n;
                int pu = SIL_SC_INT[sc][up], pd = SIL_SC_INT[sc][dn];
                for (int k = 0; k < 3; k++)
                    if (pu == ctpc[k]) { deg += 1; is_ct = 1; break; }
                if (!is_ct)
                    for (int k = 0; k < 3; k++)
                        if (pd == ctpc[k]) { deg -= 1; break; }
            }
        }
    }
    /* Pure deterministic singing register: stay inside an octave around the bass root. */
    while (deg < -sc_n) deg += sc_n;
    while (deg > sc_n + 2) deg -= sc_n;
    return deg;
}

/* -------------------------------------------------------------------------
 * Sequencer Stepper & Harmonic Progression Clock
 * ------------------------------------------------------------------------- */
static void arp_fire(int idx, int first)
{
    if (sil.lay_mute & (1u << SIL_LAY_SYNTH))
        return;
    const int sc = sil.scale < SIL_NSCALES ? (int)sil.scale : 0;
    const int sc_n = SIL_SC_N[sc];
    const int cd = (int)sil.chord_deg % sc_n;
    int ctoff[4];
    sil_chord_offsets(sc, cd, ctoff);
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
        int d1, d2;
        if (v == 0) {                 /* Open: root + fifth, then third + seventh */
            d1 = pair ? ctoff[1] : ctoff[0];
            d2 = pair ? ctoff[3] : ctoff[2];
        } else if (v == 1) {          /* Triad: root + third, then fifth + third */
            d1 = pair ? ctoff[2] : ctoff[0];
            d2 = ctoff[1];
        } else if (v == 2) {          /* Seventh: root + third, then fifth + seventh */
            d1 = pair ? ctoff[2] : ctoff[0];
            d2 = pair ? ctoff[3] : ctoff[1];
        } else if (v == 3) {          /* Sus2: root + second, then fifth + second */
            int sus = sil_offset_for_interval(sc, cd, 2);
            d1 = pair ? ctoff[2] : ctoff[0];
            d2 = sus;
        } else {                      /* Octaves: root + octave, then third + octave */
            d1 = pair ? ctoff[2] : ctoff[0];
            d2 = pair ? ctoff[1] + sc_n : ctoff[0] + sc_n;
        }
        d1 += arp_base_lock;
        d2 += arp_base_lock;
        start_motif_note(sil_scale_note(arp_root_lock, sil.scale, d1), fm_minf(0.86f * acc, 1.0f));
        next_dec_mul = gate;
        start_motif_note(sil_scale_note(arp_root_lock, sil.scale, d2), fm_minf(0.70f * acc, 1.0f));
        next_dec_mul = 1.0f;
    } else {
        int oct = idx / 4;
        int deg = arp_base_lock + ctoff[idx & 3] + oct * arp_sc_lock;
        float vel = (idx == 0 ? 0.88f : 0.72f) * acc;
        start_motif_note(sil_scale_note(arp_root_lock, sil.scale, deg), fm_minf(vel, 1.0f));
        next_dec_mul = 1.0f;
    }
}

/* AUTO ARP: a quiet chord-tone accompaniment that fills the Motif's rests. It is not a second
 * lead: short notes, low velocity, one octave down on Lo-Fi/Cinema, and only where the Motif is
 * silent, so the theme keeps the foreground. Electro occasionally doubles it an octave up. */
static void auto_arp_fill(int st, int cat, float root_midi, uint32_t seed)
{
    static const uint8_t AP[SIL_NCATS] = {35, 30, 65, 0, 80, 45, 0, 50};
    if (!sil.auto_arp || cat < 0 || cat >= SIL_NCATS || AP[cat] == 0) return;
    uint32_t h = sil_hash32(seed ^ ((uint32_t)st * 0x9E3779B9u) ^
                            ((uint32_t)bar_count * 0x85EBCA6Bu) ^ 0xA53C9E1Du);
    if ((h % 100u) >= AP[cat]) return;

    int sc = sil.scale < SIL_NSCALES ? (int)sil.scale : 0;
    int sc_n = SIL_SC_N[sc];
    int cd = (int)sil.chord_deg % sc_n;
    int ctoff[4];
    sil_chord_offsets(sc, cd, ctoff);
    int idx = (st >> 1) & 3;
    if (cat == 1) {
        static const int8_t P[4] = {0, 1, 2, 1};
        idx = P[idx];
    } else if (cat == 0 || cat == 5) {
        static const int8_t T[4] = {0, 2, 1, 2};
        idx = T[idx];
    } else if (cat == 4 && (bar_count & 1u)) {
        idx = 3 - idx;                              /* Converge on alternate bars */
    }
    int oct = (cat == 0 || cat == 1) ? -1 : 0;
    int deg = cd + ctoff[idx] + oct * sc_n;
    int root = (int)(root_midi + 0.5f) + (int)sil.m_oct * 12;
    next_dec_mul = 0.55f;
    start_motif_note(sil_scale_note(root, sc, deg), 0.34f);
    next_dec_mul = 1.0f;
    if (cat == 4 && (h & 3u) == 0u) {               /* Electro: a soft octave answer */
        next_dec_mul = 0.50f;
        start_motif_note(sil_scale_note(root + 12, sc, deg + sc_n), 0.22f);
        next_dec_mul = 1.0f;
    }
}

static void sil_seq_advance(uint32_t k, float root_midi)
{
    if (sil_busy) return; /* main loop updating preset/dice/load: skip 1.4ms block safely */
    const int scat = sil_preset_cat(sil.preset_id);
    const int is_amb = sil_is_amb_world(scat, sil.preset_id);
    /* Drain live keyboard triggers (always active!) */
    while (sil_qr != sil_qw) {
        sil_ev_t ev = sil_q[sil_qr];
        sil_qr = (uint8_t)((sil_qr + 1u) & (SIL_Q_N - 1u));
        float vel = (float)ev.vel * (1.0f / 127.0f);
        if (ev.type == 0) {
            int root = (int)(root_midi + 0.5f) + (int)sil.m_oct * 12;
            int note = sil_scale_note(root, sil.scale, ev.deg);
            live_motif_s = 4.0f;
            ratch_rem[SIL_TR_MOTIF] = 0;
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
        /* The lead changes chord on the bar line; the bass must arrive with it. Ambient keeps the
         * long 550 ms orchestral glide, Cinema 320 ms, the fast styles 160 ms: no passing clash. */
        int hcat = sil_preset_cat(sil.preset_id);
        float glide = sil_is_amb_world(hcat, sil.preset_id) ? 0.55f : (hcat == 1 ? 0.32f : 0.16f);
        float rate = fm_minf((float)k / (glide * DR_SR), 1.0f);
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
    /* Subtle orchestral conductor rubato on Cinema (1), Ambient (3), Focus (6) when on internal clock:
     * breathes gently forward toward Bar-3 climax and eases tenderly into Bar-4 cadence! */
    if (sil.run && dr_ext_spb <= 100.0f) {
        int rcat = sil_preset_cat(sil.preset_id);
        float r_amt = (rcat == 1) ? 0.032f : (sil_is_amb_world(rcat, sil.preset_id) ? 0.042f : 0.0f);
        if (r_amt > 0.0f) {
            float cyc_ph = ((float)(sil.chord_idx & 3u) + bar_phase) * 0.25f;
            beats_per_blk *= (1.0f + r_amt * sil_sin1(cyc_ph));
        }
    }

    /* Dedicated Oscillator Arpeggiator & Permanent Chord Engine (runs even if EUCLID seq is stopped!) */
    static uint8_t prev_arp_active = 0;
    static uint8_t prev_mspd = 1;
    uint8_t arp_now = (sil.arp_mode != SIL_ARP_OFF && (sil.arp_held || sil.arp_latch)) ? 1u : 0u;
    uint8_t motif_resync = 0;
    if (arp_now) {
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
            } else if (sil.arp_mode == SIL_ARP_CONVERGE) {
                int p = arp_step % total;
                idx = (p & 1) ? (total - 1 - (p >> 1)) : (p >> 1);
            } else if (sil.arp_mode == SIL_ARP_DIVERGE) {
                int r = total - 1 - (arp_step % total);
                idx = (r & 1) ? (total - 1 - (r >> 1)) : (r >> 1);
            } else if (sil.arp_mode == SIL_ARP_CNVDIV) {
                int cyc = total * 2;
                int q = arp_step % cyc;
                int p = q < total ? q : (cyc - 1 - q);
                idx = (p & 1) ? (total - 1 - (p >> 1)) : (p >> 1);
            } else if (sil.arp_mode == SIL_ARP_THUMB) {
                int cyc = total > 1 ? (total - 1) * 2 : 1;
                int p = arp_step % cyc;
                idx = (p & 1) ? (1 + (p >> 1)) : 0;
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
                arp_step = (uint8_t)((arp_step + 1u) % 240u);
        }
    } else {
        if (prev_arp_active) {
            /* Returning from manual Arp -> Auto mode: restore clean default Synth presence (50),
             * end takeover immediately (no 2.5s dead air), and snap Motif phase back onto bar_phase! */
            live_motif_s = 0.0f;
            sil.mel_density = 50;
            motif_resync = 1;
        }
        arp_phase = 0.99f; /* trigger immediately on next key press / latch */
        arp_step = 0;
        arp_rep = 0;
        arp_rep_ph = 0.0f;
    }
    prev_arp_active = arp_now;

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
        sil_director_tick();

        /* Advance Harmonic Chord Progression & re-align Motif phrase to Beat 1 (zero drift!) */
        uint8_t cb = sil.chord_bars < 1 ? 1 : sil.chord_bars;
        if (sil.chord_ovr < 0 && (bar_count % cb) == 0u) {
            sil.chord_idx = (uint8_t)((sil.chord_idx + 1u) & 3u);
            /* Every style now follows the same four-chord phrase; the old Games 2-chord shortcut
             * made the bass stand still under an otherwise moving melody. */
            uint8_t cslot = sil.chord_idx;
            sil.chord_deg = (uint8_t)sil_map_prog_deg(SIL_PROGS[sil.prog < SIL_NPROGS ? sil.prog : 0][cslot], sil.scale);
            /* Only reset 4/4 bar-aligned Motifs (len 8 or 16) on 4/4 chord changes so 12-step 6/8 waltzes
             * never truncate mid-bar and desync from Kick/Snare! */
            if (sil.tr[0].len == 8 || sil.tr[0].len == 16) {
                sil.tr[0].step = 0;
                tr_phase[0] = 0.0f;
            }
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
    /* Director targets are offsets, smoothed at every block; the player's stored Mood/Density never move. */
    dir_e_s += ((float)dir_t_energy - dir_e_s) * 0.04f;
    dir_m_s += ((float)dir_t_mel    - dir_m_s) * 0.04f;
    dir_d_s += ((float)dir_t_drum   - dir_d_s) * 0.04f;
    int dir_e = (int)(dir_e_s + (dir_e_s >= 0.0f ? 0.5f : -0.5f));
    int dir_m = (int)(dir_m_s + (dir_m_s >= 0.0f ? 0.5f : -0.5f));
    int dir_d = (int)(dir_d_s + (dir_d_s >= 0.0f ? 0.5f : -0.5f));
    int energy = (int)sil.mood + dir_e + (int)sil.dir_energy;
    if (energy < 5) energy = 5;
    if (energy > 100) energy = 100;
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
        int dir_muted = (i == SIL_TR_MOTIF) ? ((dir_mute | dir_rest) & DM_SYNTH) != 0
                      : ((dir_mute | dir_rest) & DM_DRUMS) != 0;
        int user_rec = (i == SIL_TR_MOTIF && sil.user_mode == 2);
        int live_mute = (i == SIL_TR_MOTIF && sil.user_mode == 0 && live_motif_s > 0.0f);
        int tr_muted = t->mute || lay_muted || dir_muted || user_rec || live_mute;
        uint8_t dv = t->div < SIL_NDIVS ? t->div : 0;
        float step_beats = SIL_DIV_BEATS[dv];
        /* Motif density, with the director's offset; the stored value is the player's, never overwritten. */
        int mden = (int)sil.mel_density + dir_m + (int)sil.dir_mel;
        if (mden < 0) mden = 0;
        if (mden > 100) mden = 100;
        if (i == SIL_TR_MOTIF) {
            uint8_t mspd = (mden >= 76) ? 2u : ((mden > 0 && mden <= 20) ? 0u : 1u);
            if (mspd == 2u) step_beats *= 0.5f;
            else if (mspd == 0u) step_beats *= 2.0f;
            if (mspd != prev_mspd || motif_resync) {
                /* Instant bar-locked phase resync when toggling 0.5x/1x/2x or returning from manual Arp:
                 * keeps doubled/halved synth notes locked to the millisecond onto the Drum grid! */
                int len0 = t->len < 1 ? 16 : (int)t->len;
                float spb = (step_beats > 0.05f) ? (4.0f / step_beats) : 16.0f;
                float exact = bar_phase * spb;
                int s_bar = (int)exact;
                tr_phase[SIL_TR_MOTIF] = exact - (float)s_bar;
                t->step = (uint8_t)(s_bar % len0);
                prev_mspd = mspd;
            }
        }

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

        /* Unified Swing Grid: apply 16th-note binary swing ONLY on 16th-note tracks (dv == 0) so
         * 8th-note Motifs (dv == 1) NEVER lag 30-50ms behind straight-8th 16th-note Drums!
         * 12-step 6/8 waltz/jigs keep their gentle ternary lilt. */
        float sw = (float)sil.swing * 0.008f; /* 0..0.40 */
        float cur_beats;
        if (t->len == 12) {
            cur_beats = step_beats * (((t->step % 3u) == 0u) ? (1.0f + sw * 0.25f) : (1.0f - sw * 0.125f));
        } else if (dv == 0) {
            cur_beats = step_beats * ((t->step & 1u) ? (1.0f - sw) : (1.0f + sw));
        } else {
            cur_beats = step_beats;
        }
        if (cur_beats < 0.05f) cur_beats = 0.05f;
        tr_phase[i] += beats_per_blk / cur_beats;
        if (tr_phase[i] >= 1.0f) {
            tr_phase[i] -= 1.0f;
            int len = t->len < 1 ? 1 : t->len;
            if (i == SIL_TR_MOTIF && (sil.user_mode == 1 || sil.user_mode == 2))
                len = sil.user_len < 1 ? 1 : (sil.user_len > SIL_USER_STEPS ? SIL_USER_STEPS : sil.user_len);
            int st = (int)t->step;
            if (st >= len) st = 0;
            /* a per-track, per-bar, per-step stream: this part's human choices never shift another part */
            uint32_t srng = sil_hash32(t->seed ^ ((uint32_t)st * 0x9E3779B9u) ^
                                       ((uint32_t)bar_count * 0x85EBCA6Bu) ^ ((uint32_t)i * 0xC2B2AE35u));

            if (!tr_muted && i == SIL_TR_MOTIF && sil.user_mode == 1) {
                int un = sil.user_note[st];
                if (un >= 0) {
                    int root = (int)(root_midi + 0.5f) + (int)sil.m_oct * 12;
                    float uv = (float)sil.user_vel[st] * (1.0f / 127.0f);
                    start_motif_note(sil_scale_note(root, sil.scale, un), uv);
                }
            } else if (!tr_muted) {
                /* Melody: live macro + director offset. Drums: HOME 2/3 edits the real Euclid hits, while the
                 * director may thin/thicken the performance around them (50 = the stored pattern as written). */
                int dens = (i == SIL_TR_MOTIF) ? mden : 50 + dir_d + (int)sil.dir_drum;
                if (dens < 0) dens = 0;
                if (dens > 100) dens = 100;
                int eff_hits = (int)t->hits;
                int ghost_amt = (int)t->ghost;
                if (dens <= 0) {
                    eff_hits = 0;
                    ghost_amt = 0;
                } else if (dens < 50) {
                    eff_hits = (eff_hits * dens + 12) / 50;
                    if (t->hits > 0 && dens >= 8 && eff_hits < 1) eff_hits = 1;
                    ghost_amt = (ghost_amt * dens) / 50;
                } else if (dens > 50) {
                    /* Fill all remaining Euclidean steps smoothly from 50 -> 78 so note count rises unmistakably! */
                    int extra = ((len - eff_hits) * (dens - 50)) / 28;
                    eff_hits += extra;
                    if (eff_hits > len) eff_hits = len;
                    ghost_amt += ((dens - 50) * (i == SIL_TR_MOTIF ? 70 : 45)) / 50;
                    if (ghost_amt > 95) ghost_amt = 95;
                }
                /* Keep the Motif's Euclidean rhythmic pocket rock-solid bar-to-bar so the lead hook
                 * settles naturally into the groove (melodic arc evolves via A/A'/B/Cadence + Evolve). */
                /* Bar-2 Downbeat Lock: on 2-bar rhythmic 8th-note Motifs (len=16, div=1), odd hit counts
                 * miss step 8 (Bar 2 Beat 1) and flip off-beat against the Kick/Snare; keep even >= 6! */
                if (i == SIL_TR_MOTIF && !is_amb && len == 16 && dv == 1 && (eff_hits & 1) && eff_hits >= 5 && eff_hits < len)
                    eff_hits++;
                /* Authentic Genre Drum Groove Bitmasks (used on signature beats when hits/rot stay at anchor & len=16;
                 * seamlessly yields to Euclidean sil_euclid_hit() the moment the player dials HITS/ROT or Mutates!) */
                int is_hit = 0;
                if (eff_hits > 0) {
                    uint16_t gm = 0u;
                    if (i >= SIL_TR_KICK && i <= SIL_TR_HAT && len == 16 && dens == 50 &&
                        t->hits == t->anc_hits && t->rot == t->anc_rot) {
                        uint8_t pid = sil.preset_id;
                        if (pid == 64) { /* Boom-Bap: authentic J Dilla syncopated kick (0, 7, 10) + backbeat snare */
                            gm = (i == SIL_TR_KICK) ? 0x0481u : (i == SIL_TR_SNARE ? 0x1010u : 0x5555u);
                        } else if (pid == 68) { /* Liquid DnB: iconic Amen/Two-Step break (Kick 0,10; Snare 4,12; rolling hats) */
                            gm = (i == SIL_TR_KICK) ? 0x0401u : (i == SIL_TR_SNARE ? 0x1010u : 0x7777u);
                        } else if (pid == 69) { /* UK Garage: authentic skippy 2-step (Kick 0,10; Snare 4,12; shuffled hats) */
                            gm = (i == SIL_TR_KICK) ? 0x0401u : (i == SIL_TR_SNARE ? 0x1010u : 0x6464u);
                        } else if (pid == 65) { /* Dark Trap: half-time 808 (Kick 0,6,10; Clap on Beat 3=8; rolling hats) */
                            gm = (i == SIL_TR_KICK) ? 0x0441u : (i == SIL_TR_SNARE ? 0x0100u : 0x7F55u);
                        } else if (pid == 66) { /* Dubstep: heavy half-time (Kick 0,10; Snare Beat 3=8; offbeat hats) */
                            gm = (i == SIL_TR_KICK) ? 0x0401u : (i == SIL_TR_SNARE ? 0x0100u : 0x4444u);
                        } else if (pid == 45) { /* Mid Dub: authentic Reggae One-Drop (Beat 1 EMPTY, Kick+Rim on 4,12!) */
                            gm = (i == SIL_TR_KICK) ? 0x1010u : (i == SIL_TR_SNARE ? 0x1010u : 0x4444u);
                        } else if (pid == 51) { /* Bossa LoFi: authentic Surdo + Bossa Clave Rimshot (0,3,6,10,12)! */
                            gm = (i == SIL_TR_KICK) ? 0x9999u : (i == SIL_TR_SNARE ? 0x1449u : 0x5555u);
                        } else if (scat == 0 || pid == 38) { /* Lo-Fi / Trip-Hop: dusty Hip-Hop kick pocket (0,6,10) */
                            if (i == SIL_TR_KICK && t->hits == 3) gm = 0x0441u;
                        }
                    }
                    is_hit = gm ? (int)((gm >> (st & 15)) & 1u) : sil_euclid_hit(st, len, eff_hits, t->rot);
                    /* Lock rhythmic Lead downbeats (Bar 1 st=0, and Bar 2 st=8 on 8th-note lines) squarely onto Kick+Bass! */
                    if (i == SIL_TR_MOTIF && !is_amb && len == 16 && eff_hits >= 3) {
                        if (st == 0 || (dv == 1 && eff_hits >= 5 && st == 8)) is_hit = 1;
                    }
                    /* Musical Bar-4 / Bar-8 Turnaround Drum Fills on non-Ambient rhythmic Worlds (last beat st=13..15) */
                    if (!is_hit && !is_amb && len == 16 && dv == 0 && (bar_count & 3u) == 3u && st >= 13 && dens >= 40) {
                        if (i == SIL_TR_SNARE && (st == 14 || st == 15) && (bar_count & 7u) == 7u) is_hit = 1;
                        else if (i == SIL_TR_PERC && (st == 13 || st == 15)) is_hit = 1;
                    }
                }
                int is_ghost = 0;
                if (!is_hit && ghost_amt > 0 && dens > 0) {
                    if (i == SIL_TR_MOTIF) {
                        /* Only add deterministic passing notes when user explicitly pushes MEL·D > 50 */
                        uint32_t gh = ((uint32_t)(st + 1) * 73u) ^ t->seed;
                        if (dens > 50 && (int)(gh % 100u) < ghost_amt)
                            is_ghost = 1;
                    } else if ((int)(sil_rand(&srng) % 100u) < ghost_amt) {
                        is_ghost = 1;
                    }
                }
                if (is_hit || is_ghost) {
                    int pr = is_ghost ? 100 : (int)t->prob;
                    if (!is_ghost) {
                        if (i == SIL_TR_KICK || i == SIL_TR_SNARE) {
                            if (energy < 12) pr = 0;
                            else pr = pr * (energy + 42) / 100;
                        } else {
                            pr = pr * (energy + 55) / 105;
                        }
                        if (dens < 50)
                            pr = (pr * (28 + (dens * 72) / 50)) / 100;
                        if (pr > 100) pr = 100;
                    } else if (energy < 22 && (i == SIL_TR_KICK || i == SIL_TR_SNARE)) {
                        pr = 0;
                    }

                    int roll = (i == SIL_TR_MOTIF)
                                   ? (st == 0 ? 0 : ((st & 3) == 0 ? 15 : (int)((((uint32_t)st * 37u) ^ t->seed) % 85u) + 15))
                                   : (int)(sil_rand(&srng) % 100u);
                    if (roll < pr) {
                        float vel;
                        if (is_ghost) {
                            vel = 0.32f + 0.16f * sil_randf(&srng);
                        } else {
                            vel = (0.46f + 0.30f * (float)energy * 0.01f) + 0.18f * sil_randf(&srng);
                            /* Accent on strong beats: true 3/4 & 6/8 waltz lilt on 12-step patterns, 4/4 otherwise! */
                            int strong_b = (len == 12) ? ((st % 3) == 0) : ((st & 3) == 0);
                            if (strong_b && t->accent > 0) {
                                float ab = (float)t->accent * 0.0045f * (st == 0 ? 1.0f : 0.65f);
                                vel += ab;
                            } else if (i == SIL_TR_HAT && !strong_b) {
                                /* Natural human "T-t-T-t" hi-hat groove breathing (softer off-beats!) */
                                vel *= 0.62f;
                            }
                        }
                        if (vel > 1.0f) vel = 1.0f;

                        int deg;
                        if (i == SIL_TR_MOTIF) {
                            float mgate = 1.0f;
                            deg = pick_motif_degree(st, t->seed, &vel, &mgate);
                            int root = (int)(root_midi + 0.5f) + (int)sil.m_oct * 12;
                            int mnote = sil_scale_note(root, sil.scale, deg);
                            /* Orchestral register separation: on rhythmic/melodic Worlds where the dedicated
                             * Bass (C2..C3) & Drones (D3..A3) hold the low-mid, keep the Lead singing cleanly
                             * above A3 (MIDI 57+) unless Sub Bass is explicitly chosen! */
                            if (sil.m_voice == SIL_V_WOBBLE && sil.m_oct <= -1) {
                                /* Keep default Dubstep / Bass House Wobble in deep sub/bass register (A1..C3),
                                 * while still obeying the user if they raise OCT+ (sil.m_oct >= 0)! */
                                while (mnote > 48) mnote -= 12;
                                while (mnote < 33) mnote += 12;
                            } else if (!is_amb && !sil_is_mono_voice(sil.m_voice) && sil.m_oct == 0) {
                                while (mnote < 57) mnote += 12;
                                while (mnote > 84) mnote -= 12;
                            }
                            next_dec_mul = mgate;
                            start_motif_note(mnote, vel);
                            next_dec_mul = 1.0f;
                        } else {
                            deg = (int)((sil_rand(&srng) ^ t->seed) % 7u);
                            start_perc_hit(i, deg, vel);
                        }

                        /* Ratchet roll check on main hits */
                        if (is_hit && t->ratchet > 0 && (int)(sil_rand(&srng) % 100u) < (int)t->ratchet) {
                            ratch_rem[i] = (sil_rand(&srng) & 1u) ? 2 : 1; /* 2x or 3x roll */
                            ratch_ph[i] = 0.0f;
                            ratch_deg[i] = (int8_t)deg;
                        }
                    }
                }
                /* AUTO ARP fills long Motif rests only on sparse phrases (<= 4 hits) so it never steals
                 * voices from an active arpeggiated melody! */
                if (!is_hit && !is_ghost && i == SIL_TR_MOTIF && sil.user_mode == 0 &&
                    eff_hits <= 4 && mden >= 10 && !is_amb)
                    auto_arp_fill(st, scat, root_midi, t->seed);
            }
            /* Dedicated Independent Bassline Stem (SIL_LAY_BASS): follows Kick grid & 6 genre grooves even when
             * Drums or Synth are muted (enables Solo Syn+Bas, Solo Drm+Bas, and Solo Bass in HOME 2/3 Layers!). */
            if (i == SIL_TR_KICK && !is_amb && !sil_motif_is_bass_now() && sil.b_level > 0 && sil.user_mode == 0 &&
                !(sil.lay_mute & (1u << SIL_LAY_BASS))) {
                int b_root = (int)(root_midi + 0.5f) - 12;
                int cd = (int)sil.chord_deg;
                int kh = 0;
                if (t->hits > 0) {
                    uint16_t gm = 0u;
                    if (len == 16 && t->hits == t->anc_hits && t->rot == t->anc_rot) {
                        uint8_t pid = sil.preset_id;
                        if (pid == 64) gm = 0x0481u;
                        else if (pid == 68 || pid == 69 || pid == 66) gm = 0x0401u;
                        else if (pid == 65) gm = 0x0441u;
                        else if (pid == 45) gm = 0x1010u;
                        else if (pid == 51) gm = 0x9999u;
                        else if ((scat == 0 || pid == 38) && t->hits == 3) gm = 0x0441u;
                    }
                    kh = gm ? (int)((gm >> (st & 15)) & 1u) : sil_euclid_hit(st, len, (int)t->hits, t->rot);
                }
                int drums_silenced = t->mute || ((sil.lay_mute & (1u << SIL_LAY_DRUMS)) != 0) ||
                                     (((dir_mute | dir_rest) & DM_DRUMS) != 0);
                if (drums_silenced && st == 0 && !kh) kh = 1; /* keep root anchor on Beat 1 during drum breaks */
                if (kh && sil.preset_id != 45) {
                    float b_dec = (scat == 1) ? 1.50f : (scat == 0 || scat == 5 ? 0.62f : 0.36f);
                    int b_deg = cd;
                    if (sil.preset_id == 51 && st >= 8) b_deg += 4; /* Bossa Root -> 5th alternation! */
                    start_bass_note(sil_scale_note(b_root, sil.scale, b_deg),
                                    st == 0 ? 0.84f : 0.72f, b_dec);
                } else if (!kh && len == 16) {
                    if (scat == 4 && (st & 1) == 0) {
                        int oct_b = ((st & 2) != 0) ? b_root + 12 : b_root;
                        start_bass_note(sil_scale_note(oct_b, sil.scale, cd), 0.56f, 0.20f);
                    } else if (scat == 0 && (st == 8 || st == 12)) {
                        int wdeg = (st == 8) ? (cd + 2) : (cd + 4);
                        start_bass_note(sil_scale_note(b_root, sil.scale, wdeg), 0.62f, 0.44f);
                    } else if (sil.preset_id == 45 && (st == 4 || st == 7 || st == 10 || st == 14)) {
                        int ddeg = (st == 10) ? (cd + 4) : (st == 14 ? (cd + 6) : cd);
                        start_bass_note(sil_scale_note(b_root, sil.scale, ddeg), 0.76f, 0.42f);
                    } else if (scat == 7 && (st == 3 || st == 6 || st == 14)) {
                        int o_root = (st == 14) ? (b_root + 12) : b_root;
                        start_bass_note(sil_scale_note(o_root, sil.scale, cd), 0.60f, 0.24f);
                    } else if (scat == 2 && (st == 6 || st == 14)) {
                        start_bass_note(sil_scale_note(b_root + 12, sil.scale, cd), 0.54f, 0.22f);
                    }
                } else if (!kh && scat == 2 && len == 12 && (st == 3 || st == 9)) {
                    start_bass_note(sil_scale_note(b_root + 12, sil.scale, cd), 0.54f, 0.22f);
                }
            }
            t->step = (uint8_t)((st + 1) % len);
            if (i == SIL_TR_MOTIF)
                user_play_step = t->step; /* decoupled from sil.user_step edit cursor! */
        }
    }
}

/* -------------------------------------------------------------------------
 * Audio Render (called per block from dr_render)
 * ------------------------------------------------------------------------- */
int sil_is_active(void)
{
    if (sil.run) return 1; /* keep Harmonic Lock, solo Bass Line & Master Pump clock alive whenever running! */
    if (sil.arp_mode != SIL_ARP_OFF && (sil.arp_held || sil.arp_latch) && sil.m_level > 0) return 1;
    if (sil_qr != sil_qw) return 1;
    for (int i = 0; i < SIL_MV; i++) if (mvoice[i].active) return 1;
    if (bvoice.active) return 1;
    for (int i = 0; i < 4; i++) if (pvoice[i].active) return 1;
    return 0;
}

typedef struct {
    float m_lvl, p_lvl, b_lvl, m_send, p_send, m_dry, p_dry;
    float m_dec_c, m_fdec_c, m_tone_f, p_tone_f;
    float k_pdec;
    float p_elvl[4], p_edec_c[4];
    float s_fc, h_fc, h_q;
    uint32_t h_inc[6]; /* 6-oscillator bronze cymbal phase increments (integer, tuned live by p_tune[2]) */
    float a3_gc, a3_drv, a3_r[3], a3_m[3];
    uint8_t a3_w[3];
    float mv_fcoef[SIL_MV], mv_q[SIL_MV], mv_dec_c[SIL_MV];
    float wob_inc;   /* tempo-synced 8th-note LFO increment for SIL_V_WOBBLE */
    float stab_3rd;  /* chord-aware 3rd ratio for HouseStb: 1.2599 (Maj) or 1.1892 (Min) */
    uint8_t lfx_dub; /* DubWash Punch-In (TOP 8) send flood */
} sil_blk_p_t;

/* Live FX filter, decimator & free-running beat phase state */
static float lfx_lpl = 0.0f, lfx_bpl = 0.0f, lfx_lpr = 0.0f, lfx_bpr = 0.0f;
static float lfx_hl = 0.0f, lfx_hr = 0.0f, lfx_env = 1.0f, lfx_free_ph = 0.0f, lfx_fm_xf = 1.0f;
static float wob_lfo_ph = 0.0f;
static uint8_t lfx_cnt = 0, lfx_prev_fmode = 0;

static inline float sil_osc_wave(float ph, uint8_t w)
{
    switch (w) {
    case 1: return 4.0f * fm_fabsf(ph - 0.5f) - 1.0f;
    case 2: return ph < 0.5f ? 0.85f : -0.85f;
    case 3: return ph < 0.25f ? 1.12f : -0.373f; /* zero-mean 25% pulse (eliminates DC offset!) */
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
        wob_lfo_ph += bp->wob_inc;
        if (wob_lfo_ph >= 1.0f) wob_lfo_ph -= 1.0f;

        if (bp->m_lvl > 0.0001f) {
            /* Per-voice RMS gain normalization table (keeps all 24 voices within +-1.5 dB!) */
            static const float VOICE_GAIN[SIL_NVOICES] = {
                1.05f, 1.08f, 0.84f, 0.86f, 1.02f, 1.04f, 1.08f, 0.88f,
                1.12f, 0.88f, 1.00f, 1.38f, 0.90f, 1.04f, 1.36f, 1.06f,
                1.28f, 0.78f, 1.10f, 1.45f, 1.26f, 1.12f, 0.96f, 1.48f
            };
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
                if (v->voice != SIL_V_ANALOG3 && v->voice != SIL_V_REESE) {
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
                    v->ph2 += dp * 1.0025f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    sig = 0.5f * ((2.0f * v->ph1 - 1.0f) + (2.0f * v->ph2 - 1.0f));
                    break;
                }
                case SIL_V_CHIP: {
                    v->ph2 += dp * 0.5f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float sq = (v->ph1 < 0.25f) ? 1.08f : -0.36f; /* zero-mean 25% pulse */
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
                    v->ph2 += dp * 0.9985f;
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
                case SIL_V_KALIMBA: {
                    /* Warm wooden thumb-piano: pure fundamental + fast decaying 2.92x metallic tine overtone */
                    v->ph2 += dp * 2.92f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float body = sil_sin1(v->ph1);
                    float tine = sil_sin1(v->ph2) * v->fenv * v->fenv * 0.34f;
                    sig = sil_tanh_fast((body * 0.85f + tine) * 1.18f);
                    break;
                }
                case SIL_V_CELLO: {
                    /* Expressive solo cinematic cello: warm asymmetric bow harmonic + true ~+-12 cent 5.2 Hz vibrato */
                    v->ph3 += 5.2f * (1.0f / DR_SR);
                    if (v->ph3 >= 1.0f) v->ph3 -= 1.0f;
                    float fm = 1.0f + 0.007f * sil_sin1(v->ph3) * v->atk;
                    v->ph1 += dp * (fm - 1.0f);
                    if (v->ph1 >= 1.0f) v->ph1 -= 1.0f;
                    else if (v->ph1 < 0.0f) v->ph1 += 1.0f;
                    v->ph2 += dp * 0.5f * fm;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float saw = 2.0f * v->ph1 - 1.0f;
                    float tri = 4.0f * fm_fabsf(v->ph2 - 0.5f) - 1.0f;
                    sig = sil_tanh_fast((0.62f * saw + 0.42f * tri) * 1.12f);
                    break;
                }
                case SIL_V_BRASS: {
                    /* Lush Vangelis / CS-80 analog brass swell: slightly detuned dual-saw + warm body */
                    v->ph2 += dp * 1.0035f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float s1 = 2.0f * v->ph1 - 1.0f;
                    float s2 = 2.0f * v->ph2 - 1.0f;
                    sig = sil_tanh_fast((0.52f * s1 + 0.48f * s2) * (0.95f + 0.45f * v->fenv));
                    break;
                }
                case SIL_V_WOBBLE: {
                    /* Bar-locked Dubstep / Bass House wobble: deep warm sub + growling low-mid saw into 24dB Ladder */
                    v->ph2 += dp * 0.5f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float saw = 2.0f * v->ph1 - 1.0f;
                    float sub = sil_sin1(v->ph2);
                    sig = sil_tanh_fast((0.46f * saw + 0.72f * sub) * 1.48f);
                    break;
                }
                case SIL_V_FMBASS: {
                    /* Punchy DX7 LatelyBass / Funk / Hip-Hop 2-op percussive FM bass */
                    v->ph2 += dp * 2.0f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float idx = (0.35f + 1.85f * v->fenv * v->fenv) * bp->m_tone_f;
                    float mod = sil_sin1(v->ph2) * idx;
                    sig = sil_tanh_fast(sil_sin1(v->ph1 + mod) * 1.38f);
                    break;
                }
                case SIL_V_CHOIR: {
                    /* Ethereal formant choir / vocal pad with gentle 4.8 Hz vibrato */
                    v->ph3 += 4.8f * (1.0f / DR_SR);
                    if (v->ph3 >= 1.0f) v->ph3 -= 1.0f;
                    float vib = 1.0f + 0.0045f * sil_sin1(v->ph3) * v->atk;
                    v->ph1 += dp * (vib - 1.0f);
                    if (v->ph1 >= 1.0f) v->ph1 -= 1.0f;
                    else if (v->ph1 < 0.0f) v->ph1 += 1.0f;
                    v->ph2 += dp * 2.002f * vib;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float f1 = sil_sin1(v->ph1);
                    float f2 = sil_sin1(v->ph2) * 0.48f;
                    float f3 = sil_sin1(v->ph1 * 3.0f) * (0.28f * bp->m_tone_f);
                    sig = sil_tanh_fast((f1 + f2 + f3) * 0.92f);
                    break;
                }
                case SIL_V_ACID: {
                    /* Squelchy TB-303 Acid saw + zero-mean pulse blend (24dB Ladder sweep below) */
                    float saw = 2.0f * v->ph1 - 1.0f;
                    float pls = (v->ph1 < 0.35f) ? 1.04f : -0.56f;
                    sig = sil_tanh_fast((0.68f * saw + 0.32f * pls) * 1.55f);
                    break;
                }
                case SIL_V_REESE: {
                    /* Massive detuned DnB / Neuro / Cyber Reese bass: dual detuned saw + true -1 oct zero-DC sine sub! */
                    v->ph1 += dp * 0.5f;
                    if (v->ph1 >= 1.0f) v->ph1 -= 1.0f;
                    v->ph2 += dp * 1.0085f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    v->ph3 += dp * 0.9915f;
                    if (v->ph3 >= 1.0f) v->ph3 -= 1.0f;
                    float s1 = 2.0f * v->ph2 - 1.0f;
                    float s2 = 2.0f * v->ph3 - 1.0f;
                    float sub = sil_sin1(v->ph1);
                    sig = sil_tanh_fast((0.46f * s1 + 0.46f * s2 + 0.54f * sub) * 1.42f);
                    break;
                }
                case SIL_V_SITAR: {
                    /* Oriental plucked string with shimmering sympathetic jawari harmonic buzz */
                    v->ph2 += dp * 2.004f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    float base = sil_sin1(v->ph1);
                    float buzz = (2.0f * v->ph2 - 1.0f) * (0.38f + 0.42f * v->fenv);
                    float ring = sil_sin1(v->ph1 * 4.0f) * 0.20f * v->fenv;
                    sig = sil_tanh_fast((0.65f * base + buzz + ring) * 1.15f);
                    break;
                }
                case SIL_V_WURLI: {
                    /* Classic Wurlitzer electric piano with warm 5.4 Hz amplitude tremolo */
                    v->ph2 += dp * 2.0f;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    v->ph3 += 5.4f * (1.0f / DR_SR);
                    if (v->ph3 >= 1.0f) v->ph3 -= 1.0f;
                    float trem = 0.78f + 0.22f * sil_sin1(v->ph3);
                    float reed = sil_sin1(v->ph1) + 0.34f * sil_sin1(v->ph2) * v->fenv + 0.16f * sil_sin1(v->ph1 * 3.0f) * v->fenv * v->fenv;
                    sig = sil_tanh_fast(reed * 1.28f) * trem;
                    break;
                }
                case SIL_V_STAB: {
                    /* Iconic 90s House / UKG chord stab (Root + chord-aware Maj/Min 3rd + 5th) through 24dB Ladder! */
                    v->ph2 += dp * bp->stab_3rd;
                    if (v->ph2 >= 1.0f) v->ph2 -= 1.0f;
                    v->ph3 += dp * 1.4983f;
                    if (v->ph3 >= 1.0f) v->ph3 -= 1.0f;
                    float c1 = 2.0f * v->ph1 - 1.0f;
                    float c2 = 2.0f * v->ph2 - 1.0f;
                    float c3 = 2.0f * v->ph3 - 1.0f;
                    sig = sil_tanh_fast((c1 + c2 + c3) * 0.56f);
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

                float atk_rate = (v->voice == SIL_V_GLASS || v->voice == SIL_V_BOWED || v->voice == SIL_V_ORGAN ||
                                  v->voice == SIL_V_CELLO)
                                     ? (1.0f / (0.14f * DR_SR))
                                     : (v->voice == SIL_V_BRASS ? (1.0f / (0.085f * DR_SR)) : (1.0f / (0.005f * DR_SR)));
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
                if (v->voice == SIL_V_ANALOG3 || v->voice == SIL_V_WOBBLE || v->voice == SIL_V_ACID ||
                    v->voice == SIL_V_REESE || v->voice == SIL_V_STAB) {
                    /* 24 dB/oct 4-pole Moog Ladder Filter (rock-solid stability, warm fat punch, ZERO screech!) */
                    float g, res;
                    if (v->voice == SIL_V_WOBBLE) {
                        /* Sample-accurate tempo-synced 8th-note wobble LFO (works even when !sil.run!) */
                        float wob_s = 0.5f - 0.5f * sil_sin1(wob_lfo_ph + 0.25f);
                        g = fm_clampf(0.022f + wob_s * wob_s * 0.18f * bp->m_tone_f, 0.020f, 0.26f);
                        res = 1.25f;
                    } else if (v->voice == SIL_V_ACID) {
                        /* Warm squelchy 303 inside rock-solid Euler Ladder stability region (zero screech!) */
                        g = fm_clampf(0.035f + v->fenv * v->fenv * 0.28f * bp->m_tone_f, 0.028f, 0.35f);
                        res = 1.65f;
                    } else if (v->voice == SIL_V_REESE) {
                        g = fm_clampf(0.045f + 0.18f * bp->m_tone_f * (0.45f + 0.55f * v->fenv), 0.035f, 0.30f);
                        res = 1.05f;
                    } else if (v->voice == SIL_V_STAB) {
                        g = fm_clampf(0.050f + v->fenv * v->fenv * 0.26f * bp->m_tone_f, 0.038f, 0.34f);
                        res = 0.95f;
                    } else {
                        g = bp->mv_fcoef[vi];
                        res = bp->mv_q[vi];
                    }
                    float u = sil_tanh_fast(sig - res * v->l4);
                    v->l1 += g * (u - v->l1);
                    v->l2 += g * (v->l1 - v->l2);
                    v->l3 += g * (v->l2 - v->l3);
                    v->l4 += g * (v->l3 - v->l4);
                    /* Passband resonance makeup prevents quiet resonant Ladder voices! */
                    filt_out = fm_clampf(v->l4 * (1.15f + 0.45f * res), -1.4f, 1.4f);
                } else {
                    float fcoef = bp->mv_fcoef[vi];
                    float hp = sig - v->lp - bp->mv_q[vi] * v->bp;
                    v->bp = fm_clampf(v->bp + fcoef * hp, -1.8f, 1.8f);
                    v->lp = fm_clampf(v->lp + fcoef * v->bp, -1.8f, 1.8f);
                    filt_out = v->lp;
                }

                float vgain = v->voice < SIL_NVOICES ? VOICE_GAIN[v->voice] : 1.0f;
                float out_v = filt_out * vgain * v->atk * v->env * v->vel * bp->m_lvl;
                float pan = vi ? 0.60f : 0.40f;
                ml += out_v * (1.0f - pan);
                mr += out_v * pan;
            }
        }

        if (bp->p_lvl > 0.0001f) {
            /* --- 0: KICK (8 genuinely distinct kit voices + per-element tune/decay/level) --- */
            if (pvoice[0].active) {
                sil_pvoice_t *p = &pvoice[0];
                if (p->atk < 1.0f) { p->atk += patk_r; if (p->atk > 1.0f) p->atk = 1.0f; }
                float penv_s = (p->kit == SIL_KIT_CINE) ? p->penv : (p->penv * p->penv);
                float f = p->freq_end + (p->freq - p->freq_end) * penv_s;
                p->ph += f * (1.0f / DR_SR);
                if (p->ph >= 1.0f) p->ph -= 1.0f;
                float body, click, drv;
                if (p->kit == SIL_KIT_CHIP) {
                    /* 8-bit NES 4-bit quantized triangle sweep */
                    float tri = 4.0f * fm_fabsf(p->ph - 0.5f) - 1.0f;
                    body = (float)(int)(tri * 7.0f) * (1.0f / 7.0f);
                    click = 0.0f;
                    drv = 1.25f;
                } else if (p->kit == SIL_KIT_808 || p->kit == SIL_KIT_TRAP) {
                    /* Booming TR-808 / Trap sub-kick: deep warm analog saturation + sharp initial transient */
                    body = sil_sin1(p->ph);
                    click = sil_sin1(p->ph * 3.0f) * p->penv * p->penv * 0.30f;
                    drv = (p->kit == SIL_KIT_TRAP) ? 2.20f : 1.65f;
                } else if (p->kit == SIL_KIT_909) {
                    /* Punchy TR-909 club kick: tight click attack + aggressive mid-low punch */
                    body = sil_sin1(p->ph);
                    click = (sil_noisef(&sil_rng_s) * 0.38f + sil_sin1(p->ph * 4.0f) * 0.32f) * p->penv * p->penv * p->penv;
                    drv = 2.15f;
                } else if (p->kit == SIL_KIT_DNB) {
                    /* Tight dry Dubstep/DnB kick: fast pitch drop + crisp transient cut */
                    body = sil_sin1(p->ph);
                    click = sil_noisef(&sil_rng_s) * p->penv * p->penv * p->penv * 0.42f;
                    drv = 1.95f;
                } else if (p->kit == SIL_KIT_CINE) {
                    /* Deep orchestral Zimmer boom: felt mallet thud + massive clean sub */
                    body = sil_sin1(p->ph);
                    float nz = sil_noisef(&sil_rng_s);
                    p->lp += 0.14f * (nz - p->lp);
                    click = p->lp * p->penv * 0.42f * bp->p_tone_f;
                    drv = 1.25f;
                } else if (p->kit == SIL_KIT_MICRO) {
                    /* Tight dry wooden/glitch pulse kick */
                    body = sil_sin1(p->ph);
                    click = sil_noisef(&sil_rng_s) * p->penv * p->penv * p->penv * 0.35f * bp->p_tone_f;
                    drv = 1.15f;
                } else if (p->kit == SIL_KIT_DUB) {
                    /* Heavy saturated Dub Reggae bass-kick */
                    body = sil_sin1(p->ph) + 0.18f * sil_sin1(p->ph * 2.0f) * p->penv;
                    click = sil_noisef(&sil_rng_s) * p->penv * p->penv * 0.18f * bp->p_tone_f;
                    drv = 1.85f;
                } else if (p->kit == SIL_KIT_JAZZ) {
                    /* Clean, soft acoustic feather-kick (zero distortion) */
                    body = sil_sin1(p->ph);
                    click = sil_noisef(&sil_rng_s) * p->penv * p->penv * 0.12f * bp->p_tone_f;
                    drv = 0.95f;
                } else if (p->kit == SIL_KIT_LOFI) {
                    /* Warm dusty vinyl kick with gentle tape LP warmth */
                    body = sil_sin1(p->ph);
                    click = sil_noisef(&sil_rng_s) * p->penv * p->penv * 0.22f * bp->p_tone_f;
                    drv = 1.45f;
                    float raw = sil_tanh_fast((body + click) * drv);
                    p->lp += 0.32f * (raw - p->lp);
                    body = p->lp; click = 0.0f; drv = 1.0f;
                } else if (p->kit == SIL_KIT_ACOUST) {
                    /* Punchy studio acoustic Rock/Funk bass drum: beater click + natural warm shell */
                    body = sil_sin1(p->ph) + 0.14f * sil_sin1(p->ph * 2.0f) * p->penv;
                    click = sil_noisef(&sil_rng_s) * p->penv * p->penv * p->penv * 0.36f * bp->p_tone_f;
                    drv = 1.42f;
                } else if (p->kit == SIL_KIT_AFRO) {
                    /* Organic wooden Djembe bass tone: hollow woody resonance + soft hand-skin thump */
                    body = sil_sin1(p->ph) + 0.22f * sil_sin1(p->ph * 1.52f) * p->penv;
                    click = sil_noisef(&sil_rng_s) * p->penv * p->penv * 0.26f * bp->p_tone_f;
                    drv = 1.18f;
                } else {
                    /* OST Wood: round acoustic orchestral kick */
                    body = sil_sin1(p->ph);
                    click = sil_noisef(&sil_rng_s) * p->penv * p->penv * 0.24f * bp->p_tone_f;
                    drv = 1.20f;
                }
                float s = sil_tanh_fast((body + click) * drv) * p->atk * p->env * p->vel * bp->p_lvl * bp->p_elvl[0] * 1.05f;
                pl += s; pr += s;
                p->env *= bp->p_edec_c[0];
                p->penv *= (p->kit == SIL_KIT_CINE ? 0.9991f : bp->k_pdec);
                if (p->env < 0.0008f) p->active = 0;
            }
            /* --- 1: SNARE / RIM / BRUSH / CLAP (dual-mode drumhead body + tight wire snap, ZERO air-spray hiss!) --- */
            if (pvoice[1].active) {
                sil_pvoice_t *p = &pvoice[1];
                float satk = (p->kit == SIL_KIT_JAZZ) ? (1.0f / (0.005f * DR_SR)) : patk_r;
                if (p->atk < 1.0f) { p->atk += satk; if (p->atk > 1.0f) p->atk = 1.0f; }
                float sf = p->freq * (0.78f + 0.22f * p->penv);
                p->ph += sf * (1.0f / DR_SR);
                if (p->ph >= 1.0f) p->ph -= 1.0f;
                /* Second circular drumhead mode (1.58x acoustic, 1.68x 808/909/Trap, 2.42x Afro clave!) */
                float sf2 = (p->kit == SIL_KIT_808 || p->kit == SIL_KIT_909 || p->kit == SIL_KIT_TRAP) ? p->freq_end
                          : (p->kit == SIL_KIT_AFRO ? sf * 2.42f : (p->kit == SIL_KIT_DUB ? sf * 2.14f : sf * 1.58f));
                p->ph2 += sf2 * (1.0f / DR_SR);
                if (p->ph2 >= 1.0f) p->ph2 -= 1.0f;
                float nz = sil_noisef(&sil_rng_s);
                /* 12dB/oct SVF snare wire shaper + tight wire envelope (p->penv prevents air-spray tail!) */
                float shp = nz - p->lp - 0.90f * p->bp;
                p->bp = fm_clampf(p->bp + bp->s_fc * shp, -2.0f, 2.0f);
                p->lp = fm_clampf(p->lp + bp->s_fc * p->bp, -2.0f, 2.0f);
                float shell = (0.74f * sil_sin1(p->ph) + 0.26f * sil_sin1(p->ph2)) * p->env;
                float wire  = p->bp * (0.35f * p->env + 0.65f * p->penv) * p->env;
                float sig;
                if (p->kit == SIL_KIT_JAZZ) {
                    /* Acoustic jazz brush tap: warm wood shell + soft short brushed wire (no spray hiss!) */
                    sig = 0.56f * shell + 0.44f * wire;
                } else if (p->kit == SIL_KIT_808) {
                    /* Classic TR-808 dual-body + crisp 3-burst clap-snare */
                    float clap = (p->penv > 0.78f || (p->penv > 0.50f && p->penv < 0.64f) || (p->penv > 0.26f && p->penv < 0.38f)) ? 1.30f : 0.68f;
                    sig = 0.58f * shell + 0.52f * wire * clap;
                } else if (p->kit == SIL_KIT_909) {
                    /* Iconic TR-909 club snare/clap: snappy dual-tone body + bright punchy wire crack */
                    sig = 0.52f * sil_tanh_fast(shell * 1.45f) + 0.64f * wire;
                } else if (p->kit == SIL_KIT_TRAP) {
                    /* Crisp modern Trap 3-burst clap-snare: tight transient burst + airy snap */
                    float clap = (p->penv > 0.80f || (p->penv > 0.56f && p->penv < 0.70f) || (p->penv > 0.32f && p->penv < 0.44f)) ? 1.48f : 0.62f;
                    sig = 0.34f * shell + 0.74f * wire * clap;
                } else if (p->kit == SIL_KIT_DNB) {
                    /* Heavy 200 Hz resonant Liquid/Neuro DnB snare: huge fundamental punch + crisp sizzle */
                    sig = 0.78f * sil_tanh_fast(shell * 1.72f) + 0.54f * wire;
                } else if (p->kit == SIL_KIT_ACOUST) {
                    /* Natural punchy studio acoustic snare: lively drumhead ring + crisp snare wires */
                    sig = 0.62f * sil_tanh_fast(shell * 1.30f) + 0.56f * wire;
                } else if (p->kit == SIL_KIT_AFRO) {
                    /* Sharp woody Afro/Latin Clave rimshot crack */
                    float clave = sil_tanh_fast((0.68f * sil_sin1(p->ph) + 0.52f * sil_sin1(p->ph2)) * 1.75f) * p->env;
                    sig = 0.88f * clave + 0.16f * wire;
                } else if (p->kit == SIL_KIT_DUB) {
                    /* Sharp woody Dub cross-stick / rimshot crack */
                    float rim = sil_tanh_fast((sil_sin1(p->ph) + 0.58f * sil_sin1(p->ph2)) * 1.85f) * p->env;
                    sig = 0.86f * rim + 0.22f * wire;
                } else if (p->kit == SIL_KIT_MICRO) {
                    /* Tight IDM minimal double-snap micro-rim */
                    float burst = (p->penv > 0.42f && p->penv < 0.65f) ? 1.40f : 0.80f;
                    sig = 0.54f * shell + 0.58f * wire * burst;
                } else if (p->kit == SIL_KIT_CINE) {
                    /* Deep cavernous cinematic orchestral snare-tom */
                    sig = 0.84f * sil_tanh_fast(shell * 1.45f) + 0.38f * wire;
                } else if (p->kit == SIL_KIT_OST) {
                    /* Crisp orchestral acoustic sidestick + tight snare wire */
                    sig = 0.72f * shell + 0.42f * wire;
                } else if (p->kit == SIL_KIT_CHIP) {
                    /* Authentic 8-bit stepped LFSR noise snare */
                    p->ph3 += (3200.0f + 4200.0f * bp->p_tone_f) * (1.0f / DR_SR);
                    if (p->ph3 >= 1.0f) {
                        p->ph3 -= 1.0f;
                        p->sh = (sil_rand(&sil_rng_s) & 1u) ? 0.65f : -0.65f;
                    }
                    float sq = (p->ph < 0.5f ? 0.5f : -0.5f) * p->env;
                    sig = 0.58f * p->sh * p->env + 0.42f * sq;
                } else {
                    /* LoFi Tape: punchy warm dusty vinyl snare (fat shell + short crisp dusty wire) */
                    sig = 0.68f * sil_tanh_fast(shell * 1.25f) + 0.46f * wire;
                }
                float s = sig * p->atk * p->vel * bp->p_lvl * bp->p_elvl[1] * 0.90f;
                pl += s * 0.92f; pr += s * 1.08f;
                p->env *= bp->p_edec_c[1];
                p->penv *= 0.9988f; /* ~18 ms ultra-crisp wire snap (zero air-spray tail!) */
                if (p->env < 0.0008f) p->active = 0;
            }
            /* --- 2: HAT / RIDE / CABASA (6-oscillator bronze cymbal bank + stick transient, ZERO air-spray hiss!) --- */
            if (pvoice[2].active) {
                sil_pvoice_t *p = &pvoice[2];
                /* Crisp stick/bead attack (1.2..4 ms) so every hit has real acoustic definition, never a spray hiss */
                float hat_atk = (p->kit == SIL_KIT_OST) ? (1.0f / (0.0045f * DR_SR))
                              : (p->kit == SIL_KIT_CINE) ? (1.0f / (0.0035f * DR_SR))
                              : (1.0f / (0.0012f * DR_SR));
                if (p->atk < 1.0f) { p->atk += hat_atk; if (p->atk > 1.0f) p->atk = 1.0f; }

                /* 6-oscillator inharmonic bronze metallic cluster (integer phase accumulators = ultra-fast!) */
                uint32_t bm = 0;
                for (int o = 0; o < 6; o++) {
                    hat_ph[o] += bp->h_inc[o];
                    bm += (hat_ph[o] >> 31);
                }
                float bronze = ((float)bm * (2.0f / 6.0f)) - 1.0f;
                float nz = sil_noisef(&sil_rng_s);

                /* Crisp 3 ms wooden stick-tip impact transient (adds real acoustic realism) */
                float stick = bronze * p->penv * p->penv * 0.45f;

                float src;
                if (p->kit == SIL_KIT_CHIP) {
                    /* Authentic 8-bit stepped LFSR clock noise */
                    p->ph += p->freq * (1.0f / DR_SR);
                    if (p->ph >= 1.0f) {
                        p->ph -= (float)(int)p->ph;
                        p->sh = (sil_rand(&sil_rng_s) & 1u) ? 0.65f : -0.65f;
                    }
                    src = p->sh;
                } else if (p->kit == SIL_KIT_OST || p->kit == SIL_KIT_AFRO) {
                    /* Organic wooden cabasa / Afro shaker: granular micro-bead modulation, zero smooth spray! */
                    p->ph += (p->kit == SIL_KIT_AFRO ? 132.0f : 115.0f) * (1.0f / DR_SR);
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    float grain = 0.55f + 0.45f * sil_sin1(p->ph);
                    src = (0.55f * bronze + 0.45f * nz) * grain;
                } else if (p->kit == SIL_KIT_808 || p->kit == SIL_KIT_909 || p->kit == SIL_KIT_TRAP || p->kit == SIL_KIT_DNB) {
                    /* Crisp electronic 808 / 909 / Trap / DnB metallic cymbal bank */
                    src = 0.86f * bronze + 0.14f * nz;
                } else if (p->kit == SIL_KIT_JAZZ || p->kit == SIL_KIT_CINE || p->kit == SIL_KIT_ACOUST) {
                    /* Acoustic bronze Ride / Hi-Hat: rich metallic partials + natural air sheen */
                    src = 0.82f * bronze + 0.18f * nz;
                } else if (p->kit == SIL_KIT_MICRO) {
                    /* Ultra-dry surgical wood/metal micro-tick */
                    src = 0.78f * bronze + 0.22f * nz;
                } else {
                    /* LoFi Tape & Dark Dub: warm closed bronze hi-hat (mostly bronze, minimal air) */
                    src = 0.76f * bronze + 0.24f * nz;
                }

                /* 12 dB/oct State-Variable Filter (strips all muddy lows, leaves crisp bronze shimmer) */
                float hp = src - p->lp - bp->h_q * p->bp;
                p->bp = fm_clampf(p->bp + bp->h_fc * hp, -2.0f, 2.0f);
                p->lp = fm_clampf(p->lp + bp->h_fc * p->bp, -2.0f, 2.0f);

                float sig;
                if (p->kit == SIL_KIT_808 || p->kit == SIL_KIT_CHIP || p->kit == SIL_KIT_909 ||
                    p->kit == SIL_KIT_TRAP || p->kit == SIL_KIT_DNB) {
                    /* Crisp electronic HP+BP metallic hat (distinct from tape-damped Lo-Fi!) */
                    sig = (0.68f * hp + 0.32f * p->bp) * 0.82f;
                } else if (p->kit == SIL_KIT_MICRO) {
                    sig = (p->bp + 0.45f * stick) * 0.95f;
                } else if (p->kit == SIL_KIT_DUB) {
                    /* Dark vintage tape-rolled closed hat */
                    p->hp += 0.34f * (p->bp - p->hp);
                    sig = (p->hp + 0.30f * stick) * 0.92f;
                } else if (p->kit == SIL_KIT_JAZZ || p->kit == SIL_KIT_CINE || p->kit == SIL_KIT_ACOUST) {
                    /* Natural acoustic bronze ride/hat: crisp stick ping + silky damped tail */
                    float metal = 0.52f * p->bp + 0.48f * hp;
                    p->hp += 0.56f * (metal - p->hp);
                    sig = (p->hp * 0.78f + stick * 0.52f);
                } else {
                    /* LoFi Tape & OST: warm tape-damped closed bronze hat / cabasa */
                    float body = 0.65f * p->bp + 0.35f * hp;
                    p->hp += (0.40f + 0.24f * bp->p_tone_f) * (body - p->hp);
                    sig = (p->hp * 0.80f + stick * 0.38f);
                }

                /* Double-stage natural envelope: crisp initial snap + tight musical bronze decay */
                float env_shape = p->env * (0.58f + 0.42f * p->penv);
                float s = sig * p->atk * env_shape * p->vel * bp->p_lvl * bp->p_elvl[2] * 0.36f;
                pl += s * 1.08f; pr += s * 0.92f;
                p->env *= bp->p_edec_c[2];
                p->penv *= 0.9925f; /* ~3 ms stick transient decay */
                if (p->env < 0.0008f) p->active = 0;
            }
            /* --- 3: PERC (8 distinct melodic/rhythmic perc voices + semitone tuning) --- */
            if (pvoice[3].active) {
                sil_pvoice_t *p = &pvoice[3];
                if (p->atk < 1.0f) { p->atk += patk_r; if (p->atk > 1.0f) p->atk = 1.0f; }
                float sig;
                if (p->kit == SIL_KIT_CHIP) {
                    /* 8-bit 25% pulse tom/zap with fast downward pitch drop */
                    float f = p->freq * (1.0f + 0.65f * p->penv * p->penv);
                    p->ph += f * (1.0f / DR_SR);
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    sig = (p->ph < 0.25f ? 0.55f : -0.55f);
                } else if (p->kit == SIL_KIT_CINE) {
                    /* Deep cinematic Taiko / War Drum */
                    float f = p->freq * (1.0f + 0.52f * p->penv);
                    p->ph += f * (1.0f / DR_SR);
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    float skin = sil_noisef(&sil_rng_s) * p->penv * p->penv * 0.22f * bp->p_tone_f;
                    sig = sil_tanh_fast((sil_sin1(p->ph) + skin) * 1.40f);
                } else if (p->kit == SIL_KIT_808 || p->kit == SIL_KIT_909 || p->kit == SIL_KIT_DNB) {
                    /* Classic punchy 808 / 909 / DnB Analog Tom */
                    float f = p->freq * (1.0f + 0.72f * p->penv * p->penv);
                    p->ph += f * (1.0f / DR_SR);
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    sig = sil_tanh_fast(sil_sin1(p->ph) * 1.45f);
                } else if (p->kit == SIL_KIT_TRAP) {
                    /* Iconic Memphis / Phonk / Trap 808 Cowbell (dual metallic square 1 : 1.4815) */
                    float dp = p->freq * (1.0f / DR_SR);
                    p->ph += dp; if (p->ph >= 1.0f) p->ph -= 1.0f;
                    p->ph2 += dp * p->freq_end; if (p->ph2 >= 1.0f) p->ph2 -= 1.0f;
                    float sq = (p->ph < 0.5f ? 0.6f : -0.6f) + (p->ph2 < 0.5f ? 0.5f : -0.5f);
                    p->lp += 0.35f * (sq - p->lp);
                    sig = sil_tanh_fast(p->lp * 1.35f);
                } else if (p->kit == SIL_KIT_DUB) {
                    /* Bouncy resonant Dub Timbale / Bongos */
                    float f = p->freq * (1.0f + 0.35f * p->penv);
                    p->ph += f * (1.0f / DR_SR);
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    p->ph2 += (f * p->freq_end) * (1.0f / DR_SR);
                    if (p->ph2 >= 1.0f) p->ph2 -= 1.0f;
                    sig = sil_tanh_fast((0.76f * sil_sin1(p->ph) + 0.26f * sil_sin1(p->ph2) * p->penv) * 1.30f);
                } else if (p->kit == SIL_KIT_MICRO) {
                    /* Crisp dry woodblock / tactile glitch ping */
                    float dp = p->freq * (1.0f / DR_SR);
                    p->ph += dp; if (p->ph >= 1.0f) p->ph -= 1.0f;
                    p->ph2 += dp * p->freq_end; if (p->ph2 >= 1.0f) p->ph2 -= 1.0f;
                    sig = (0.72f * sil_sin1(p->ph) + 0.28f * sil_sin1(p->ph2) * p->penv) * 0.85f;
                } else if (p->kit == SIL_KIT_LOFI || p->kit == SIL_KIT_JAZZ) {
                    /* Warm wooden rim / muted acoustic Conga slap */
                    float f = p->freq * (1.0f + (p->kit == SIL_KIT_JAZZ ? 0.42f : 0.22f) * p->penv);
                    p->ph += f * (1.0f / DR_SR);
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    float nz = sil_noisef(&sil_rng_s);
                    p->lp += 0.26f * (nz - p->lp);
                    sig = (0.76f * sil_sin1(p->ph) + 0.26f * p->lp * p->penv);
                } else if (p->kit == SIL_KIT_ACOUST) {
                    /* Natural acoustic studio Floor/Rack Tom with warm pitch sweep + stick attack */
                    float f = p->freq * (1.0f + 0.46f * p->penv * p->penv);
                    p->ph += f * (1.0f / DR_SR);
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    p->ph2 += f * 1.56f * (1.0f / DR_SR);
                    if (p->ph2 >= 1.0f) p->ph2 -= 1.0f;
                    float skin = sil_noisef(&sil_rng_s) * p->penv * p->penv * 0.18f;
                    sig = sil_tanh_fast((0.78f * sil_sin1(p->ph) + 0.22f * sil_sin1(p->ph2) * p->penv + skin) * 1.32f);
                } else if (p->kit == SIL_KIT_AFRO) {
                    /* Organic pitched Afro Conga / Djembe slap with resonant woody overtone + skin transient */
                    float f = p->freq * (1.0f + 0.58f * p->penv * p->penv);
                    p->ph += f * (1.0f / DR_SR);
                    if (p->ph >= 1.0f) p->ph -= 1.0f;
                    p->ph2 += (f * p->freq_end) * (1.0f / DR_SR);
                    if (p->ph2 >= 1.0f) p->ph2 -= 1.0f;
                    float slap = sil_noisef(&sil_rng_s) * p->penv * p->penv * 0.24f;
                    sig = sil_tanh_fast((0.74f * sil_sin1(p->ph) + 0.30f * sil_sin1(p->ph2) * p->penv + slap) * 1.28f);
                } else {
                    /* OST Wood: warm resonant Marimba / Kalimba bar */
                    float dp = p->freq * (1.0f / DR_SR);
                    p->ph += dp; if (p->ph >= 1.0f) p->ph -= 1.0f;
                    p->ph2 += dp * p->freq_end; if (p->ph2 >= 1.0f) p->ph2 -= 1.0f;
                    sig = (0.82f * sil_sin1(p->ph) + 0.22f * sil_sin1(p->ph2) * p->penv * bp->p_tone_f);
                }
                float s = sig * p->atk * p->env * p->vel * bp->p_lvl * bp->p_elvl[3] * 0.56f;
                pl += s * 0.88f; pr += s * 1.12f;
                p->env *= bp->p_edec_c[3];
                p->penv *= bp->k_pdec;
                if (p->env < 0.0008f) p->active = 0;
            }
        }

        /* Dedicated Chord-Locked Bass Voice (6 ms micro-sidechain attack, independent SIL_LAY_BASS stem!) */
        float bl = 0.0f;
        if (bvoice.active && bp->b_lvl > 0.0001f) {
            if (bvoice.atk < 1.0f) {
                bvoice.atk += (1.0f / (0.006f * DR_SR));
                if (bvoice.atk > 1.0f) bvoice.atk = 1.0f;
            }
            bvoice.ph += bvoice.freq * (1.0f / DR_SR);
            if (bvoice.ph >= 1.0f) bvoice.ph -= 1.0f;
            float sub = sil_sin1(bvoice.ph);
            float saw = 2.0f * bvoice.ph - 1.0f;
            float bt = (float)sil.b_tone * 0.01f;
            float saw_m = 0.08f + 0.42f * bt;
            float raw = (1.0f - saw_m * 0.7f) * sub + saw_m * saw;
            float bfc = (0.028f + 0.14f * bt) + (0.06f + 0.20f * bt) * bvoice.fenv;
            if (bfc > 0.45f) bfc = 0.45f;
            bvoice.lp += bfc * (raw - bvoice.lp);
            bl = sil_tanh_fast(bvoice.lp * (1.20f + 0.45f * bt)) * bvoice.atk * bvoice.env * bvoice.vel * bp->b_lvl;
            bvoice.env *= bvoice.dec_c;
            bvoice.fenv *= 0.9994f;
            if (bvoice.env < 0.0008f) bvoice.active = 0;
        }

        /* Warm bus glue saturator: prevents digital crackling even when all 5 tracks + bass + drones hit together */
        float sl = sil_tanh_fast((ml * bp->m_send + pl * bp->p_send + bl * 0.20f) * 1.1f) * 0.85f;
        float sr = sil_tanh_fast((mr * bp->m_send + pr * bp->p_send + bl * 0.20f) * 1.1f) * 0.85f;
        float dl = sil_tanh_fast((ml * bp->m_dry + pl * bp->p_dry + bl * 0.88f) * 1.1f) * 0.85f;
        float dr = sil_tanh_fast((mr * bp->m_dry + pr * bp->p_dry + bl * 0.88f) * 1.1f) * 0.85f;

        /* DubWash Punch-In (TOP 8): flood Sillon send into master Reverb/Delay & duck dry */
        if (bp->lfx_dub) {
            sl = sil_tanh_fast((sl + dl * 1.45f) * 1.35f) * 0.92f;
            sr = sil_tanh_fast((sr + dr * 1.45f) * 1.35f) * 0.92f;
            dl *= 0.14f; dr *= 0.14f;
        }

        mixl[j] += sl;
        mixr[j] += sr;
        dryl[j] = dl;
        dryr[j] = dr;
    }
}

/* FX 3/3 Master Live Punch-In & Color FX: runs on the ENTIRE master mix (Drones + Reverb/Delay + Synth + Drums)!
 * Marked noinline to keep dr_render()'s IRQ stack frame lean! */
static __attribute__((noinline)) void sil_master_live_fx(float *L, float *R, uint32_t k)
{
    /* Keep free-running beat phase advancing at sil.bpm when !sil.run so Pump/Chop never freeze! */
    if (sil.run) {
        lfx_free_ph = bar_phase;
    } else {
        float bpm = (float)(sil.bpm < 40 ? 120 : sil.bpm);
        lfx_free_ph += ((float)k * (1.0f / DR_SR)) * (bpm / 60.0f) * 0.25f;
        if (lfx_free_ph >= 1.0f) lfx_free_ph -= (float)(int)lfx_free_ph;
    }
    uint8_t pm = sil.fx_punch;
    int cr = (pm & (1u << 2)) ? 86 : (int)sil.fx_crush;
    int fl = (pm & (1u << 0)) ? -48 : ((pm & (1u << 1)) ? 42 : (int)sil.fx_filt);
    int rs = (pm & ((1u << 0) | (1u << 1))) ? 72 : (int)sil.fx_reso;
    int pp = (pm & (1u << 5)) ? 96 : (int)sil.fx_pump;
    int dv = (pm & (1u << 6)) ? 92 : (int)sil.fx_drive;
    uint8_t ch = (pm & (1u << 3)) ? 1u : ((pm & (1u << 4)) ? 2u : 0u);
    uint8_t db = (pm & (1u << 7)) ? 1u : 0u;
    uint8_t wd_on = (sil.fx_width != 50u) ? 1u : 0u;

    if (!cr && !fl && !pp && !dv && !ch && !db && !wd_on) {
        lfx_env = 1.0f;
        lfx_lpl = lfx_bpl = lfx_lpr = lfx_bpr = 0.0f;
        lfx_prev_fmode = 0u;
        lfx_fm_xf = 0.0f;
        return;
    }

    uint8_t decim = (cr > 0) ? (uint8_t)(1 + (cr * 13) / 100) : 1u;
    float bits = (cr > 0) ? (float)(48 - (cr * 41) / 100) : 48.0f;
    float inv_bits = 1.0f / bits;

    uint8_t fmode = 0u;
    float fc = 0.44f;
    if (fl < 0) {
        float u = (float)(-fl) * 0.02f;
        fmode = 1u; /* DJ LP: 3.2 kHz down to ~225 Hz */
        fc = fm_clampf(0.46f - 0.428f * (1.0f - (1.0f - u) * (1.0f - u)), 0.032f, 0.46f);
    } else if (fl > 0) {
        float u = (float)fl * 0.02f;
        fmode = 2u; /* DJ HP: ~175 Hz up to ~3.0 kHz */
        fc = fm_clampf(0.025f + 0.395f * u * u, 0.025f, 0.42f);
    } else if (db) {
        fmode = 3u; /* Resonant Dub Bandpass wash */
        fc = 0.16f;
    }
    if (fmode != lfx_prev_fmode) {
        /* Clear SVF integrator state and softly fade in over ~3 ms to eliminate LP<->HP pops! */
        lfx_lpl = lfx_bpl = lfx_lpr = lfx_bpr = 0.0f;
        lfx_prev_fmode = fmode;
        lfx_fm_xf = 0.0f;
    }
    float q = fm_clampf(1.22f - (float)rs * 0.0052f, 0.68f, 1.22f);
    float drv = 1.0f + (float)dv * 0.042f;
    float drv_comp = 1.0f / (1.0f + (float)dv * 0.0085f);
    float width = (float)sil.fx_width * 0.02f;

    float g_tgt = 1.0f;
    if (pp > 0) {
        float bp4 = lfx_free_ph * 4.0f;
        bp4 -= (float)(int)bp4;
        float env_d = (1.0f - bp4) * (1.0f - bp4);
        float duck = (1.0f + (float)pp * 0.0012f) - (float)pp * 0.0098f * env_d;
        g_tgt *= fm_clampf(duck, 0.06f, 1.15f);
    }
    if (ch == 1u) {
        float bp16 = lfx_free_ph * 16.0f;
        bp16 -= (float)(int)bp16;
        g_tgt *= (bp16 < 0.45f) ? 1.08f : 0.02f;
    } else if (ch == 2u) {
        float bp12 = lfx_free_ph * 12.0f;
        bp12 -= (float)(int)bp12;
        g_tgt *= (bp12 < 0.46f) ? 1.08f : 0.02f;
    }

    for (uint32_t j = 0; j < k; j++) {
        float xl = L[j];
        float xr = R[j];
        if (decim > 1u) {
            if (++lfx_cnt >= decim) {
                lfx_cnt = 0;
                lfx_hl = (float)(int)(xl * bits) * inv_bits;
                lfx_hr = (float)(int)(xr * bits) * inv_bits;
            }
            xl = lfx_hl; xr = lfx_hr;
        }
        if (fmode) {
            float dryl_f = xl, dryr_f = xr;
            float hpl = xl - lfx_lpl - q * lfx_bpl;
            lfx_bpl = fm_clampf(lfx_bpl + fc * hpl, -1.8f, 1.8f);
            lfx_lpl = fm_clampf(lfx_lpl + fc * lfx_bpl, -1.8f, 1.8f);
            float hpr = xr - lfx_lpr - q * lfx_bpr;
            lfx_bpr = fm_clampf(lfx_bpr + fc * hpr, -1.8f, 1.8f);
            lfx_lpr = fm_clampf(lfx_lpr + fc * lfx_bpr, -1.8f, 1.8f);
            float flt_l = (fmode == 1u) ? lfx_lpl : (fmode == 2u ? hpl : (0.28f * xl + 0.92f * lfx_bpl));
            float flt_r = (fmode == 1u) ? lfx_lpr : (fmode == 2u ? hpr : (0.28f * xr + 0.92f * lfx_bpr));
            if (lfx_fm_xf < 1.0f) {
                lfx_fm_xf += 0.008f;
                if (lfx_fm_xf > 1.0f) lfx_fm_xf = 1.0f;
                xl = dryl_f + (flt_l - dryl_f) * lfx_fm_xf;
                xr = dryr_f + (flt_r - dryr_f) * lfx_fm_xf;
            } else {
                xl = flt_l; xr = flt_r;
            }
        }
        if (dv > 0) {
            xl = sil_tanh_fast(xl * drv) * drv_comp;
            xr = sil_tanh_fast(xr * drv) * drv_comp;
        }
        lfx_env += (g_tgt - lfx_env) * 0.14f;
        xl *= lfx_env; xr *= lfx_env;
        if (wd_on) {
            float mid = 0.5f * (xl + xr), sid = 0.5f * (xl - xr) * width;
            xl = mid + sid; xr = mid - sid;
        }
        L[j] = xl;
        R[j] = xr;
    }
}

void sil_render_pre_fx(float *mixl, float *mixr, float *dryl, float *dryr, uint32_t k, float drone1_midi)
{
    if (sil_busy) {
        for (uint32_t j = 0; j < k; j++) dryl[j] = dryr[j] = 0.0f;
        return;
    }
    /* drone1_midi is the drone's home pitch; Harmonic Lock adds the chord offset inside the drone
     * voices, not here. The melody, arp and drum tuning stay on the home tonic and follow the chord
     * through chord_deg, so bass and line move together instead of in opposite directions. */
    float rm = drone1_midi;
    while (rm < 36.0f) rm += 12.0f;
    while (rm > 60.0f) rm -= 12.0f;
    last_root_midi = rm;

    sil_seq_advance(k, rm);

    /* Smooth Motif & Perc levels per block (eliminates zipper/crackles on knob turns) */
    int ml = (int)sil.m_level + (int)sil.dir_synth;
    if (ml < 0) ml = 0;
    if (ml > 100) ml = 100;
    float m_tgt = (sil.lay_mute & (1u << SIL_LAY_SYNTH)) ? 0.0f : (float)ml * 0.0038f;
    float p_norm = (float)sil.p_level * 0.01f;
    /* Preserve gentle Ambient defaults (24..48), while giving real +3 dB punch when pushed toward 100! */
    float p_gain = p_norm * (0.34f + 0.14f * p_norm);
    float p_tgt = (sil.lay_mute & (1u << SIL_LAY_DRUMS)) ? 0.0f : p_gain;
    float b_tgt = (sil.lay_mute & (1u << SIL_LAY_BASS)) ? 0.0f : (float)sil.b_level * 0.00292f;
    sil_mlvl_s += (m_tgt - sil_mlvl_s) * 0.25f;
    sil_plvl_s += (p_tgt - sil_plvl_s) * 0.25f;
    sil_blvl_s += (b_tgt - sil_blvl_s) * 0.25f;

    float energy_f = (float)sil.mood * 0.01f;
    static sil_blk_p_t bp; /* static to keep CPU1 job stack lean */
    static uint32_t bp_hash = 0xFFFFFFFFu;
    static float m_cut_base = 1200.0f, a3_cut_base = 1200.0f, a3_res = 0.5f;
    bp.m_lvl = sil_mlvl_s;
    bp.p_lvl = sil_plvl_s;
    bp.b_lvl = sil_blvl_s;
    bp.m_send = ((sil.lay_mute | dir_mute) & (1u << SIL_LAY_FX)) ? 0.0f : (float)sil.m_send * 0.01f;
    bp.p_send = ((sil.lay_mute | dir_mute) & (1u << SIL_LAY_FX)) ? 0.0f : (float)sil.p_send * 0.01f;
    bp.m_dry = 1.0f - bp.m_send * 0.65f;
    bp.p_dry = 1.0f - bp.p_send * 0.25f; /* keep dry drum transients punchy even at high Ambient FX send! */
    bp.wob_inc = ((float)(sil.bpm < 40 ? 120 : sil.bpm) * (1.0f / 60.0f) * 2.0f) * (1.0f / DR_SR);
    /* Chord-aware 3rd ratio for SIL_V_STAB (Major 3rd = 4 st -> 1.25992, Minor 3rd = 3 st -> 1.18921!) */
    {
        int sc = sil.scale < SIL_NSCALES ? (int)sil.scale : 0;
        int n0 = sil_scale_note(48, sc, (int)sil.chord_deg);
        int n3 = sil_scale_note(48, sc, (int)sil.chord_deg + 2);
        bp.stab_3rd = (n3 - n0 >= 4) ? 1.25992f : 1.18921f;
    }
    /* DubWash Punch-In (TOP 8) floods Sillon send into master Reverb/Delay before fx_run */
    bp.lfx_dub = (sil.fx_punch & (1u << 7)) ? 1u : 0u;

    /* Fast parameter fingerprint: skip 21 Flash fm_exp2f/fm_sinf calls on 99.9% of audio blocks! */
    uint8_t k0 = pvoice[0].active ? pvoice[0].kit : sil.p_kit;
    uint8_t k1 = pvoice[1].active ? pvoice[1].kit : sil.p_kit;
    uint8_t k2 = pvoice[2].active ? pvoice[2].kit : sil.p_kit;
    uint8_t k3 = pvoice[3].active ? pvoice[3].kit : sil.p_kit;
    uint32_t ph = 2166136261u;
    ph = (ph ^ ((uint32_t)sil.mood | ((uint32_t)sil.m_decay << 8) | ((uint32_t)sil.m_tone << 16) | ((uint32_t)sil.p_decay << 24))) * 16777619u;
    ph = (ph ^ ((uint32_t)sil.p_tone | ((uint32_t)k0 << 8) | ((uint32_t)k1 << 12) | ((uint32_t)k2 << 16) | ((uint32_t)k3 << 20))) * 16777619u;
    ph = (ph ^ ((uint32_t)(uint8_t)sil.p_tune[1] | ((uint32_t)(uint8_t)sil.p_tune[2] << 8) | ((uint32_t)sil.a3_cut << 16) | ((uint32_t)sil.a3_reso << 24))) * 16777619u;
    ph = (ph ^ ((uint32_t)sil.a3_glide | ((uint32_t)sil.a3_drive << 8) | ((uint32_t)sil.a3_detune << 16) | ((uint32_t)sil.a3_sub << 24))) * 16777619u;
    for (int e = 0; e < 4; e++)
        ph = (ph ^ ((uint32_t)sil.p_edec[e] | ((uint32_t)sil.p_elvl[e] << 8))) * 16777619u;
    for (int o = 0; o < 3; o++)
        ph = (ph ^ ((uint32_t)(uint8_t)sil.a3_oct[o] | ((uint32_t)(uint8_t)sil.a3_det[o] << 8) | ((uint32_t)sil.a3_wave[o] << 16) | ((uint32_t)sil.a3_lvl[o] << 20))) * 16777619u;

    if (ph != bp_hash) {
        bp_hash = ph;
        float m_dec_s = 0.08f + 2.8f * ((float)sil.m_decay * 0.01f) * ((float)sil.m_decay * 0.01f);
        bp.m_dec_c = fm_exp2f(-1.4427f / (m_dec_s * DR_SR));
        bp.m_fdec_c = fm_exp2f(-1.4427f / ((0.04f + 0.5f * m_dec_s) * DR_SR));
        bp.m_tone_f = (float)sil.m_tone * 0.012f + 0.25f;
        float tone_eff = fm_clampf((float)sil.m_tone * (0.75f + 0.45f * energy_f), 5.0f, 100.0f);
        m_cut_base = 180.0f * fm_exp2f(tone_eff * 0.062f);

        float p_dec_s = 0.04f + 0.65f * ((float)sil.p_decay * 0.01f) * ((float)sil.p_decay * 0.01f);
        bp.p_tone_f = 0.15f + 0.85f * ((float)sil.p_tone * 0.01f) * (0.75f + 0.35f * energy_f);
        bp.k_pdec = fm_exp2f(-1.4427f / (0.022f * DR_SR));
        {
            /* Kit-specific natural decay scales + per-element p_edec[0..3] & p_elvl[0..3] trims */
            static const float KDEC_K[SIL_NKITS] = {0.92f, 1.85f, 0.45f, 1.00f, 1.55f, 0.78f, 1.20f, 0.75f, 1.15f, 2.35f, 0.72f, 0.85f, 0.90f};
            static const float SDEC_K[SIL_NKITS] = {0.72f, 1.15f, 0.42f, 0.70f, 0.85f, 0.88f, 0.55f, 0.68f, 0.82f, 0.64f, 1.25f, 0.95f, 0.48f};
            static const float HDEC_K[SIL_NKITS] = {0.58f, 1.35f, 0.26f, 0.62f, 0.50f, 1.35f, 0.48f, 0.45f, 0.68f, 0.38f, 0.52f, 0.78f, 0.70f};
            static const float PDEC_K[SIL_NKITS] = {0.55f, 1.55f, 0.35f, 1.15f, 1.10f, 0.62f, 0.95f, 0.75f, 0.95f, 0.78f, 0.70f, 0.90f, 0.85f};
            const float base_s[4] = {
                0.09f + p_dec_s * 0.65f,
                0.022f + p_dec_s * 0.18f, /* crisp tight studio snare decay (~45-55 ms default!) */
                0.010f + p_dec_s * 0.080f,/* tight natural closed-hat / ride decay */
                0.055f + p_dec_s * 0.60f
            };
            const float *kscale[4] = {KDEC_K, SDEC_K, HDEC_K, PDEC_K};
            const uint8_t eks[4] = {k0, k1, k2, k3};
            for (int e = 0; e < 4; e++) {
                uint8_t ek = eks[e] < SIL_NKITS ? eks[e] : 0;
                float emul = fm_exp2f(((float)sil.p_edec[e] - 50.0f) * 0.032f);
                float tau = fm_clampf(base_s[e] * kscale[e][ek] * emul, 0.008f, 2.4f);
                bp.p_edec_c[e] = fm_exp2f(-1.4427f / (tau * DR_SR));
                bp.p_elvl[e] = (float)sil.p_elvl[e] * (1.0f / 80.0f);
            }
            /* Snare & Hat 12dB/oct SVF cutoff frequencies: strictly bounded inside Chamberlin SVF
             * stability region (fc <= 0.72, q >= 0.90) so NO drum kit can EVER screech or self-oscillate! */
            static const float SHZ[SIL_NKITS] = {2400.0f, 1850.0f, 3600.0f, 3100.0f, 3200.0f, 3000.0f, 2500.0f, 3200.0f, 3300.0f, 3500.0f, 2600.0f, 3000.0f, 2700.0f};
            static const float HHZ[SIL_NKITS] = {4400.0f, 4800.0f, 5200.0f, 4200.0f, 4900.0f, 4600.0f, 3600.0f, 4200.0f, 5000.0f, 5200.0f, 4800.0f, 4600.0f, 4000.0f};
            static const float HQ[SIL_NKITS]  = {  0.98f,   0.94f,   0.92f,   0.96f,   0.92f,   0.94f,   0.96f,   0.92f,   0.94f,   0.92f,   0.94f,   0.94f,   0.98f};
            uint8_t sk = k1 < SIL_NKITS ? k1 : 0;
            uint8_t hk = k2 < SIL_NKITS ? k2 : 0;
            float shz = fm_clampf(SHZ[sk] * (0.72f + 0.42f * bp.p_tone_f) * fm_exp2f((float)sil.p_tune[1] * (1.0f / 24.0f)), 600.0f, 4800.0f);
            float hhz = fm_clampf(HHZ[hk] * (0.70f + 0.38f * bp.p_tone_f) * fm_exp2f((float)sil.p_tune[2] * (1.0f / 12.0f)), 1200.0f, 5400.0f);
            bp.s_fc = fm_clampf(2.0f * fm_sinf(FM_PI * shz * (1.0f / DR_SR)), 0.10f, 0.68f);
            bp.h_fc = fm_clampf(2.0f * fm_sinf(FM_PI * hhz * (1.0f / DR_SR)), 0.16f, 0.74f);
            bp.h_q  = HQ[hk];
            /* 6-oscillator bronze cymbal bank frequencies (TR-808 / acoustic bronze ratios, live-tuned by p_tune[2]!) */
            static const float BRONZE_HZ[6] = {205.3f, 304.4f, 369.6f, 522.7f, 540.0f, 800.0f};
            static const float KIT_HSCALE[SIL_NKITS] = {0.92f, 1.18f, 1.45f, 0.88f, 1.00f, 1.26f, 0.78f, 1.00f, 1.12f, 1.32f, 1.08f, 1.15f, 0.85f};
            float h_tmul = KIT_HSCALE[hk] * fm_exp2f((float)sil.p_tune[2] * (1.0f / 12.0f));
            for (int o = 0; o < 6; o++) {
                float f = fm_clampf(BRONZE_HZ[o] * h_tmul, 80.0f, 14000.0f);
                bp.h_inc[o] = (uint32_t)(f * (4294967296.0f / DR_SR));
            }
        }

        a3_cut_base = 110.0f * fm_exp2f(fm_clampf((float)sil.a3_cut * (0.72f + 0.45f * energy_f), 4.0f, 100.0f) * 0.068f);
        a3_res = fm_clampf((float)sil.a3_reso * 0.022f, 0.0f, 2.15f); /* warm stable Analog 3 Ladder resonance */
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
    }

    for (int vi = 0; vi < SIL_MV; vi++) {
        sil_mvoice_t *v = &mvoice[vi];
        if (!v->active) { bp.mv_fcoef[vi] = 0.2f; bp.mv_q[vi] = 0.8f; bp.mv_dec_c[vi] = bp.m_dec_c; continue; }
        float gmul = v->dec_mul > 0.05f ? v->dec_mul : 1.0f;
        bp.mv_dec_c[vi] = fm_clampf(1.0f - (1.0f - bp.m_dec_c) / gmul, 0.9900f, 0.99998f);
        if (v->voice == SIL_V_ANALOG3) {
            float lfc = fm_clampf(a3_cut_base * (0.32f + 2.4f * v->fenv), 60.0f, 9500.0f);
            bp.mv_fcoef[vi] = fm_minf(2.0f * fm_sinf(FM_PI * lfc * (1.0f / DR_SR)), 0.42f);
            bp.mv_q[vi] = a3_res;
        } else {
            float fc = fm_clampf(m_cut_base * (0.35f + 2.2f * v->fenv), 80.0f, 13500.0f);
            bp.mv_fcoef[vi] = fm_minf(2.0f * fm_sinf(FM_PI * fc * (1.0f / DR_SR)), 0.82f);
            bp.mv_q[vi] = (v->voice == SIL_V_LEAD || v->voice == SIL_V_BOWED) ? 0.65f : 0.82f;
        }
    }

    sil_dsp_blk(mixl, mixr, dryl, dryr, k, &bp);
}
