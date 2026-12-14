/* SPDX-License-Identifier: GPL-3.0-only */
/* Sillon v0.2: Ambient / Lo-Fi / Film & Game OST Live Improv Engine for M-VAVE FM-1.
 * Features:
 * - Mathematical Harmonic Brain: 8 scales, 7 musical chord progressions, chord-tone gravity,
 *   live chord steering (I..VII), and optional Drone Harmonic Lock.
 * - Live Energy/Mood conductor macro (smoothly scales density, dynamics, and brightness).
 * - 2-voice melodic Motif synth (8 voices: Pluck, Bell FM, LoFi Key, Warm Ld, Chip OST,
 *   Glass, Tape Pno, Bowed Str) + 4-voice organic/lo-fi percussion kit.
 * - 5-track Euclidean & generative sequencer (LEN, HITS, ROT, DIV, PROB, EVERY, Mutate, Anchor, Dice). */
#pragma once
#include <stdint.h>

#define SIL_NTRACKS 5
#define SIL_TR_ALL  5      /* target all 5 tracks at once (Euclid, Groove, Evolve) */
enum {
    SIL_TR_MOTIF = 0,
    SIL_TR_KICK  = 1,
    SIL_TR_SNARE = 2,
    SIL_TR_HAT   = 3,
    SIL_TR_PERC  = 4
};

#define SIL_NVOICES 24
enum {
    SIL_V_ANALOG3 = 0,  /* 3-Oscillator Analog + 24dB Ladder Filter (Minimoog style) */
    SIL_V_PLUCK,
    SIL_V_BELL,
    SIL_V_LOFI,
    SIL_V_LEAD,
    SIL_V_CHIP,
    SIL_V_GLASS,
    SIL_V_TAPE_PNO,
    SIL_V_BOWED,
    SIL_V_MBOX,
    SIL_V_ORGAN,
    SIL_V_HARP,
    SIL_V_SUBBASS,
    SIL_V_KALIMBA,      /* Warm wooden thumb-piano / kalimba with soft metallic overtone */
    SIL_V_CELLO,        /* Expressive solo cinematic cello with warm vibrato */
    SIL_V_BRASS,        /* Lush Vangelis / CS-80 analog brass swell */
    SIL_V_WOBBLE,       /* Bar-synced Dubstep / Bass House 24dB Ladder wobble bass */
    SIL_V_FMBASS,       /* Punchy DX7 / Funk / Hip-Hop percussive FM bass */
    SIL_V_CHOIR,        /* Ethereal formant choir / vocal pad (Trap, Cinema, Ambient) */
    SIL_V_ACID,         /* Squelchy TB-303 24dB Ladder acid lead/bass */
    SIL_V_REESE,        /* Massive detuned DnB / Neuro / Cyber 24dB Ladder Reese bass */
    SIL_V_SITAR,        /* Resonant oriental plucked string with sympathetic buzz */
    SIL_V_WURLI,        /* Warm Wurlitzer electric piano with 5.4 Hz amplitude tremolo */
    SIL_V_STAB          /* Iconic 90s House / UKG minor-chord stab through 24dB Ladder */
};

#define SIL_NKITS 13
enum {
    SIL_KIT_LOFI = 0,
    SIL_KIT_CINE,
    SIL_KIT_MICRO,
    SIL_KIT_OST,
    SIL_KIT_808,
    SIL_KIT_JAZZ,
    SIL_KIT_DUB,
    SIL_KIT_CHIP,
    SIL_KIT_909,        /* TR-909 punchy club kick, crisp clap/snare, metallic hat & tom */
    SIL_KIT_TRAP,       /* Deep 808 sub-kick, snappy trap clap/snare, crisp hat & cowbell */
    SIL_KIT_DNB,        /* Tight Dubstep/DnB dry kick, heavy 200Hz resonant snare & break hat */
    SIL_KIT_ACOUST,     /* Natural punchy acoustic Rock/Funk/Pop kit */
    SIL_KIT_AFRO        /* Organic Afro/Latin djembe, clave rim, shaker & tuned conga */
};

#define SIL_NSCALES 8
#define SIL_NPROGS 14
#define SIL_NCONTOURS 7
#define SIL_NDIVS 7
#define SIL_NEVERY 5
#define SIL_NPRESETS 72
#define SIL_NCATS 8

#define SIL_NARPMODES 10
#define SIL_NEVOTIMERS 7
#define SIL_NVOICINGS 5
#define SIL_NLAYERS 4
#define SIL_SEED_MAX 999999u   /* 000000..999999: one million reproducible World takes */
#define SIL_NFORMS 4            /* Off / Arc 2 min / Arc 5 min / Radio */
#define SIL_NSECT  7            /* Intro / A / B / Break / Build / Drop / Outro */
#define SIL_USER_STEPS 32       /* the user melody's step grid */
#define SIL_NHIST  8            /* last World takes remembered, so an automatic roll never repeats one */
enum {
    SIL_ARP_OFF = 0,
    SIL_ARP_UP,
    SIL_ARP_DN,
    SIL_ARP_PEND,
    SIL_ARP_CHORD,
    SIL_ARP_RANDOM,
    SIL_ARP_CONVERGE,
    SIL_ARP_DIVERGE,
    SIL_ARP_CNVDIV,
    SIL_ARP_THUMB
};
enum { SIL_LAY_DRONE = 0, SIL_LAY_SYNTH, SIL_LAY_DRUMS, SIL_LAY_FX, SIL_LAY_BASS };
enum { SIL_EVO_MUTATE = 0, SIL_EVO_RESEED, SIL_EVO_DRIFT };

typedef struct {
    uint8_t len;        /* 1..32 */
    uint8_t hits;       /* 0..32 */
    uint8_t rot;        /* 0..31 */
    uint8_t div;        /* 0..6 (SIL_DIV_NAME) */
    uint8_t prob;       /* 0..100 */
    uint8_t every;      /* 0..4: OFF, 1, 2, 4, 8 bars */
    uint8_t mute;       /* 0/1 */
    uint8_t accent;     /* 0..100: downbeat/strong-beat accent boost */
    uint8_t ghost;      /* 0..100: soft ghost-note probability on off-steps */
    uint8_t ratchet;    /* 0..100: 2x/3x ratchet roll probability on hits */
    uint8_t step;       /* current step (read by UI) */
    /* Anchor for OCT- undo after mutations */
    uint8_t anc_len;
    uint8_t anc_hits;
    uint8_t anc_rot;
    uint32_t seed;
    uint32_t anc_seed;
} sil_track_t;

typedef struct {
    /* Transport & Harmonic Brain */
    uint8_t run;        /* sequencer running (0/1) */
    uint8_t bpm;        /* 40..160 */
    uint8_t scale;      /* 0..SIL_NSCALES-1 */
    uint8_t prog;       /* 0..SIL_NPROGS-1 chord progression */
    uint8_t chord_bars; /* bars per chord: 1, 2, 4, 8 */
    uint8_t harm_lock;  /* 1: Drones follow active chord root smoothly */
    uint8_t contour;    /* 0..SIL_NCONTOURS-1 */
    uint8_t mood;       /* 0..100 live Energy conductor macro (Whisper .. Groove .. Climax) */
    uint8_t swing;      /* 0..50: rhythmic swing % (delays odd steps for Lo-Fi/Jazz/Trip-Hop) */
    uint8_t sel_tr;     /* selected track 0..4 for UI editing */
    uint8_t preset_id;  /* last loaded quick preset 0..55 */
    uint8_t show_manual;/* 1 = show on-screen shortcut hints on every page (GLO > Cfg K1) */
    uint8_t lang;       /* 0 = EN (default), 1 = FR (GLO > Cfg SEL+K1) */
    uint8_t drone_cnt;  /* 0 = 1 Drone ECO (default, optimal CPU), 1 = 2 Drones (high CPU warning) */

    /* Motif synth */
    uint8_t m_level;    /* 0..100 */
    uint8_t m_voice;    /* 0..SIL_NVOICES-1 */
    uint8_t m_tone;     /* 0..100 */
    uint8_t m_decay;    /* 0..100 */
    uint8_t m_send;     /* 0..100 */
    int8_t  m_oct;      /* -2..+2 */

    /* Analog 3 (3-Oscillator + 24dB Ladder Filter, independent per-oscillator control!) */
    uint8_t a3_detune;  /* 0..100: Osc 2 detune & interval macro */
    uint8_t a3_sub;     /* 0..100: Osc 3 sub-oscillator macro */
    uint8_t a3_cut;     /* 0..100: 24dB Ladder filter cutoff */
    uint8_t a3_reso;    /* 0..100: Ladder resonance */
    uint8_t a3_drive;   /* 0..100: Analog ladder saturation drive */
    uint8_t a3_glide;   /* 0..100: Portamento glide time */
    uint8_t a3_sel;     /* 0..2: selected oscillator (OSC 1 / OSC 2 / OSC 3) */
    uint8_t a3_wave[3]; /* 0:Saw, 1:Tri, 2:Square, 3:Pulse, 4:Sine */
    int8_t  a3_oct[3];  /* -2..+2 independent octave per oscillator */
    int8_t  a3_det[3];  /* -50..+50 cents independent fine detune per oscillator */
    uint8_t a3_lvl[3];  /* 0..100 independent mix level per oscillator */

    /* Oscillator Arpeggiator & Permanent Chord Hold */
    uint8_t arp_mode;   /* 0:Off, 1:Up, 2:Down, 3:Pendulum, 4:Chord, 5:Random */
    uint8_t arp_div;    /* 0..6 (SIL_DIV_NAME) */
    uint8_t arp_span;   /* 1..3 octaves */
    uint8_t arp_latch;  /* 0:Off, 1:Permanent Hold (keeps playing hands-free) */
    uint8_t arp_gate;   /* 5..100: how long each arp note rings (into its decay) */
    uint8_t arp_ratchet;/* 1..4: repeats of each arp step */
    uint8_t arp_accent; /* 0..100: velocity lift on the first note of each group */
    uint8_t arp_voicing;/* 0..SIL_NVOICINGS-1: Chord mode voicing */
    int8_t  arp_root;   /* last keyboard degree played for Arp/Chord */
    uint8_t arp_held;   /* 1 while a white key is held on Osc/Home/Arp page */

    /* Timed Musical Evolution (Aisling-inspired: 10s, 30s, 1m, 2m, 5m, 10m) */
    uint8_t evo_timer;  /* 0:Off, 1:10s, 2:30s, 3:1m, 4:2m, 5:5m, 6:10m */
    uint8_t evo_target; /* 0..4 = single track, 5 (SIL_TR_ALL) = all tracks */
    uint8_t evo_journey;/* 0:Off, 1:Same Category auto-journey, 2:All 56 Worlds */
    uint8_t evo_mel;    /* 0..100% melody variation amount */
    uint8_t evo_perc;   /* 0..100% percussion/rhythm variation amount */
    uint8_t evo_harm;   /* 0..100% harmony (contour, progression) variation amount */
    uint8_t evo_sound;  /* 0..100% timbre (motif/percussion/drone colour) variation amount */
    uint8_t evo_mode;   /* SIL_EVO_MUTATE / RESEED / DRIFT */
    uint8_t evo_drift;  /* 0..100% slow organic energy breathing */
    uint16_t evo_rem_s; /* seconds remaining until next evolution (UI telemetry) */
    uint16_t evo_cnt;   /* total evolutions triggered */

    /* Percussion kit */
    uint8_t p_level;    /* 0..100 */
    uint8_t p_kit;      /* 0..SIL_NKITS-1 */
    uint8_t p_tone;     /* 0..100 */
    uint8_t p_decay;    /* 0..100 */
    uint8_t p_send;     /* 0..100 */
    int8_t  p_tune[4];  /* -24..+24 semitones per element: 0:Kick, 1:Snare, 2:Hat, 3:Perc */
    uint8_t p_edec[4];  /* 0..100 per-element decay trim (50 = neutral) */
    uint8_t p_elvl[4];  /* 0..100 per-element level trim (80 = default) */

    /* HOME > Layers: the four live stems, their mutes and the two density macros */
    uint8_t lay_mute;    /* bit n: SIL_LAY_* muted */
    uint8_t mel_density; /* 0..100: extra Motif notes on empty Euclidean steps */
    uint8_t drum_density;/* HOME 2/3 telemetry: the drum tracks' average Euclid hits (%); the DSP uses t->hits */

    sil_track_t tr[SIL_NTRACKS];

    /* Live Harmonic & UI telemetry (written by audio thread, read by UI) */
    uint8_t trig_flash[SIL_NTRACKS]; /* decays 255 -> 0 on hit */
    uint8_t bar_pos;                 /* 0..15 current 16th in bar */
    uint8_t chord_idx;               /* 0..3 current step in 4-chord progression */
    uint8_t chord_deg;               /* 0..6 current scale degree (I..VII) */
    int8_t  chord_ovr;               /* -1 auto, 0..6 live manual chord override */
    uint8_t last_note;               /* last MIDI note played by Motif */
    uint8_t mutated;                 /* 1 if current pattern differs from anchor */
    uint32_t world_seed;             /* 000000..999999: the World's reproducible generative seed */

    /* Long-form director: it moves macros by offsets, never overwrites the player's stored values. */
    uint8_t form;                    /* SIL_NFORMS: Off / Arc 2m / Arc 5m / Radio */
    int8_t  dir_energy;              /* -50..+50 player bias on the section's energy */
    int8_t  dir_drum;                /* -50..+50 player bias on the section's drum density */
    int8_t  dir_mel;                 /* -50..+50 player bias on the section's melody density */
    uint8_t dir_sec;                 /* current section 0..SIL_NSECT-1 */
    uint8_t dir_var;                 /* how many times the plan has looped (variation) */
    uint16_t dir_bar;                /* bars elapsed in the current section */

    /* SEQ 6/6 — User Seq: a played melody that overrides the generated Motif until switched back to AUTO. */
    uint8_t user_mode;                /* 0 AUTO, 1 USER loop, 2 RECORD */
    uint8_t user_len;                 /* 1..SIL_USER_STEPS */
    uint8_t user_step;                /* current step / edit cursor */
    int8_t  user_note[SIL_USER_STEPS];/* -1 rest, else scale degree */
    uint8_t user_vel[SIL_USER_STEPS]; /* 1..127 */

    /* Appended in state version 18: safe for older saves, whose prefix is unchanged. */
    uint8_t  evo_grav;                /* 0..100: how strongly Evolve holds the current core (0 free, 100 home) */
    uint32_t seed_hist[SIL_NHIST];    /* the last World takes, so an automatic roll never repeats one */
    uint8_t  seed_hist_n;             /* valid entries (0..SIL_NHIST) */
    uint8_t  seed_hist_i;             /* next slot to overwrite once full */

    /* Appended in state version 19: the player's trim on the World's own variation dosage. */
    uint8_t  motif_var;               /* 0..100, 50 neutral */

    /* Appended in state version 20: the Director's synth-level bias. */
    int8_t   dir_synth;               /* -50..+50 on the Synth layer level */

    /* Appended in state version 21: the automatic arpeggio accompaniment. */
    uint8_t  auto_arp;                /* 1: fill the Motif's rests with chord-tone arp notes */

    /* Appended in state version 22: FX 3/3 Live Punch-In & Color FX (JIANT FM / SP-404 style, <1% CPU). */
    uint8_t  fx_crush;                /* 0..100: Lo-Fi bitcrusher & sample-rate decimator */
    int8_t   fx_filt;                 /* -50..+50: DJ bipolar LP/HP filter (0 = transparent bypass) */
    uint8_t  fx_reso;                 /* 0..100: DJ filter resonance */
    uint8_t  fx_pump;                 /* 0..100: bar-synced 4/4 sidechain pump */
    uint8_t  fx_width;                /* 0..100: Mid/Side stereo width (50 = neutral) */
    uint8_t  fx_drive;                /* 0..100: warm tape/tube saturation */
    uint8_t  fx_punch;                /* bitmask 0..7: active momentary/latched Punch-In FX! */
    uint8_t  fx_latch;                /* 0: momentary while key held, 1: latch toggle */

    /* Appended in state version 23: EDIT 4/4 Dedicated Bass Line Tuning & Sculpting. */
    uint8_t  b_level;                 /* 0..100: dedicated bass line volume (75 = neutral, 0 = muted) */
    int8_t   b_tune;                  /* -12..+12: semitone bass line tuning / transpose */
    uint8_t  b_tone;                  /* 0..100: bass cutoff & sub<->analog saw character (50 = neutral) */
    uint8_t  b_decay;                 /* 0..100: bass envelope length (50 = neutral) */

    /* Appended in state version 24: GLO 5/5 LED Brightness & Black-Case Backlight Settings. */
    uint8_t  led_master;              /* 0..100: global LED brightness ceiling (100 = full, 0 = stealth) */
    uint8_t  led_btn_bg;              /* 0..100: idle panel buttons glow (15 = min default, 0 = off) */
    uint8_t  led_key_bg;              /* 0..100: idle/dim keyboard keys glow (25 = default, 0 = off) */
    uint8_t  led_active;              /* 0..100: active/selected LEDs level (100 = full) */
    uint8_t  led_btn_hi;              /* 0..100: active panel buttons trim (100 = full) */
    uint8_t  led_key_hi;              /* 0..100: active keyboard keys trim (100 = full) */
    uint8_t  led_pulse;               /* 0..100: animations/breath/flash depth (100 = full, 0 = static) */
    uint8_t  led_safe;                /* 1 = anti-flicker PWM floor (~114 Hz), 0 = raw ultra-low PWM */
} sil_state_t;

extern sil_state_t sil;

extern const char *const SIL_TR_NAME[SIL_NTRACKS];
extern const char *const SIL_VOICE_NAME[SIL_NVOICES];
extern const char *const SIL_KIT_NAME[SIL_NKITS];
extern const char *const SIL_SCALE_NAME[SIL_NSCALES];
extern const char *const SIL_PROG_NAME[SIL_NPROGS];
extern const char *const SIL_DEG_NAME[7];
extern const char *const SIL_CONTOUR_NAME[SIL_NCONTOURS];
extern const char *const SIL_DIV_NAME[SIL_NDIVS];
extern const char *const SIL_EVERY_NAME[SIL_NEVERY];
extern const char *const SIL_PRESET_NAME[SIL_NPRESETS];
extern const uint8_t SIL_CAT_START[SIL_NCATS + 1];
int sil_preset_cat(int idx);
extern const char *const SIL_ARP_NAME[SIL_NARPMODES];
extern const char *const SIL_VOICING_NAME[SIL_NVOICINGS];
extern const char *const SIL_EVO_NAME[SIL_NEVOTIMERS];
extern const char *const SIL_EVO_MODE_NAME[3];
extern const char *const SIL_JRNY_NAME[3];
extern const char *const SIL_A3W_NAME[5];
extern const char *const SIL_LAY_NAME[SIL_NLAYERS];
extern const char *const SIL_FORM_NAME[SIL_NFORMS];
extern const char *const SIL_SEC_NAME[SIL_NSECT];
extern const char *const SIL_USER_MODE_NAME[3];
extern const char *const SIL_PFX_NAME[8];
extern volatile uint8_t sil_journey_req;

void sil_init(void);
void sil_reseed(uint32_t entropy);          /* mix wall-clock entropy for DICE/performance randomness */
void sil_seed_set(uint32_t seed);           /* 000000..999999: regenerate the current World deterministically */
void sil_seed_roll(void);                   /* next seed for a World change (000000..999999, deterministic) */
void sil_director_reset(void);              /* rewind the current World's form to its intro */
void sil_director_skip(void);               /* jump to the next section (a performance gesture) */
uint32_t sil_bar_count(void);               /* bars elapsed since the World loaded (telemetry) */
uint8_t  sil_user_play_step(void);          /* live playback step for User Seq (decoupled from edit cursor) */
uint8_t  sil_bass_status(void);             /* 0:ACTIVE, 1:MUTED, 2:SYNTH BASS, 3:AMB OFF, 4:USER SEQ */
int8_t   sil_world_root_semi(int idx);      /* canonical musical key offset (semitones from D3) per World */
uint8_t  sil_world_plaits_eng(int idx);     /* optional Plaits engine (0=X-Wave, 1..6=Plaits) per World */
uint8_t  sil_world_pulse(int idx);          /* optional Drone Pulse (0=Off, 1=Gated rhythmic pad) per World */
void sil_user_clear(void);                  /* empty the user melody */
void sil_user_record(int degree, float vel);/* write a played degree at the current step */
uint8_t sil_dir_type(uint8_t sec);           /* the section type at an index (SIL_SEC_*, for the UI) */
uint8_t sil_dir_len(uint8_t sec);            /* its length in bars at the current form speed */
uint8_t sil_dir_next(void);                  /* the type of the next section */
void sil_evolve_now(void);                  /* trigger one musical evolution step immediately */
uint8_t sil_evo_next(void);                 /* the track the next ALL evolution will touch (SIL_TR_*) */
void sil_sanitize(void);                    /* clamp all fields after flash load (anti-crash) */
void sil_preset(int idx);                   /* load one of 4 curated Ambient/LoFi/OST/Game kits */
void sil_dice(void);                        /* generate a fresh cohesive pattern across all tracks */
void sil_mutate(int tr_idx);                /* mutate one track (-1 = all tracks) */
void sil_anchor_restore(int tr_idx);        /* restore anchor on one track (-1 = all tracks) */
void sil_anchor_save(int tr_idx);           /* save current pattern as anchor (-1 = all) */
void sil_chord_set(int deg);                /* live chord override: 0..6 (I..VII), -1 = auto progression */
void sil_chord_refresh(void);               /* remap the current chord after a scale change */
int  sil_euclid_hit(int step, int len, int hits, int rot);
int  sil_scale_note(int root_midi, int scale, int degree);
float sil_drone_harm_semi(void);            /* smooth semitone offset for Drone Harmonic Lock */

/* Live triggers from UI/keyboard (thread-safe queue) */
void sil_trig_motif(int degree, float vel); /* degree relative to scale root */
void sil_trig_perc(int tr_idx, int degree, float vel);

/* Audio rendering hooks (called from drone.c dr_render) */
int  sil_is_active(void);                   /* non-zero if Sillon is producing or sending sound */
void sil_render_pre_fx(float *mixl, float *mixr, float *dryl, float *dryr, uint32_t k, float drone1_midi);
