/* SPDX-License-Identifier: GPL-3.0-only */
/* Sillage DSP host unit tests: all 72 Worlds, all 24 motif voices (headroom, balance & zero-DC),
 * all 13 drum kits (including the 5 new kits), Master Live FX transitions, and Bass layer mute. */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include "drone.h"
#include "sillage.h"

#define FS 8388608.0f
static int bad;

static void check(const char *what, int ok)
{
    printf("%-58s %s\n", what, ok ? "ok" : "FAIL");
    bad += !ok;
}

static int32_t out_buf[2 * 256];

static void render_blocks(int nblk, float *peak_out, float *rms_out, float *mean_out, int *finite_ok)
{
    double sum_sq = 0.0, sum = 0.0;
    float peak = 0.0f;
    int fin = 1, b, i;
    for (b = 0; b < nblk; b++) {
        dr_render(out_buf, 256, 4096u);
        for (i = 0; i < 512; i++) {
            float x = (float)out_buf[i] / FS;
            if (!isfinite(x)) fin = 0;
            float ax = fabsf(x);
            if (ax > peak) peak = ax;
            sum_sq += (double)x * (double)x;
            sum += (double)x;
        }
    }
    if (peak_out) *peak_out = peak;
    if (rms_out) *rms_out = (float)sqrt(sum_sq / (double)(nblk * 512));
    if (mean_out) *mean_out = (float)(sum / (double)(nblk * 512));
    if (finite_ok) *finite_ok = fin;
}

static void silence_drones_and_fx(void)
{
    dr_init();
    dr_phones = 1;
    dr_set(DR_GP(0, GP_LEVEL), 0);
    dr_set(DR_GP(1, GP_LEVEL), 0);
    dr_set(DR_GP(0, GP_NOISE), 0);
    dr_set(DR_GP(1, GP_NOISE), 0);
    dr_set(P_DLY_MIX, 0);
    dr_set(P_REV_MIX, 0);
    dr_set(P_FADE, 0);
    dr_play(1);
    /* Let start fade settle */
    render_blocks(16, NULL, NULL, NULL, NULL);
}

int main(void)
{
    /* 1. All 72 Worlds render finite, non-zero audio and have valid key/Plaits metadata */
    {
        int w, all_fin = 1, all_aud = 1, meta_ok = 1;
        for (w = 0; w < SIL_NPRESETS; w++) {
            float peak = 0.0f;
            int fin = 1;
            int8_t root = sil_world_root_semi(w);
            uint8_t peng = sil_world_plaits_eng(w);
            if (root < -12 || root > 12 || peng >= 16u) meta_ok = 0;
            silence_drones_and_fx();
            sil_init();
            sil_preset(w);
            sil.run = 1;
            render_blocks(sil.tr[0].div >= 5 ? 1050 : (sil.bpm < 65 ? 520 : 96), &peak, NULL, NULL, &fin);
            if (!fin) {
                printf("  world %d (%s) produced non-finite output!\n", w, SIL_PRESET_NAME[w]);
                all_fin = 0;
            }
            if (peak < 1e-4f) {
                printf("  world %d (%s) was silent (peak=%g)!\n", w, SIL_PRESET_NAME[w], (double)peak);
                all_aud = 0;
            }
        }
        check("all 72 Worlds have valid key/Plaits metadata", meta_ok);
        check("all 72 Worlds render finite audio", all_fin);
        check("all 72 Worlds produce audible output", all_aud);
    }

    /* 2. All 24 Motif Voices: audible, balanced, finite, and zero-DC on Reese/Chip/Acid */
    {
        int v, fin_ok = 1, aud_ok = 1, dc_ok = 1;
        float min_rms = 1e9f, max_rms = 0.0f;
        for (v = 0; v < SIL_NVOICES; v++) {
            float peak = 0.0f, rms = 0.0f, mean = 0.0f;
            int fin = 1;
            silence_drones_and_fx();
            sil_init();
            sil.run = 0;
            sil.m_voice = (uint8_t)v;
            sil.m_level = 90;
            sil.m_tone = 65;
            sil.m_decay = 60;
            sil.p_level = 0;
            sil.b_level = 0;
            sil.lay_mute = (uint8_t)((1u << SIL_LAY_DRONE) | (1u << SIL_LAY_DRUMS) | (1u << SIL_LAY_BASS));
            sil_trig_motif(0, 0.9f);
            render_blocks(24, &peak, &rms, &mean, &fin);
            if (!fin) fin_ok = 0;
            if (rms < 0.01f || peak > 0.999f) {
                printf("  voice %d (%s) out of range: peak=%.4f rms=%.4f\n", v, SIL_VOICE_NAME[v], (double)peak, (double)rms);
                aud_ok = 0;
            }
            if (rms < min_rms) min_rms = rms;
            if (rms > max_rms) max_rms = rms;
            if ((v == SIL_V_REESE || v == SIL_V_CHIP || v == SIL_V_ACID) && fabsf(mean) > 0.03f) {
                printf("  voice %d (%s) DC offset too high: %.4f\n", v, SIL_VOICE_NAME[v], (double)mean);
                dc_ok = 0;
            }
        }
        printf("  24-voice RMS range: min=%.4f max=%.4f ratio=%.2f\n",
               (double)min_rms, (double)max_rms, (double)(max_rms / (min_rms + 1e-6f)));
        check("all 24 motif voices render finite audio", fin_ok);
        check("all 24 motif voices audible and unclipped", aud_ok);
        check("24 motif voices balanced (RMS ratio <= 5.5)", max_rms / (min_rms + 1e-6f) <= 5.5f);
        check("Reese, Chip and Acid voices are zero-DC", dc_ok);
    }

    /* 3. All 13 Drum Kits (including 5 new kits: 909, Trap, DnB, Acoustic, AfroPerc) */
    {
        int k, t, fin_ok = 1, aud_ok = 1, distinct_ok = 1;
        float sig[SIL_NKITS][4];
        memset(sig, 0, sizeof sig);
        for (k = 0; k < SIL_NKITS; k++) {
            for (t = 0; t < 4; t++) {
                float peak = 0.0f, rms = 0.0f;
                int fin = 1;
                silence_drones_and_fx();
                sil_init();
                sil.run = 0;
                sil.p_kit = (uint8_t)k;
                sil.p_level = 95;
                sil.p_tone = 55;
                sil.p_decay = 50;
                sil.m_level = 0;
                sil.b_level = 0;
                sil_trig_perc(t + 1, 0, 0.95f);
                render_blocks(12, &peak, &rms, NULL, &fin);
                if (!fin) fin_ok = 0;
                if (peak < 0.02f) {
                    printf("  kit %d (%s) tr %d quiet: peak=%.4f\n", k, SIL_KIT_NAME[k], t + 1, (double)peak);
                    aud_ok = 0;
                }
                sig[k][t] = rms;
            }
        }
        /* Check the 5 new kits (8..12) are distinct from LoFi Tape (0) */
        for (k = 8; k < SIL_NKITS; k++) {
            float diff = 0.0f;
            for (t = 0; t < 4; t++) diff += fabsf(sig[k][t] - sig[0][t]);
            if (diff < 0.002f) {
                printf("  new kit %d (%s) identical to LoFi Tape!\n", k, SIL_KIT_NAME[k]);
                distinct_ok = 0;
            }
        }
        check("all 13 drum kits render finite audio", fin_ok);
        check("all 13 drum kits (x4 tracks) produce audible hits", aud_ok);
        check("5 new drum kits (909/Trap/DnB/Acoustic/Afro) distinct", distinct_ok);
    }

    /* 4. Master Live FX: pop-free LP<->HP switch and free-running Pump when !sil.run */
    {
        float max_delta = 0.0f, prev = 0.0f;
        int fin = 1, b, i;
        silence_drones_and_fx();
        sil_init();
        sil.run = 0;
        sil.m_voice = SIL_V_ANALOG3;
        sil.m_level = 85;
        sil.m_decay = 90;
        sil.fx_filt = -35;
        sil.fx_reso = 50;
        sil_trig_motif(0, 0.9f);
        for (b = 0; b < 12; b++) {
            if (b == 6) sil.fx_filt = 35;      /* abrupt LP -> HP flip */
            dr_render(out_buf, 256, 4096u);
            for (i = 0; i < 256; i++) {
                float x = (float)out_buf[2 * i] / FS;
                if (!isfinite(x)) fin = 0;
                if (b >= 6) {
                    float d = fabsf(x - prev);
                    if (d > max_delta) max_delta = d;
                }
                prev = x;
            }
        }
        check("Master Live FX LP<->HP flip is finite and pop-free", fin && max_delta < 0.45f);

        /* Free-running Pump while !sil.run must actually modulate output amplitude */
        silence_drones_and_fx();
        sil_init();
        sil.run = 0;
        sil.bpm = 128;
        sil.m_voice = SIL_V_CHOIR;
        sil.m_level = 90;
        sil.m_decay = 100;
        sil.fx_pump = 90;
        sil_trig_motif(0, 0.95f);
        float min_blk = 1e9f, max_blk = 0.0f;
        for (b = 0; b < 90; b++) {
            float rms = 0.0f;
            render_blocks(1, NULL, &rms, NULL, &fin);
            if (b >= 6) {
                if (rms < min_blk) min_blk = rms;
                if (rms > max_blk) max_blk = rms;
            }
        }
        check("Master Live FX Pump runs freely when !sil.run", fin && max_blk > min_blk * 1.4f);
    }

    /* 5. SIL_LAY_BASS mute silences Bassline cleanly */
    {
        float rms_on = 0.0f, rms_off = 0.0f;
        int fin = 1;
        silence_drones_and_fx();
        sil_init();
        sil_preset(36);                        /* Synthwave: driving bassline */
        sil.run = 1;
        /* Mute Drone, Drums, Synth (Motif), keep ONLY Bass! */
        sil.lay_mute = (uint8_t)((1u << SIL_LAY_DRONE) | (1u << SIL_LAY_DRUMS) | (1u << SIL_LAY_SYNTH));
        render_blocks(48, NULL, &rms_on, NULL, &fin);
        /* Now mute Bass too (let 8 blocks smooth-fade out, then verify silence) */
        sil.lay_mute |= (uint8_t)(1u << SIL_LAY_BASS);
        render_blocks(8, NULL, NULL, NULL, NULL);
        render_blocks(48, NULL, &rms_off, NULL, &fin);
        printf("  SIL_LAY_BASS solo RMS=%.4f muted RMS=%.4f\n", (double)rms_on, (double)rms_off);
        check("SIL_LAY_BASS isolates & mutes bassline cleanly", fin && rms_on > 0.01f && rms_off < 0.005f);
    }

    printf("sillage: %s\n", bad ? "FAILED" : "all ok");
    return bad != 0;
}
