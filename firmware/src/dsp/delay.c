/* SPDX-License-Identifier: GPL-3.0-only */
/* The scenes' ping-pong delay (their FX page): one line, mono in, the left out at T, the right at 2T, the 2T tap
 * fed back (so the repeats go left, right, left, ...), a gentle low pass on the way round. The line runs at a third
 * of the rate (14.7 kHz: the repeats softened, as a tape echo's) in 16 bits, 32768 long: 2.2 s, so T is at most
 * 1.1 s (a longer one halved until it fits). T glides to a new time (no click: a short pitch bend, as a tape's).
 * Included by fumi.c (FM_POOL puts the line in the device's pool RAM: 64 KB). */
#define DY_N 32768                                  /* (a power of two: the wrap a mask) */
#define DY_Q 8192.0f
#define DY_D 3                                      /* (the line's rate: the output's over 3) */
static int16_t dy_buf[DY_N] FM_POOL;
static int dy_w;
static float dy_t = 7350.0f, dy_t_target = 7350.0f;     /* T in the line's samples */
static float dy_fb, dy_lp, dy_acc, dy_l0, dy_r0, dy_l1, dy_r1;
static int dy_ph;

static void delay_init(void)
{
    int i;
    for (i = 0; i < DY_N; i++)
        dy_buf[i] = 0;
    dy_w = 0;
    dy_lp = dy_acc = dy_l0 = dy_r0 = dy_l1 = dy_r1 = 0.0f;
    dy_ph = 0;
}
static void delay_time_ms(int ms)                   /* (halved until 2T fits the line) */
{
    float t = (float)(ms < 20 ? 20 : ms) * 0.001f * (FM_SR / (float)DY_D);
    while (2.0f * t > (float)(DY_N - 4))
        t *= 0.5f;
    dy_t_target = t;
}
static void delay_feedback(float v01) { dy_fb = 0.9f * fm_clampf(v01, 0.0f, 1.0f); }

static inline float dy_tap(float t)                 /* the line t half-rate samples ago (between two: linear) */
{
    int k = (int)t, j0 = (dy_w - k) & (DY_N - 1), j1 = (dy_w - k - 1) & (DY_N - 1);
    float f = t - (float)k;
    return ((float)dy_buf[j0] + ((float)dy_buf[j1] - (float)dy_buf[j0]) * f) * (1.0f / DY_Q);
}
/* one sample in (mono), the left and right out; every third sample the line moves on (the outputs between: its
 * last two, linearly) */
static inline void delay_tick(float in, float *ol, float *or_)
{
    dy_acc += in;
    if (++dy_ph >= DY_D) {
        dy_ph = 0;
        float back, y;
        dy_t += (dy_t_target - dy_t) * 0.0004f;     /* (a new time: gliding, ~0.1 s) */
        dy_l0 = dy_l1;
        dy_r0 = dy_r1;
        dy_l1 = dy_tap(dy_t);
        back = dy_tap(2.0f * dy_t);
        dy_r1 = back;
        dy_lp += 0.6f * (back - dy_lp);             /* (the way round: softened) */
        y = dy_acc * (1.0f / (float)DY_D) + dy_fb * dy_lp;
        y *= DY_Q;
        dy_buf[dy_w] = (int16_t)(y > 32767.0f ? 32767.0f : y < -32767.0f ? -32767.0f : y);
        dy_w = (dy_w + 1) & (DY_N - 1);
        dy_acc = 0.0f;
    }
    {
        float f = (float)(dy_ph + 1) * (1.0f / (float)DY_D);
        *ol = dy_l0 + (dy_l1 - dy_l0) * f;
        *or_ = dy_r0 + (dy_r1 - dy_r0) * f;
    }
}
