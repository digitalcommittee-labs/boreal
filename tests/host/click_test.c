/* SPDX-License-Identifier: GPL-3.0-only */
/* The click regression test (docs/research/04): a held pad while the level and cutoff
 * change, a voice steal and a note off go by. A click is a sample-to-sample jump far above what the
 * waveform's own slope allows: |x[i] - x[i-1]| > 8 x the RMS of the differences over the previous 50 ms.
 * Built with -DFM_NO_SMOOTH the engine jumps instead of gliding and this test must fail (run_tests.sh
 * proves that once). */
#include <string.h>
#include <stdlib.h>
#include "tu.h"
#include "../../firmware/src/dsp/fumi.c"

void fm_midi_out(uint32_t st, uint32_t d1, uint32_t d2) { (void)st; (void)d1; (void)d2; }

static float buf[8 * 44100];
static int32_t blk[2 * 256];
static int pos;
static void run(int n)
{
    int i, k;
    for (i = 0; i < n; i += 256) {
        fm_render(blk, 256, 4096);
        for (k = 0; k < 256; k++)
            buf[pos++] = (float)blk[2 * k] / 8388608.0f;
    }
}

static int clicks(int from, int to, const char *what)
{
    int i, n = 0, w = 2205;
    double acc = 0;
    for (i = from + 1; i < from + w; i++)
        acc += ((double)buf[i] - buf[i - 1]) * ((double)buf[i] - buf[i - 1]);
    for (i = from + w; i < to; i++) {
        double d = (double)buf[i] - buf[i - 1], old = (double)buf[i - w + 1] - buf[i - w], rms = sqrt(acc / w);
        if (fabs(d) > 8.0 * rms && fabs(d) > 2e-3) {
            if (n < 3)
                printf("       click at %d (%s): jump %.4f, rms %.5f\n", i, what, d, rms);
            n++;
        }
        acc += d * d - old * old;
        if (acc < 0)
            acc = 0;
    }
    return n;
}

int main(void)
{
    int i, start, total = 0;
    fm_init();
    fm_set(P_REVERB, 0);
    fm_set(P_LEVEL, 70);
    fm_part_patch(2, ZN_SOFT_PAD);                 /* a held pad (Boreal's voices: the koto's keys are gone) */
    fm_part_patch(1, ZN_DEEP_PAD);
    run(2048);
    fm_voice(FM_VOICE_ID, 2, 0.0f, 100, 64, 0);
    run(8192);

    start = pos;
    fm_set(P_LEVEL, 20);
    run(8192);
    fm_set(P_LEVEL, 70);
    run(8192);
    total += clicks(start, pos, "level change");

    start = pos;
    fm_part_cutoff(2, 30);
    run(8192);
    fm_part_cutoff(2, 100);
    run(8192);
    total += clicks(start, pos, "cutoff change");

    start = pos;
    for (i = 1; i <= FM_NVOICE; i++)               /* fill the voices (the pad holds one), then one more: a steal */
        fm_voice(FM_VOICE_ID + i, 1, 100.0f * (float)(i % 12), 90, 64, 0);
    run(44100);
    fm_voice(FM_VOICE_ID + FM_NVOICE + 1, 1, 700.0f, 90, 64, 0);
    run(8192);
    total += clicks(start, pos, "voice steal");

    start = pos;                                   /* the held pad's own note again: the same voice taken, mid-swing */
    for (i = 1; i <= FM_NVOICE + 1; i++)
        fm_voice_off(FM_VOICE_ID + i);
    run(44100);
    fm_voice(FM_VOICE_ID, 2, 700.0f, 120, 64, 0);
    run(8192);
    total += clicks(start, pos, "retrigger");

    start = pos;
    fm_voice_off(FM_VOICE_ID);
    run(16384);
    total += clicks(start, pos, "note off");

    CHECK("no clicks through level, cutoff, steal, retrigger and note off", total == 0);
    return tu_done("click");
}
