/* SPDX-License-Identifier: GPL-3.0-only */
/* Calls: animals heard across a lake, synthesized (no recordings of these: Boreal's and Automne's Wild page).
 *   the loon   its wail: a pure, hollow voice rising in three notes, sliding between, a slow vibrato at the end;
 *              or its tremolo (the "laugh"): the voice wavering fast
 *   the wolf   a howl: rising from a breath, holding, sliding slowly down and away, breathy, with vibrato; a second
 *              wolf answering a little later, higher (the scene asks for two)
 *   the frog   the bullfrog's "jug-o-rum": a low pulse train (~100 Hz) through a throat formant, a short "jug" and a
 *              longer "rum", wobbling (the scene asks for two or three, a second apart)
 * Each call: a voice of its own, its pitch and loudness drawn from a contour over its life (u, 0..1); three at once.
 * Bounded loops; the render's own block (BLK). (Included by bed.c: noise1, svf.) */
#define CALL_N 3
static struct {
    int kind;                                   /* FM_CALL_* */
    int32_t n, len, wait;                       /* samples done, its length, samples before it starts */
    float ph, f0, g, pl, pr, vib, var;          /* phase (turns); base pitch (Hz); its loudness; pan; its vibrato's
                                                 * phase; a variant (the loon's tremolo, ...) */
    int stop;                                   /* let go (a scene's Stop, its leave): fading out in ~10 ms */
    float g_was, dph_was;                       /* last block's gain and pitch: each block glides from them, sample
                                                 * by sample (a step a block is heard as a crackle) */
    svf_t s1, s2;
} call[CALL_N];

static void call_start(int kind, int vel, int pan, float f0, float delay_s, float var)
{
    int i;
    for (i = 0; i < CALL_N; i++)                /* a free voice (none: this call is let go, never one cut short:
                                                 * a click) */
        if (call[i].n >= call[i].len && call[i].wait <= 0)
            break;
    if (i >= CALL_N)
        return;
    call[i].n = call[i].len = 0;
    call[i].stop = 0;
    call[i].g_was = 0.0f;
    call[i].dph_was = -1.0f;
    call[i].ph = call[i].vib = 0.0f;
    call[i].s1.lp = call[i].s1.bp = call[i].s2.lp = call[i].s2.bp = 0.0f;
    call[i].kind = kind;
    call[i].f0 = f0;
    call[i].var = var;
    call[i].wait = (int32_t)(delay_s * FM_SR);
    call[i].g = (float)(vel < 1 ? 1 : vel > 127 ? 127 : vel) * (1.0f / 127.0f);
    {
        float p = (float)(pan < 0 ? 0 : pan > 127 ? 127 : pan) * (1.0f / 127.0f);
        call[i].pl = 1.41421356f * fm_sin_turns(0.25f - 0.25f * p);
        call[i].pr = 1.41421356f * fm_sin_turns(0.25f * p);
    }
    call[i].len = (int32_t)(FM_SR * (kind == FM_CALL_LOON ? (var > 0.5f ? 1.6f : 4.2f)
                                     : kind == FM_CALL_WOLF ? 5.0f : 0.85f));
}
/* a call from the scene: its kind; the pieces of it (a second wolf, the frog's croaks) the synth adds itself */
static void calls_go(int kind, int vel, int pan)
{
    float r = urand();
    if (kind == FM_CALL_LOON)
        call_start(kind, vel, pan, 640.0f + 120.0f * r, 0.0f, urand() < 0.3f ? 1.0f : 0.0f);
    else if (kind == FM_CALL_WOLF) {
        call_start(kind, vel, pan, 300.0f + 60.0f * r, 0.0f, 0.0f);
        if (urand() < 0.6f)                     /* (another answers, higher, from elsewhere) */
            call_start(kind, vel * 2 / 3, 127 - pan, 360.0f + 80.0f * urand(), 1.2f + 1.5f * urand(), 1.0f);
    } else if (kind == FM_CALL_FROG) {
        int n = 2 + (urand() < 0.5f), j;
        float f = 92.0f + 20.0f * r;
        for (j = 0; j < n && j < CALL_N; j++)
            call_start(kind, vel - 10 * j, pan, f * (1.0f - 0.02f * (float)j), 1.05f * (float)j, (float)j);
    }
}

static float call_lerp(float a, float b, float u) { return a + (b - a) * (u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u); }
static float call_ease(float u)
{
    u = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
    return u * u * (3.0f - 2.0f * u);
}

/* the contour: a call's pitch (Hz) and loudness (0..1) at u */
static void call_shape(int i, float u, float *hz, float *amp)
{
    float f = call[i].f0, a;
    if (call[i].kind == FM_CALL_LOON) {
        if (call[i].var > 0.5f) {               /* the tremolo: wavering ~8 times a second, a little rise and fall */
            float w = fm_sin_turns(u * 1.6f * 8.0f);
            *hz = f * 1.25f * (1.0f + 0.06f * w + 0.05f * fm_sin_turns(u * 0.5f));
            a = call_ease(u * 10.0f) * call_ease((1.0f - u) * 6.0f) * (0.75f + 0.25f * w);
        } else {                                /* the wail: three notes, sliding up between them */
            float p = u < 0.28f ? call_lerp(0.92f, 1.0f, call_ease(u / 0.28f))
                      : u < 0.42f ? call_lerp(1.0f, 1.5f, call_ease((u - 0.28f) / 0.14f))
                      : u < 0.85f ? call_lerp(1.5f, 1.56f, (u - 0.42f) / 0.43f)
                                  : call_lerp(1.56f, 1.38f, call_ease((u - 0.85f) / 0.15f));
            *hz = f * p * (1.0f + (0.004f + 0.01f * u) * fm_sin_turns(call[i].vib));
            a = call_ease(u * 7.0f) * call_ease((1.0f - u) * 5.0f) *
                (1.0f - 0.45f * call_ease(1.0f - fm_fabsf(u - 0.3f) * 25.0f));   /* (a soft dip between its notes) */
        }
    } else if (call[i].kind == FM_CALL_WOLF) {  /* a breath, up, holding, then sliding down and away */
        float p = u < 0.16f ? call_lerp(1.0f, 1.62f, call_ease(u / 0.16f))
                  : u < 0.7f ? call_lerp(1.62f, 1.5f, (u - 0.16f) / 0.54f)
                             : call_lerp(1.5f, 0.95f, call_ease((u - 0.7f) / 0.3f));
        *hz = f * p * (1.0f + 0.009f * call_ease((u - 0.2f) * 3.0f) * fm_sin_turns(call[i].vib));
        a = call_ease(u * 6.0f) * call_ease((1.0f - u) * 3.5f);
    } else {                                    /* the frog: "jug" (short, strong), a dip, "rum" (longer, falling) */
        *hz = f * (u < 0.2f ? 1.06f : call_lerp(1.0f, 0.92f, (u - 0.2f) / 0.8f));
        a = u < 0.2f ? call_ease(u * 25.0f) * (1.0f - 0.5f * call_ease((u - 0.14f) * 16.0f))
                     : call_ease((u - 0.2f) * 12.0f) * call_ease((1.0f - u) * 4.0f) * 0.9f;
        a *= 0.8f + 0.2f * fm_sin_turns(u * 0.85f * 22.0f);   /* (its throat wobbling) */
    }
    *amp = a;
}

static void calls_render(float *ml, float *mr)
{
    int i, k;
    for (i = 0; i < CALL_N; i++) {
        float hz, amp, g, dph, vr, fb1 = svf_f(260.0f), fb2 = svf_f(520.0f), fbr;
        if (call[i].n >= call[i].len)
            continue;
        if (call[i].stop && (call[i].wait > 0 || call[i].g_was < 1e-5f)) {   /* (let go: still to come, or faded) */
            call[i].n = call[i].len;
            call[i].wait = 0;
            continue;
        }
        k = 0;
        if (call[i].wait > 0) {                 /* (still to come) */
            if (call[i].wait >= BLK) {
                call[i].wait -= BLK;
                continue;
            }
            k = (int)call[i].wait;
            call[i].wait = 0;
        }
        call_shape(i, (float)call[i].n / (float)call[i].len, &hz, &amp);   /* (once a block: smooth enough) */
        vr = call[i].kind == FM_CALL_LOON ? 5.2f : 4.6f;
        call[i].vib += vr * (float)BLK / FM_SR;
        if (call[i].vib >= 1.0f)
            call[i].vib -= 1.0f;
        dph = hz / FM_SR;
        fbr = svf_f(2.0f * hz);
        if (call[i].stop)
            call[i].g *= 0.55f;                     /* (let go: down ~5 dB a block, gliding sample by sample) */
        g = call[i].g * amp * 0.16f;
        {
            float g0 = call[i].g_was, d0 = call[i].dph_was < 0.0f ? dph : call[i].dph_was,
                  gs = (g - g0) * (1.0f / (float)BLK), ds = (dph - d0) * (1.0f / (float)BLK);
            call[i].g_was = g;
            call[i].dph_was = dph;
            g = g0 + gs * (float)k;
            dph = d0 + ds * (float)k;
        for (; k < BLK && call[i].n < call[i].len; k++, call[i].n++) {
            float y, s = fm_sin_turns(call[i].ph);
            g += gs;
            dph += ds;
            if (call[i].kind == FM_CALL_LOON)       /* hollow: the 2nd and 3rd partials quiet */
                y = s + 0.22f * fm_sin_turns(2.0f * call[i].ph) + 0.07f * fm_sin_turns(3.0f * call[i].ph);
            else if (call[i].kind == FM_CALL_WOLF) {   /* fuller, and its breath (noise at the 2nd partial) */
                y = s + 0.38f * fm_sin_turns(2.0f * call[i].ph) + 0.16f * fm_sin_turns(3.0f * call[i].ph) +
                    0.9f * svf_bp(&call[i].s1, noise1(), fbr, 0.25f);
            } else {                                /* the frog: narrow pulses through its throat (~260 Hz, ~520) */
                float c = 0.5f + 0.5f * fm_sin_turns(call[i].ph + 0.25f), p = c * c;
                p = p * p * p;
                y = 1.6f * svf_bp(&call[i].s1, p - 0.1f, fb1, 0.35f) + 0.6f * svf_bp(&call[i].s2, p - 0.1f, fb2, 0.5f);
            }
            call[i].ph += dph;
            if (call[i].ph >= 1.0f)
                call[i].ph -= 1.0f;
            ml[k] += g * y * call[i].pl;
            mr[k] += g * y * call[i].pr;
        }
        }
    }
}
