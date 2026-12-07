/* SPDX-License-Identifier: GPL-3.0-only */
/* The textures' own sounds (the bed FM_BED_TEX; its style FM_TEX_*), each made from noise and sines as it goes, no
 * recording but the frogs': laid with the other beds (wind, water, rain) a scene's Texture list combines them.
 *   thunder  a storm's: now and then (12..40 s) a low roll of brown noise, a crack at its start, dying over 3..6 s
 *   waves    the sea: two swells a side, out of step (8..13 s each), the noise opening as a wave rises and breaks
 *   birds    a rainforest's: phrases of chirps and whistles (2..8 notes, up or down), from here and there
 *   frogs    a marsh's: a chorus of peepers (short rising chirps, each on its own beat) and the recorded frogs' calls
 *   city     far traffic (a rumble, cars passing from one side to the other), a horn now and then, a hum
 *   vinyl    a record's crackle and pops, its hiss, a soft tick each turn (33 1/3), a low rumble
 *   static   a radio between stations: a band of noise that flutters and wanders, crackle, a faint whistle
 *   rumble   deep water or a cave: the lowest noise, breathing slowly; now and then a muffled boom
 *   drips    a cave's: a drop every so often, a plip and its echoes
 *   crickets a summer night's: each cricket its own chirp (three quick pulses ~4.5 kHz) on its own beat
 * Included by bed.c (noise1, noise2, urand, svf_bp, svf_f, shot_start). */
#define TX_NB 4                                     /* birds: phrases at once */
#define TX_NP 6                                     /* peepers */
#define TX_NC 3                                     /* cars */
static struct {
    float br[2], brl[2], lp[2], lp2[2];             /* brown noise a side, its low pass; low passes */
    float pk[2][3];                                 /* pink (Kellet) */
    float env, dg, crack, roll_pan;                 /* thunder: the roll, its decay, the crack; where */
    int32_t next;                                   /* blocks to the next event (each style its own use) */
    struct {
        float ph, per, a;                           /* a wave: where in it, its length (blocks), its height */
    } wv[2];
    struct {
        float ph, f, df, g, dg, pl, pr;
        int32_t notes, len, gap, t;                 /* notes left; a note's length, the gap, where in it (samples) */
        float base, sweep;
    } bird[TX_NB];
    struct {
        float ph, f, g, t, per, pl, pr;
    } peep[TX_NP];
    int32_t frog_next;
    struct {
        float t, dur, g, pan0, pan1, f;
        svf_t s[2];
    } car[TX_NC];
    float horn_t, horn_dur, horn_ph1, horn_ph2, horn_pan, hum_ph;
    float crk_l, crk_r, turn;                       /* vinyl: the clicks ringing, a side; the turn (samples) */
    float st_f, st_g, st_w, wh_ph, wh_f;            /* static: its band, its flutter, the whistle */
    svf_t ss[2], ms[2];
    struct {
        float ph, f, g, pl, pr;
        int32_t echo, wait;                         /* echoes to come, samples to the next */
    } drip[3];
} tx;

static inline float tx_pink(int c, float w)
{
    float *p = tx.pk[c];
    p[0] = 0.99765f * p[0] + w * 0.0990460f;
    p[1] = 0.96300f * p[1] + w * 0.2965164f;
    p[2] = 0.57000f * p[2] + w * 1.0526913f;
    return (p[0] + p[1] + p[2] + w * 0.1848f) * 0.25f;
}
static inline float tx_brown(int c, float w)        /* a leaky integral (its very lowest taken out) */
{
    tx.br[c] = 0.997f * tx.br[c] + 0.03f * w;
    tx.brl[c] += 0.0015f * (tx.br[c] - tx.brl[c]);
    return (tx.br[c] - tx.brl[c]) * 2.0f;
}
static inline float tx_pan_l(float p) { return 1.41421356f * fm_sin_turns(0.25f - 0.25f * p); }
static inline float tx_pan_r(float p) { return 1.41421356f * fm_sin_turns(0.25f * p); }

static const float TX_GAIN[FM_NTEX] = {0.0f, 1.0f, 0.14f, 0.6f, 0.35f, 0.056f, 0.19f, 0.35f, 0.1f, 1.0f, 1.0f};   /* (each about
                                                                      * the other beds' loudness at 100: the host) */
static void tex_render(float *ml, float *mr, float lv0, int style)
{
    const float BPS = FM_SR / (float)BLK;
    int k, i;
    float lv;
    if (lv0 < 1e-4f || style <= 0 || style >= FM_NTEX)
        return;
    lv = lv0 * TX_GAIN[style];
    switch (style) {
    case FM_TEX_THUNDER:
        if (--tx.next <= 0) {                       /* a roll */
            tx.next = (int32_t)((12.0f + 28.0f * urand()) * BPS);
            tx.env = 0.4f + 0.6f * urand();
            tx.dg = fm_expf(-1.0f / ((3.0f + 3.0f * urand()) * FM_SR / 3.0f));
            tx.crack = tx.env * 0.8f;
            tx.roll_pan = urand();
        }
        for (k = 0; k < BLK; k++) {
            float l = tx_brown(0, noise1()), r, c;
            r = tx_brown(1, noise2());
            tx.lp[0] += 0.02f * (l - tx.lp[0]);    /* (~150 Hz) */
            tx.lp[1] += 0.02f * (r - tx.lp[1]);
            c = tx.crack * svf_bp(&tx.ss[0], noise1(), svf_f(900.0f), 0.8f);
            tx.crack *= 0.9997f;
            ml[k] += lv * (tx.env * 2.2f * tx.lp[0] * tx_pan_l(tx.roll_pan) + 0.25f * c);
            mr[k] += lv * (tx.env * 2.2f * tx.lp[1] * tx_pan_r(tx.roll_pan) + 0.25f * c);
            tx.env *= tx.dg;
        }
        return;
    case FM_TEX_WAVES:
        for (i = 0; i < 2; i++) {
            if (tx.wv[i].per < 1.0f || tx.wv[i].ph >= 1.0f) {   /* a new wave */
                tx.wv[i].ph = 0.0f;
                tx.wv[i].per = (8.0f + 5.0f * urand()) * BPS;
                tx.wv[i].a = 0.5f + 0.5f * urand();
            }
            tx.wv[i].ph += 1.0f / tx.wv[i].per;
        }
        {
            float e[2], c[2];
            for (i = 0; i < 2; i++) {               /* up slowly, breaking at 60 %, then down */
                float p = tx.wv[i].ph;
                e[i] = p < 0.6f ? 0.15f + 0.85f * (p / 0.6f) * (p / 0.6f) : 0.15f + 0.85f * fm_expf(-(p - 0.6f) * 7.0f);
                e[i] *= tx.wv[i].a;
                c[i] = 0.03f + 0.25f * e[i];       /* (the low pass opening: ~200 Hz .. ~2 kHz) */
            }
            for (k = 0; k < BLK; k++) {
                float l = tx_pink(0, noise1()), r = tx_pink(1, noise2());
                tx.lp[0] += c[0] * (l - tx.lp[0]);
                tx.lp[1] += c[1] * (r - tx.lp[1]);
                ml[k] += lv * 1.6f * e[0] * tx.lp[0];
                mr[k] += lv * 1.6f * e[1] * tx.lp[1];
            }
        }
        return;
    case FM_TEX_BIRDS:
        if (--tx.next <= 0) {                       /* a phrase begins, if a bird is free */
            tx.next = (int32_t)((0.4f + 2.4f * urand()) * BPS);
            for (i = 0; i < TX_NB; i++)
                if (tx.bird[i].notes <= 0) {
                    float p = urand(), u = urand();
                    tx.bird[i].notes = 2 + (int32_t)(6.0f * urand());
                    tx.bird[i].base = (1800.0f + 3200.0f * urand()) / FM_SR;
                    tx.bird[i].sweep = u < 0.4f ? 1.00004f : u < 0.8f ? 0.99996f : 1.0f;   /* up, down, held */
                    tx.bird[i].len = (int32_t)((0.04f + 0.1f * urand()) * FM_SR);
                    tx.bird[i].gap = (int32_t)((0.05f + 0.13f * urand()) * FM_SR);
                    tx.bird[i].t = 0;
                    tx.bird[i].pl = tx_pan_l(p);
                    tx.bird[i].pr = tx_pan_r(p);
                    tx.bird[i].g = (0.25f + 0.75f * urand()) * (0.4f + 0.6f * urand());
                    tx.bird[i].f = tx.bird[i].base;
                    break;
                }
        }
        for (i = 0; i < TX_NB; i++) {
            if (tx.bird[i].notes <= 0)
                continue;
            for (k = 0; k < BLK; k++) {
                int32_t t = tx.bird[i].t;
                if (t < tx.bird[i].len) {          /* a note: up in 3 ms, down to its end */
                    float a = fm_minf(1.0f, (float)t / 130.0f) * (1.0f - (float)t / (float)tx.bird[i].len),
                          y = a * fm_sin_turns(tx.bird[i].ph) * tx.bird[i].g * 0.35f;
                    tx.bird[i].ph += tx.bird[i].f;
                    if (tx.bird[i].ph >= 1.0f)
                        tx.bird[i].ph -= 1.0f;
                    tx.bird[i].f *= tx.bird[i].sweep;
                    ml[k] += lv * y * tx.bird[i].pl;
                    mr[k] += lv * y * tx.bird[i].pr;
                }
                if (++tx.bird[i].t >= tx.bird[i].len + tx.bird[i].gap) {   /* the next note, a little apart */
                    tx.bird[i].t = 0;
                    tx.bird[i].f = tx.bird[i].base * (0.9f + 0.2f * urand());
                    if (--tx.bird[i].notes <= 0)
                        break;
                }
            }
        }
        return;
    case FM_TEX_FROGS:
        for (i = 0; i < TX_NP; i++) {
            if (tx.peep[i].per < 1.0f) {            /* (a peeper's beat, its own: 0.6 .. 1.2 s) */
                float p = urand();
                tx.peep[i].per = (0.6f + 0.6f * urand()) * FM_SR;
                tx.peep[i].t = urand() * tx.peep[i].per;
                tx.peep[i].g = 0.3f + 0.7f * urand();
                tx.peep[i].pl = tx_pan_l(p);
                tx.peep[i].pr = tx_pan_r(p);
            }
            for (k = 0; k < BLK; k++) {
                float t = tx.peep[i].t;
                if (t < 0.12f * FM_SR) {           /* a peep: ~2.9 kHz rising a little, 120 ms */
                    float a = fm_minf(1.0f, t / 300.0f) * (1.0f - t / (0.12f * FM_SR)), y;
                    if (t < 1.0f)
                        tx.peep[i].f = (2600.0f + 600.0f * urand()) / FM_SR;
                    y = a * fm_sin_turns(tx.peep[i].ph) * tx.peep[i].g * 0.12f;
                    tx.peep[i].ph += tx.peep[i].f;
                    if (tx.peep[i].ph >= 1.0f)
                        tx.peep[i].ph -= 1.0f;
                    tx.peep[i].f *= 1.000012f;
                    ml[k] += lv * y * tx.peep[i].pl;
                    mr[k] += lv * y * tx.peep[i].pr;
                }
                tx.peep[i].t += 1.0f;
                if (tx.peep[i].t >= tx.peep[i].per)
                    tx.peep[i].t -= tx.peep[i].per * (0.95f + 0.1f * urand());
            }
        }
        if (--tx.frog_next <= 0) {                  /* a recorded frog, somewhere in the marsh */
            tx.frog_next = (int32_t)((0.8f + 3.0f * urand()) * BPS);
            shot_start(FM_NSHOT - 1 - (int)(urand() * 2.0f), (int)(urand() * (float)ZN_FROG_N) % ZN_FROG_N,
                       (int)(12.0f + 30.0f * lv0), (int)(127.0f * urand()), 0.8f + 0.4f * urand());
        }
        return;
    case FM_TEX_CITY:
        if (--tx.next <= 0) {                       /* a car passing (from one side to the other) */
            tx.next = (int32_t)((2.5f + 6.0f * urand()) * BPS);
            for (i = 0; i < TX_NC; i++)
                if (tx.car[i].t >= tx.car[i].dur) {
                    tx.car[i].t = 0.0f;
                    tx.car[i].dur = (4.0f + 4.0f * urand()) * FM_SR;
                    tx.car[i].g = 0.3f + 0.7f * urand();
                    tx.car[i].pan0 = urand() < 0.5f ? 0.0f : 1.0f;
                    tx.car[i].pan1 = 1.0f - tx.car[i].pan0;
                    tx.car[i].f = svf_f(300.0f + 500.0f * urand());
                    break;
                }
        }
        if (tx.horn_t >= tx.horn_dur && urand() < 1.0f / (25.0f * BPS)) {   /* a horn, far off (every ~25 s) */
            tx.horn_t = 0.0f;
            tx.horn_dur = (0.25f + 0.5f * urand()) * FM_SR;
            tx.horn_pan = urand();
        }
        for (k = 0; k < BLK; k++) {
            float l = tx_brown(0, noise1()), r = tx_brown(1, noise2()), cl = 0.0f, cr = 0.0f, h = 0.0f;
            tx.lp[0] += 0.04f * (l - tx.lp[0]);    /* the traffic's rumble (~300 Hz down) */
            tx.lp[1] += 0.04f * (r - tx.lp[1]);
            for (i = 0; i < TX_NC; i++)
                if (tx.car[i].t < tx.car[i].dur) {
                    float p = tx.car[i].t / tx.car[i].dur, e = fm_sin_pi(p), pan = tx.car[i].pan0 + (tx.car[i].pan1 - tx.car[i].pan0) * p,
                          y = svf_bp(&tx.car[i].s[0], noise1(), tx.car[i].f, 0.7f) * e * e * tx.car[i].g;
                    cl += y * tx_pan_l(pan);
                    cr += y * tx_pan_r(pan);
                    tx.car[i].t += 1.0f;
                }
            if (tx.horn_t < tx.horn_dur) {         /* two tones, a third apart, a little reedy */
                float e = fm_minf(1.0f, tx.horn_t / 400.0f) * fm_minf(1.0f, (tx.horn_dur - tx.horn_t) / 800.0f);
                h = e * (fm_sin_turns(tx.horn_ph1) + 0.3f * fm_sin_turns(3.0f * tx.horn_ph1) + fm_sin_turns(tx.horn_ph2)) * 0.05f;
                tx.horn_ph1 += 349.0f / FM_SR;
                tx.horn_ph2 += 440.0f / FM_SR;
                if (tx.horn_ph1 >= 1.0f)
                    tx.horn_ph1 -= 1.0f;
                if (tx.horn_ph2 >= 1.0f)
                    tx.horn_ph2 -= 1.0f;
                tx.horn_t += 1.0f;
            }
            tx.hum_ph += 120.0f / FM_SR;
            if (tx.hum_ph >= 1.0f)
                tx.hum_ph -= 1.0f;
            {
                float m = 0.02f * fm_sin_turns(tx.hum_ph) + 0.06f * svf_bp(&tx.ms[0], tx_pink(0, noise1()), svf_f(900.0f), 1.2f);
                ml[k] += lv * (1.6f * tx.lp[0] + 0.5f * cl + h * tx_pan_l(tx.horn_pan) + m);
                mr[k] += lv * (1.6f * tx.lp[1] + 0.5f * cr + h * tx_pan_r(tx.horn_pan) + m);
            }
        }
        return;
    case FM_TEX_VINYL:
        for (k = 0; k < BLK; k++) {
            float u = urand(), hiss, rum;
            if (u < 14.0f / FM_SR) {               /* a click: mostly tiny, now and then a pop */
                float a = urand(), s = urand() < 0.5f ? -1.0f : 1.0f;
                a = a * a * a * 0.9f;
                if (urand() < 0.5f)
                    tx.crk_l += s * a;
                else
                    tx.crk_r += s * a;
            }
            tx.turn += 1.0f;
            if (tx.turn >= 1.8f * FM_SR) {         /* (a turn of the record: a soft tick) */
                tx.turn = 0.0f;
                tx.crk_l += 0.12f;
                tx.crk_r += 0.12f;
            }
            hiss = 0.05f * tx_pink(0, noise1());
            rum = tx_brown(1, noise2());
            tx.lp[1] += 0.004f * (rum - tx.lp[1]);
            ml[k] += lv * (tx.crk_l + hiss + 0.8f * tx.lp[1]);
            mr[k] += lv * (tx.crk_r + hiss + 0.8f * tx.lp[1]);
            tx.crk_l *= -0.55f;                    /* (a click rings for a few samples: high, short) */
            tx.crk_r *= -0.55f;
        }
        return;
    case FM_TEX_STATIC:
        tx.st_w += (urand() - 0.5f) * 0.02f;        /* the band wandering, the flutter */
        tx.st_w = fm_clampf(tx.st_w, -0.4f, 0.4f);
        tx.st_f = svf_f(2000.0f * fm_exp2f(tx.st_w));
        tx.st_g += (0.3f + 0.7f * urand() - tx.st_g) * 0.2f;
        if (--tx.next <= 0) {                       /* a whistle drifting in, faint */
            tx.next = (int32_t)((6.0f + 10.0f * urand()) * BPS);
            tx.wh_f = (800.0f + 1500.0f * urand()) / FM_SR;
        }
        for (k = 0; k < BLK; k++) {
            float l = svf_bp(&tx.ss[0], noise1(), tx.st_f, 0.5f), r = svf_bp(&tx.ss[1], noise2(), tx.st_f, 0.5f), w;
            if (urand() < 30.0f / FM_SR)
                tx.crk_l += (urand() - 0.5f) * 0.6f;
            tx.wh_ph += tx.wh_f;
            if (tx.wh_ph >= 1.0f)
                tx.wh_ph -= 1.0f;
            tx.wh_f *= 0.999999f;
            w = 0.015f * fm_sin_turns(tx.wh_ph);
            ml[k] += lv * (0.5f * tx.st_g * l + tx.crk_l + w);
            mr[k] += lv * (0.5f * tx.st_g * r + tx.crk_l + w);
            tx.crk_l *= -0.5f;
        }
        return;
    case FM_TEX_RUMBLE:
        if (--tx.next <= 0) {                       /* a muffled boom now and then */
            tx.next = (int32_t)((10.0f + 20.0f * urand()) * BPS);
            tx.env = 0.6f + 0.4f * urand();
        }
        tx.st_w += (urand() - 0.5f) * 0.004f;       /* (breathing) */
        tx.st_w = fm_clampf(tx.st_w, 0.3f, 1.0f);
        for (k = 0; k < BLK; k++) {
            float l = tx_brown(0, noise1()), r = tx_brown(1, noise2());
            tx.lp[0] += 0.012f * (l - tx.lp[0]);
            tx.lp[1] += 0.012f * (r - tx.lp[1]);
            tx.lp2[0] += 0.05f * (tx.lp[0] - tx.lp2[0]);
            ml[k] += lv * (2.5f * tx.st_w * tx.lp[0] + 3.0f * tx.env * tx.lp2[0]);
            mr[k] += lv * (2.5f * tx.st_w * tx.lp[1] + 3.0f * tx.env * tx.lp2[0]);
            tx.env *= 0.99993f;
        }
        return;
    case FM_TEX_DRIPS:
        if (--tx.next <= 0) {                       /* a drop, somewhere in the cave */
            tx.next = (int32_t)((0.4f + 1.8f * urand()) * BPS);
            for (i = 0; i < 3; i++)
                if (tx.drip[i].echo <= 0) {
                    float p = urand();
                    tx.drip[i].f = (900.0f + 1800.0f * urand()) / FM_SR;
                    tx.drip[i].echo = 3;
                    tx.drip[i].wait = 0;
                    tx.drip[i].g = 0.25f + 0.25f * urand();
                    tx.drip[i].pl = tx_pan_l(p);
                    tx.drip[i].pr = tx_pan_r(p);
                    break;
                }
        }
        for (i = 0; i < 3; i++) {
            if (tx.drip[i].echo <= 0)
                continue;
            for (k = 0; k < BLK; k++) {
                int32_t t = tx.drip[i].wait;
                if (t >= 0 && t < 2600) {          /* a plip: its pitch rising as it dies (~60 ms) */
                    float a = fm_expf(-(float)t / 600.0f), y = a * fm_sin_turns(tx.drip[i].ph) * tx.drip[i].g;
                    if (t == 0)
                        tx.drip[i].ph = 0.0f;
                    tx.drip[i].ph += tx.drip[i].f * (1.0f + (float)t * 0.0003f);
                    if (tx.drip[i].ph >= 1.0f)
                        tx.drip[i].ph -= 1.0f;
                    ml[k] += lv * y * tx.drip[i].pl;
                    mr[k] += lv * y * tx.drip[i].pr;
                }
                if (++tx.drip[i].wait >= 7000) {   /* its echo off the walls (~160 ms on), softer, the other side */
                    float s = tx.drip[i].pl;
                    tx.drip[i].wait = 0;
                    tx.drip[i].g *= 0.45f;
                    tx.drip[i].pl = tx.drip[i].pr;
                    tx.drip[i].pr = s;
                    if (--tx.drip[i].echo <= 0)
                        break;
                }
            }
        }
        return;
    case FM_TEX_CRICKETS:
        for (i = 0; i < TX_NP; i++) {
            if (tx.peep[i].per < 1.0f) {            /* (a cricket's beat, its own: 0.45 .. 0.8 s; its pitch) */
                float p = urand();
                tx.peep[i].per = (0.45f + 0.35f * urand()) * FM_SR;
                tx.peep[i].t = urand() * tx.peep[i].per;
                tx.peep[i].g = 0.3f + 0.7f * urand();
                tx.peep[i].f = (4200.0f + 700.0f * urand()) / FM_SR;
                tx.peep[i].pl = tx_pan_l(p);
                tx.peep[i].pr = tx_pan_r(p);
            }
            for (k = 0; k < BLK; k++) {
                float t = tx.peep[i].t;
                if (t < 0.075f * FM_SR) {          /* three pulses of 18 ms, 25 ms apart */
                    float u = t - (float)(int)(t / (0.025f * FM_SR)) * (0.025f * FM_SR), a = u < 0.018f * FM_SR ? fm_sin_pi(u / (0.018f * FM_SR)) : 0.0f,
                          y = a * fm_sin_turns(tx.peep[i].ph) * tx.peep[i].g * 0.08f;
                    ml[k] += lv * y * tx.peep[i].pl;
                    mr[k] += lv * y * tx.peep[i].pr;
                }
                tx.peep[i].ph += tx.peep[i].f;
                if (tx.peep[i].ph >= 1.0f)
                    tx.peep[i].ph -= 1.0f;
                tx.peep[i].t += 1.0f;
                if (tx.peep[i].t >= tx.peep[i].per)
                    tx.peep[i].t -= tx.peep[i].per;
            }
        }
        return;
    default:
        return;
    }
}
