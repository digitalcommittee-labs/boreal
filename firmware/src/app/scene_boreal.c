/* SPDX-License-Identifier: GPL-3.0-only */
/* Boreal: a winter night in the north. A frozen lake under the mountains, a spruce forest on the far shore, two
 * tall snowy spruces close by, a cabin with a lit window and a thread of smoke; snow falls, and the northern lights
 * move across the sky in slow curtains. In Natural the night goes round every half hour: dusk blue, the deep of the
 * night (the lights most active), the first pale of dawn.
 *
 * What is seen is what is heard: a snowflake landing near us is a crystal note (where it lands across picks the
 * note; the conductor keeps them sparse and in the chord), a big surge of the northern lights in the deep of the
 * night a low note, a shooting star a little chime. Under it all: the dark drone breathing, the bass, and the
 * winter wind (its gusts blow the snow sideways).
 *
 *   KNOB 1 Activity   2 Instrument (Ice, Piano, Rhodes, Sine, Kalimba, Music Box, Vibes, Handpan, Harp, Bell,
 *                     Furin, Mallet, Koto)   3 Cutoff (the drone's low pass; the reverb fixed at 80)
 *   MIX: Notes, Pad (the held chord, what was the drone), Air, Bass (a low drone under it all: its level, 0 off)
 *   NATURE: Lights (how active the northern lights are), Gusts (how often the wind gusts), Air Type, Snowfall
 *   MUSIC: Echo, Warmth, Phrases (Free, Loops), Tide
 *   SOUND: Bass Type (Sub, Pulse, Growl), Pad Type (sixteen: SC_PAD_NAME), Rests (the notes' silences now and then: on, off)
 *   WILD: Nature (Off, Fire, Lake Ice, Brook, Trickle, Deep), Nature Vol, Animals (Off, Owl, Loon, Wolf, Bullfrog, All),
 *         Calls (how often; 0 never)
 *   White keys  a note at once, and the lights flare above where the key is across the lake
 *   Black keys  a low note each, low to high, a curtain surging with it; the top one: a gust of wind
 *
 * The world is 240 x 240; drawing scales by r8_fb.w / 240 for pixel art. Every loop has a fixed bound. */
#define BO_HORIZON 150.0f                       /* the far shore (the lake's far edge) */
#define BO_LAKE_BOT 172.0f                      /* the lake's near edge: the snowfield from here down */
#define BO_NFLAKE 96
#define BO_NSTAR 64
#define BO_NCUR 3                               /* the curtains of light */
#define BO_NSPARK 10
#define BO_NFLARE 6
#define BO_NSMOKE 6
#define BO_NQ 8
#define BO_KLO 6                                /* the notes: white keys 6..14 (the FM-1's speaker carries them) */
#define BO_KN 9
#define BO_NTONE 13
#define BO_SOUND 1
#define BO_DARK 80                              /* the panel's dark curve (as Hotaru's night) */
enum { BO_SKY = 0, BO_GRN = 64, BO_VIO = 80, BO_STW = 88, BO_SHOOT = 94, BO_MTN = 98, BO_TREE = 104, BO_LAKE = 110,
       BO_SNOW = 118, BO_CABIN = 130, BO_FLK = 138, BO_SPARK = 142, BO_SMOKE = 146, BO_REFL = 150 };
/* BO_SKY 64 (dithered between), the aurora 16 greens + 8 violets (its upper edge), stars 6, a shooting star 4,
 * the mountains 6 (rock 3, snow 3), the spruces 6 (4 needles, 2 snow), the ice 8, the snowfield 12, the cabin 8
 * (wall, roof, roof snow, chimney, window 2, its glow on the snow 2), flakes 4, sparkles 4, smoke 3, the
 * lights' reflection on the ice 8 */

#define BO_NBASS 7                             /* the Sound page's basses */
enum { BK_MOOD, BK_ACT, BK_TONE, BK_SPACE, BK_NOTES, BK_DRONE, BK_AIR, BK_BASS, BK_AIRIS, BK_SNOW, BK_ECHO,
       BK_DEPTH, BK_LIGHTS, BK_GUSTS, BK_MELODY, BK_ARC,
       BK_BASST = SC_EXT0, BK_DRONET, BK_RESTS, BK_STARS, BK_NATURE, BK_NATVOL, BK_WILD3, BK_WILD4,
       BK_ANIMAL = SC_EXT0 + 12, BK_ANIVOL, BK_CALLS };
static const int16_t BO_KNOB[SC_NKNOB][4] = {   /* lo, hi, step, default */
    {0, 4, 1, 0}, {0, 100, 1, 30}, {0, BO_NTONE - 1, 1, 0}, {0, 100, 1, 100}, /* Mood, Activity, Instrument, Cutoff (open) */
    {0, 100, 1, 50}, {0, 100, 1, 40}, {0, 100, 1, 50}, {0, 100, 1, 35},       /* Notes, Pad, Texture, Bass */
    {0, SC_NTEX - 1, 1, 1}, {0, 100, 1, 35}, {0, 100, 1, 50}, {0, 100, 1, 10},   /* Air Type, Snowfall,
                                                                               * Echo, Warmth */
    {0, 100, 1, 55}, {0, 100, 1, 30}, {0, 1, 1, 0}, {0, 100, 1, 50},          /* Lights, Gusts, Phrases, Tide */
    {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0},                   /* (the Key page: the glue's) */
    {0, BO_NBASS - 1, 1, 0}, {0, SC_NPADT - 1, 1, 0}, {0, 1, 1, 0}, {0, 100, 1, 50},   /* Sound: Bass (Sub), Pad (Dark), Rests (On) */
    {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0},                   /* (the nature: now among the textures) */
    {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0},                   /* (no Pad page) */
    {0, SC_NAN - 1, 1, SC_AN_OWL}, {0, 100, 1, 45}, {0, 100, 1, 30}, {0, 0, 0, 0},   /* Fauna: Animals, Animal Vol,
                                                                               * Calls */
};
static const uint8_t BO_BASS_SLOT[BO_NBASS] = {ZN_SUB_BASS, ZN_REESE_BASS, ZN_SAW_BASS, ZN_SQUARE_BASS, ZN_FUZZ_BASS,
                                               ZN_ORGAN_BASS, ZN_RUMBLE_BASS};
static const char *const BO_BASS_NAME[BO_NBASS] = {"Sub", "Reese", "Saw", "Square", "Fuzz", "Organ", "Rumble"};
#define BO_ID_BASS (FM_VOICE_ID + 56)           /* the bass drone: + 56, 57 (one fading as the other comes in) */
#define BO_NMOOD 5
static const char *const BO_MOOD_NAME[BO_NMOOD] = {"Natural", "First Snow", "Aurora", "Storm", "Polar Night"};
static const float BO_MOOD_NIGHT[BO_NMOOD] = {-1.0f, 0.1f, 0.45f, 0.35f, 0.5f};
static const int8_t BO_MOOD_SCALE[BO_NMOOD] = {-1, SC_YO, SC_MINYO, SC_IN, SC_IN};
static const float BO_MOOD_KEY[BO_NMOOD] = {0.0f, 0.0f, 0.0f, -200.0f, -500.0f};
static const sc_set_t BO_MOODS[BO_NMOOD][10] = {
    {{BK_ACT, 30}, {BK_NOTES, 50}, {BK_DRONE, 40}, {BK_AIR, 50}, {BK_ACT, 30}, {BK_SNOW, 35}, {BK_LIGHTS, 55},
     {BK_GUSTS, 30}, {BK_ECHO, 50}, {BK_DEPTH, 10}},
    {{BK_ACT, 35}, {BK_NOTES, 55}, {BK_DRONE, 30}, {BK_AIR, 20}, {BK_ACT, 35}, {BK_SNOW, 50}, {BK_LIGHTS, 20},
     {BK_GUSTS, 15}, {BK_ECHO, 45}, {BK_DEPTH, 5}},  /* (the first snow at dusk: gentle, a last blue in the sky) */
    {{BK_ACT, 25}, {BK_NOTES, 45}, {BK_DRONE, 40}, {BK_AIR, 15}, {BK_ACT, 25}, {BK_SNOW, 0}, {BK_LIGHTS, 95},
     {BK_GUSTS, 10}, {BK_ECHO, 55}, {BK_DEPTH, 0}},  /* (a clear, still night: the lights everywhere) */
    {{BK_ACT, 40}, {BK_NOTES, 45}, {BK_DRONE, 45}, {BK_AIR, 60}, {BK_ACT, 40}, {BK_SNOW, 100}, {BK_LIGHTS, 5},
     {BK_GUSTS, 85}, {BK_ECHO, 40}, {BK_DEPTH, 35}},  /* (a blizzard: the sky closed, the wind and the snow) */
    {{BK_ACT, 12}, {BK_NOTES, 40}, {BK_DRONE, 55}, {BK_AIR, 20}, {BK_ACT, 12}, {BK_SNOW, 15}, {BK_LIGHTS, 55},
     {BK_GUSTS, 20}, {BK_ECHO, 70}, {BK_DEPTH, 40}},  /* (the long dark: sparse, low, slow lights) */
};
static const uint8_t BO_TONE_SLOT[BO_NTONE] = {ZN_ICE, ZN_PIANO, ZN_RHODES, ZN_SINE, ZN_KALIMBA, ZN_MUSIC_BOX, ZN_VIBES,
                                               ZN_HANDPAN, ZN_HARP, ZN_BELL, ZN_FURIN, ZN_MALLET, FM_P_KOTO};
static const char *const BO_TONE_NAME[BO_NTONE] = {"Ice", "Piano", "Rhodes", "Sine", "Kalimba", "Music Box", "Vibes",
                                                   "Handpan", "Harp", "Bell", "Furin", "Mallet", "Koto"};

typedef struct {
    float x, y, d, ph;                          /* where; its depth (0 far .. 1 near); its sway's phase */
    uint8_t on;
} bo_flake_t;
typedef struct {
    float x0, x1, base, h;                      /* its extent across, its lower edge, its height */
    float f1, f2, f3, ph1, ph2, ph3, sp1, sp2, sp3;   /* its folds and its rays: frequencies, phases, speeds */
    float lvl, to, next;                        /* its light now, where it is heading, when it picks again */
    float surge, surge_up;                      /* a surge: its brightness (falling), and rising toward it */
    float vx;                                   /* its drift across */
} bo_cur_t;

static bo_flake_t bo_f[BO_NFLAKE];
static bo_cur_t bo_c[BO_NCUR];
static struct {
    int16_t x, y;
    uint8_t lv, tw;                             /* its brightness 0..5; 1: it twinkles */
} bo_st[BO_NSTAR];
static struct {
    float x, y, t;
} bo_sp[BO_NSPARK], bo_fl[BO_NFLARE], bo_sm[BO_NSMOKE];   /* sparkles on the snow; the lights' flares (a key);
                                                           * the chimney's smoke */
static struct {
    uint32_t at;
    int id, part, vel, pan, dur;
    float cents;
} bo_q[BO_NQ];
static uint8_t bo_colb[R8_W];                   /* the lights' brightness low in each column (the ice reflects it) */
static struct {
    uint32_t seed, ms;
    int16_t *kv;
    float t, night, depth, hold, wind, gust, gust_to, gust_dir, gust_next, snow, cloud, aur, flk_acc;
    float surge_next, star_next, smoke_next;
    float cab_x, cab_y;                         /* the cabin's chimney top (world px) */
    sc_glide_t glide;
    struct {
        float x, y, vx, vy, t;                  /* a shooting star: its head, velocity, age (s); t < 0: none */
    } star;
    int stop_seen;                              /* (PLAY's Stop as last seen: its nature and air follow it) */
    int fb_sent;                                /* the delay's feedback as last sent (the lights raising it) */
    int depth_sent, wind_sent, swell_n;
    uint32_t landed, surges, gusts, stars, keys, swells, owls, basses;
    float owl_next;
    struct {
        int on, bank;
        float cents;                            /* its note, sounding */
    } bass;
} bo;

static float bo_scale(void) { return (float)r8_fb.w / 240.0f; }
static float bo_smooth(float u)
{
    u = fm_clampf(u, 0.0f, 1.0f);
    return u * u * (3.0f - 2.0f * u);
}

static void bo_q_add(uint32_t delay_ms, int id, int part, float cents, int vel, int pan, int dur)
{
    int i;
    for (i = 0; i < BO_NQ; i++)
        if (!bo_q[i].at) {
            bo_q[i].at = bo.ms + delay_ms + 1u;
            bo_q[i].id = id;
            bo_q[i].part = part;
            bo_q[i].cents = cents;
            bo_q[i].vel = vel;
            bo_q[i].pan = pan;
            bo_q[i].dur = dur;
            return;
        }
}

/* the ground under a flake at x, by its depth: far ones land on the far ice, near ones at our feet */
static float bo_land_y(float d) { return BO_HORIZON + 4.0f + d * (236.0f - BO_HORIZON); }
static float bo_ridge(float x, float salt)      /* the mountains' ridge (world y) */
{
    return 118.0f + 9.0f * fm_sin_turns(x * 0.0061f + salt) + 6.0f * fm_sin_turns(x * 0.0173f + 2.3f * salt) +
           3.0f * fm_sin_turns(x * 0.041f + 5.1f * salt);
}
static float bo_field(float x, float salt)       /* the snowfield's far edge (it drifts gently) */
{
    return BO_LAKE_BOT + 2.5f * fm_sin_turns(x * 0.009f + salt) + 1.5f * fm_sin_turns(x * 0.023f + 3.7f * salt);
}

/* ------------------------------------------------------------------------------------------------ palette --- */
static void bo_palette(void)
{
    float d = bo.depth, cl = bo.cloud, a = fm_minf(1.0f, bo.aur), dawn = bo.hold < 0.0f ?
              fm_clampf((bo.night - 0.88f) * 8.0f, 0.0f, 1.0f) : 0.0f;
    uint32_t glow = 0x4AF0A0u;                  /* the lights' green, as it falls on the snow and the ice */
    int i;
    {   /* the sky: dusk blue with a last light low down, to the deep night's near black; overcast in a storm */
        uint32_t top = r8_mix(0x1C2A58u, 0x03050Cu, d), mid = r8_mix(0x3A5090u, 0x08101Eu, d),
                 low = r8_mix(r8_mix(0x8A7CA0u, 0x10203Au, d), 0xC0A0A8u, 0.6f * dawn);
        top = r8_mix(top, r8_mix(0x5A6274u, 0x161A22u, d), 0.8f * cl);
        mid = r8_mix(mid, r8_mix(0x6A7284u, 0x1C2230u, d), 0.8f * cl);
        low = r8_mix(low, r8_mix(0x7A8294u, 0x262C3Au, d), 0.8f * cl);
        low = r8_mix(low, 0x1E4A40u, 0.35f * a * (1.0f - cl));   /* (the lights warm the low sky green) */
        r8_pal_ramp(BO_SKY, 32, top, mid);
        r8_pal_ramp(BO_SKY + 32, 32, mid, low);
    }
    {   /* the northern lights: from the sky's own color, dim .. bright green, and a violet upper edge */
        uint32_t sk = r8_base[BO_SKY + 28];
        for (i = 0; i < 16; i++) {
            float u = (float)(i + 1) * (1.0f / 16.0f);
            r8_pal_set(BO_GRN + i, r8_mix(sk, r8_mix(0x1E8C5Au, 0xB8FFD0u, u * u), 0.25f + 0.75f * u));
        }
        for (i = 0; i < 8; i++) {
            float u = (float)(i + 1) * (1.0f / 8.0f);
            r8_pal_set(BO_VIO + i, r8_mix(r8_base[BO_SKY + 10], r8_mix(0x5A2C8Au, 0xD088E0u, u), 0.2f + 0.6f * u));
        }
    }
    {   /* stars: out with the night, hidden by a storm's cloud */
        uint32_t sk = r8_base[BO_SKY + 20];
        static const float B[6] = {0.42f, 0.5f, 0.6f, 0.7f, 0.84f, 1.0f};
        float n = (0.4f + 0.6f * d) * (1.0f - 0.95f * cl);
        for (i = 0; i < 6; i++)
            r8_pal_set(BO_STW + i, r8_mix(sk, 0xEEF2FFu, B[i] * n));
    }
    r8_pal_ramp(BO_SHOOT, 4, 0xFFFFF4u, r8_base[BO_SKY + 20]);
    {   /* the mountains: blue rock, their snow lit faintly by the sky (and green by the lights) */
        uint32_t rk = r8_mix(0x46587Au, 0x1E2A44u, d), sn = r8_mix(r8_mix(0xA8B8D8u, 0x3A4660u, d), glow, 0.18f * a);
        rk = r8_mix(rk, r8_base[BO_SKY + 60], 0.5f * cl);
        sn = r8_mix(sn, r8_base[BO_SKY + 60], 0.6f * cl);
        r8_pal_ramp(BO_MTN, 3, rk, r8_mix(rk, 0x000000u, 0.35f));
        r8_pal_ramp(BO_MTN + 3, 3, sn, r8_mix(sn, rk, 0.5f));
    }
    {   /* the spruces: near black green; snow on their boughs */
        uint32_t nd = r8_mix(0x14281Eu, (0x04u << 16) | 0x0806u, d), sn = r8_mix(r8_mix(0xC8D4EEu, 0x46526Eu, d), glow, 0.15f * a);
        r8_pal_ramp(BO_TREE, 4, r8_mix(r8_mix(0x22344Au, 0x0A1018u, d), r8_base[BO_SKY + 60], 0.5f * cl), nd);
        r8_pal_set(BO_TREE + 4, sn);
        r8_pal_set(BO_TREE + 5, r8_mix(sn, nd, 0.45f));
    }
    {   /* the ice: dark, a little sheen of the sky; the lights in it (BO_REFL) */
        uint32_t far = r8_mix(r8_mix(0x5A6C90u, 0x141C2Cu, d), r8_base[BO_SKY + 63], 0.3f),
                 near = r8_mix(0x2A3650u, 0x080C16u, d);
        r8_pal_ramp(BO_LAKE, 8, far, near);
        for (i = 0; i < 8; i++)
            r8_pal_set(BO_REFL + i, r8_mix(r8_base[BO_LAKE + 2], 0x5AE8A8u, 0.12f + 0.08f * (float)i));
    }
    {   /* the snowfield: lit by the sky, bluer far, a little lighter near; green under the lights */
        uint32_t far = r8_mix(r8_mix(0x8A9CC4u, 0x232E48u, d), glow, 0.16f * a * (1.0f - cl)),
                 near = r8_mix(r8_mix(0xD4DEF2u, 0x46526Eu, d), glow, 0.1f * a * (1.0f - cl));
        r8_pal_ramp(BO_SNOW, 11, far, near);
        r8_pal_set(BO_SNOW + 11, r8_mix(near, 0xFFFFFFu, 0.6f));   /* (a glint) */
    }
    {   /* the cabin: its logs, the roof, its snow, the chimney; the window warm (flickering a little), its glow */
        float fl = 0.85f + 0.15f * fm_sin_turns(bo.t * 0.37f) * fm_sin_turns(bo.t * 1.31f);
        uint32_t w = r8_mix(0x3A2418u, 0xFFC070u, fl * fm_clampf(d * 3.0f, 0.3f, 1.0f));
        r8_pal_set(BO_CABIN, r8_mix(0x3C2A22u, 0x0C0806u, d));
        r8_pal_set(BO_CABIN + 1, r8_mix(0x2A1E1Au, 0x080606u, d));
        r8_pal_set(BO_CABIN + 2, r8_base[BO_SNOW + 8]);
        r8_pal_set(BO_CABIN + 3, r8_mix(0x302624u, 0x0A0808u, d));
        r8_pal_set(BO_CABIN + 4, w);
        r8_pal_set(BO_CABIN + 5, r8_mix(w, 0xFFF0C0u, 0.4f));
        r8_pal_set(BO_CABIN + 6, r8_mix(r8_base[BO_SNOW + 7], 0xFFB060u, 0.25f * fl * d));
        r8_pal_set(BO_CABIN + 7, r8_mix(r8_base[BO_SNOW + 7], 0xFFB060u, 0.12f * fl * d));
    }
    r8_pal_ramp(BO_FLK, 4, r8_mix(r8_base[BO_SKY + 40], 0xDDE6FFu, 0.6f), 0xFFFFFFu);
    r8_pal_ramp(BO_SPARK, 4, 0xFFFFFFu, r8_mix(0xFFFFFFu, r8_base[BO_SNOW + 8], 0.7f));
    r8_pal_ramp(BO_SMOKE, 3, r8_mix(r8_base[BO_SKY + 40], 0x9AA0AAu, 0.35f), r8_mix(r8_base[BO_SKY + 40], 0x9AA0AAu, 0.12f));
    r8_pal_commit(0xFFFFFFu, 0, 0);
}

/* ------------------------------------------------------------------------------------------- background --- */
SC_SMALL static void bo_background(void)
{
    surf_t *s = &r8_bg;
    float k = bo_scale(), salt;
    int32_t x, y, W = s->w, H = s->h;
    int i, j;
    sc_seed(bo.seed);
    salt = sc_frand();
    r8_vgrad_wide(s, 0, (int32_t)((BO_HORIZON + 2.0f) * k), BO_SKY, 64, 10);
    for (x = 0; x < W; x++) {                         /* the mountains: rock, snow on their upper slopes */
        float wx = ((float)x + 0.5f) / k, r = bo_ridge(wx, salt), snowline = r + 13.0f + 6.0f * fm_sin_turns(wx * 0.05f) + 3.0f * fm_sin_turns(wx * 0.19f) - 0.4f * (r - 110.0f);
        for (y = (int32_t)(r * k); y < (int32_t)(BO_HORIZON * k) && y < H; y++) {
            float wy = ((float)y + 0.5f) / k;
            int c;
            if (y < 0)
                continue;
            if (wy < snowline - 3.0f || (wy < snowline && r8_dith(x, y, (int)((snowline - wy) * 5.0f))))
                c = BO_MTN + 3 + (int)((wy - r) * 2.0f / (snowline - r + 0.1f)) + (fm_sin_turns(wx * 0.11f + salt) > 0.55f);   /* (snow; its
                                                       * shadowed slopes) */
            else
                c = BO_MTN + (int)((wy - r) * 3.0f / (BO_HORIZON - r + 1.0f));
            s->px[y * W + x] = (uint8_t)(c > BO_MTN + 5 ? BO_MTN + 5 : c);
        }
    }
    for (i = 0; i < 70; i++) {                        /* the far shore's forest: small spruces along the horizon */
        float tx = -4.0f + 248.0f * sc_frand(), th = 5.0f + 9.0f * sc_frand() * sc_frand(),
              tw = th * (0.28f + 0.08f * sc_frand());
        r8_tri(s, tx * k, (BO_HORIZON - th) * k, (tx - tw) * k, (BO_HORIZON + 1.0f) * k, (tx + tw) * k,
               (BO_HORIZON + 1.0f) * k, (uint8_t)(BO_TREE + (i & 1)));
    }
    for (y = (int32_t)(BO_HORIZON * k); y < H; y++) { /* the frozen lake, then the snowfield */
        float wy = ((float)y + 0.5f) / k;
        for (x = 0; x < W; x++) {
            float wx = ((float)x + 0.5f) / k, fe = bo_field(wx, salt);
            int c;
            if (wy < fe) {
                int f = (int)((wy - BO_HORIZON) * 7.0f * 16.0f / (fe - BO_HORIZON + 0.01f));
                c = BO_LAKE + (f >> 4) + r8_dith(x, y, f & 15);
                c = c > BO_LAKE + 7 ? BO_LAKE + 7 : c;
            } else {
                int f = (int)((wy - fe) * 10.0f * 16.0f / (240.0f - fe + 0.01f));
                f += (int)(6.0f * fm_sin_turns(wx * 0.031f + wy * 0.05f + salt) + 5.0f * fm_sin_turns(wx * 0.013f - wy * 0.02f));   /* (drifts) */
                f = f < 0 ? 0 : f > 159 ? 159 : f;
                c = BO_SNOW + (f >> 4) + r8_dith(x, y, f & 15);
                c = c > BO_SNOW + 10 ? BO_SNOW + 10 : c;
            }
            s->px[y * W + x] = (uint8_t)c;
        }
    }
    for (i = 0; i < 90; i++) {                        /* glints in the snow */
        float gx = 240.0f * sc_frand(), gy = BO_LAKE_BOT + 6.0f + (234.0f - BO_LAKE_BOT) * sc_frand();
        r8_pset(s, (int32_t)(gx * k), (int32_t)(gy * k), BO_SNOW + 11);
    }
    {   /* the cabin: on the snowfield, to one side; its window toward us, its chimney */
        float cx = sc_frand() < 0.5f ? 58.0f + 30.0f * sc_frand() : 150.0f + 30.0f * sc_frand(),
              cy = 190.0f + 6.0f * sc_frand(), w = 17.0f, h = 9.0f, rh = 8.0f;
        r8_rect(s, (int32_t)((cx - w) * k), (int32_t)((cy - h) * k), (int32_t)(2.0f * w * k), (int32_t)(h * k), BO_CABIN);
        for (j = 1; j < 4; j++)                       /* (its logs) */
            r8_hspan(s, (int32_t)((cy - h + 2.3f * (float)j) * k), (int32_t)((cx - w) * k), (int32_t)((cx + w) * k) - 1,
                     BO_CABIN + 1);
        r8_rect(s, (int32_t)((cx + 6.0f) * k), (int32_t)((cy - h - rh - 3.0f) * k), (int32_t)(3.0f * k + 1.0f),
                (int32_t)(6.0f * k), BO_CABIN + 3);   /* the chimney */
        r8_tri(s, (cx - w - 3.0f) * k, (cy - h) * k, (cx + w + 3.0f) * k, (cy - h) * k, cx * k, (cy - h - rh) * k, BO_CABIN + 1);
        r8_tri(s, (cx - w - 3.0f) * k, (cy - h) * k, (cx + w + 3.0f) * k, (cy - h) * k, cx * k, (cy - h - rh + 1.5f) * k,
               BO_CABIN + 2);                         /* (snow on the roof: all but its edge) */
        r8_rect(s, (int32_t)((cx - 9.0f) * k), (int32_t)((cy - 6.5f) * k), (int32_t)(5.0f * k + 1.0f), (int32_t)(4.0f * k + 1.0f),
                BO_CABIN + 4);                        /* the window */
        r8_rect(s, (int32_t)((cx - 8.0f) * k), (int32_t)((cy - 5.5f) * k), (int32_t)(2.0f * k), (int32_t)(1.5f * k),
                BO_CABIN + 5);
        for (y = (int32_t)(cy * k); y < (int32_t)((cy + 9.0f) * k) && y < H; y++)   /* its light on the snow */
            for (x = (int32_t)((cx - 16.0f) * k); x < (int32_t)((cx + 4.0f) * k); x++) {
                float dx = ((float)x / k - (cx - 6.5f)) / 11.0f, dy = ((float)y / k - cy) / 8.0f, r2 = dx * dx + dy * dy;
                if (x >= 0 && x < W && r2 < 1.0f && s->px[y * W + x] >= BO_SNOW)
                    s->px[y * W + x] = (uint8_t)(r8_dith(x, y, (int)((1.0f - r2) * 24.0f)) ? BO_CABIN + 6 : BO_CABIN + 7);
            }
        bo.cab_x = cx + 7.5f;
        bo.cab_y = cy - h - rh - 3.0f;
    }
    for (i = 0; i < 2; i++) {                         /* two tall spruces close by, one each side, snow on their boughs */
        float tx = i ? 214.0f + 16.0f * sc_frand() : 8.0f + 18.0f * sc_frand(), top = 40.0f + 40.0f * sc_frand(),
              base = 236.0f, hgt = base - top;
        int nb = 9;
        r8_rect(s, (int32_t)((tx - 1.5f) * k), (int32_t)((base - 14.0f) * k), (int32_t)(3.0f * k + 1.0f), (int32_t)(16.0f * k),
                BO_TREE + 3);
        for (j = 0; j < nb; j++) {                    /* tiers, wider toward the ground */
            float u = (float)j / (float)(nb - 1), ty = top + hgt * 0.82f * u, w = 4.0f + 22.0f * u + 3.0f * sc_frand(),
                  tb = ty + hgt * 0.16f;
            r8_tri(s, tx * k, (ty - 3.0f) * k, (tx - w) * k, tb * k, (tx + w) * k, tb * k, BO_TREE + 3);
            r8_tri(s, tx * k, (ty - 3.0f) * k, (tx - w * 0.92f) * k, (tb - 2.0f) * k, (tx + w * 0.6f) * k, (tb - 4.0f) * k,
                   BO_TREE + 5);                      /* (snow on each tier's top) */
            r8_tri(s, tx * k, (ty - 2.0f) * k, (tx - w * 0.8f) * k, (tb - 3.0f) * k, (tx + w * 0.3f) * k, (tb - 4.5f) * k,
                   BO_TREE + 4);
            r8_tri(s, (tx - w * 0.15f) * k, (ty + 1.0f) * k, (tx - w) * k, tb * k, (tx + w) * k, tb * k, BO_TREE + 3);
        }
    }
    for (i = 0; i < BO_NSTAR; i++) {                  /* the stars: fewer low down; most faint, a few bright */
        float sx = 2.0f + 236.0f * sc_frand(), sy = 3.0f + 120.0f * sc_frand() * sc_frand(), u = sc_frand();
        bo_st[i].x = (int16_t)sx;
        bo_st[i].y = (int16_t)sy;
        bo_st[i].lv = (uint8_t)(i < 4 ? 5 : i < 14 ? 3 + (u < 0.5f) : u < 0.55f ? 0 : 1 + (u > 0.85f));
        bo_st[i].tw = (uint8_t)(sc_frand() < 0.2f);
    }
}

/* ----------------------------------------------------------------------------------------------- aurora --- */
static void bo_cur_new(bo_cur_t *c, int i)
{
    float w = 90.0f + 110.0f * sc_frand();
    c->x0 = -40.0f + (260.0f - w) * sc_frand();
    c->x1 = c->x0 + w;
    c->base = 58.0f + 26.0f * sc_frand() + 6.0f * (float)i;   /* (well over the mountains: a low edge read as a hill) */
    c->h = 40.0f + 30.0f * sc_frand();
    c->f1 = 0.004f + 0.004f * sc_frand();
    c->f2 = 0.011f + 0.01f * sc_frand();
    c->f3 = 0.035f + 0.05f * sc_frand();
    c->ph1 = sc_frand();
    c->ph2 = sc_frand();
    c->ph3 = sc_frand();
    c->sp1 = (0.01f + 0.02f * sc_frand()) * (sc_frand() < 0.5f ? 1.0f : -1.0f);
    c->sp2 = (0.02f + 0.03f * sc_frand()) * (sc_frand() < 0.5f ? 1.0f : -1.0f);
    c->sp3 = (0.04f + 0.08f * sc_frand()) * (sc_frand() < 0.5f ? 1.0f : -1.0f);
    c->vx = (1.0f + 2.5f * sc_frand()) * (sc_frand() < 0.5f ? 1.0f : -1.0f);
    c->next = 10.0f + 30.0f * sc_frand();
}
static float bo_lights(void)                      /* how much light the night allows now, 0..1 */
{
    float nf = fm_clampf(bo.depth * 1.5f - 0.25f, 0.0f, 1.0f);
    return (float)bo.kv[BK_LIGHTS] * 0.01f * nf * (1.0f - 0.9f * bo.cloud);
}
static void bo_surge(int i, float st)
{
    bo_cur_t *c = &bo_c[i];
    float pos = fm_clampf((c->x0 + c->x1) * 0.5f / 240.0f, 0.05f, 0.95f);
    c->surge_up = fm_clampf(st, 0.3f, 1.0f);
    bo.surges++;
    if (cd_quiet())
        return;                                   /* (the notes resting: a silent surge) */
    if (st > 0.8f && bo.depth > 0.6f && sc_frand() < 0.35f)
        cd_heavy(pos, st * 0.7f);                 /* (a big one in the deep of the night: a low note under it) */
}

static void bo_aurora_step(float dt)
{
    float L = bo_lights(), tot = 0.0f;
    int i;
    for (i = 0; i < BO_NCUR; i++) {
        bo_cur_t *c = &bo_c[i];
        if ((c->next -= dt) <= 0.0f) {            /* a new aim: brighter or fainter, now and then a new curtain */
            c->to = L * (0.25f + 0.75f * sc_frand()) * (i == 2 ? 0.6f : 1.0f);
            c->next = 15.0f + 40.0f * sc_frand();
            if (c->lvl < 0.03f && sc_frand() < 0.5f)
                bo_cur_new(c, i);
        }
        c->to = fm_minf(c->to, L);
        c->lvl += fm_clampf(c->to - c->lvl, -dt * 0.03f, dt * 0.03f);
        if (c->surge_up > 0.0f) {                  /* a surge: up in ~1.5 s, back down over ~8 s */
            c->surge = fm_minf(c->surge_up, c->surge + dt * 0.7f);
            if (c->surge >= c->surge_up)
                c->surge_up = 0.0f;
        } else
            c->surge = fm_maxf(0.0f, c->surge - dt * 0.12f);
        c->ph1 += c->sp1 * dt;
        c->ph2 += c->sp2 * dt;
        c->ph3 += c->sp3 * dt;
        c->x0 += c->vx * dt;
        c->x1 += c->vx * dt;
        if ((c->x1 < -10.0f && c->vx < 0.0f) || (c->x0 > 250.0f && c->vx > 0.0f))
            c->vx = -c->vx;                       /* (it turns back, never quite gone) */
        tot += c->lvl + 0.6f * c->surge;
    }
    bo.aur = tot;
    if (L > 0.05f && (bo.surge_next -= dt) <= 0.0f) {   /* surges: more often with more light */
        int b = 0;
        for (i = 1; i < BO_NCUR; i++)
            if (bo_c[i].lvl > bo_c[b].lvl)
                b = i;
        bo_surge(b, 0.4f + 0.6f * sc_frand() * L);
        bo.surge_next = 14.0f + 50.0f * (1.0f - L) + 20.0f * sc_frand();
    }
}

static float bo_flare_at(float wx)
{
    float f = 0.0f;
    int i;
    for (i = 0; i < BO_NFLARE; i++)
        if (bo_fl[i].t > 0.0f) {
            float d = fm_fabsf(wx - bo_fl[i].x);
            if (d < 34.0f)
                f += (1.0f - d / 34.0f) * fm_minf(1.0f, bo_fl[i].t * 0.4f);
        }
    return f;
}

/* the curtains, column by column: their lower edge folds, their rays shimmer along them; bright green low, fading
 * up into violet; only over the sky (the mountains stand in front) */
static void bo_aurora_draw(surf_t *s, float k)
{
    int32_t W = s->w, H = s->h, x, y;
    int i;
    for (x = 0; x < W; x++) {
        float wx = ((float)x + 0.5f) / k, fl = bo_flare_at(wx), best = 0.0f;
        for (i = 0; i < BO_NCUR; i++) {
            bo_cur_t *c = &bo_c[i];
            float lv = c->lvl + 0.6f * c->surge, ray, tap, b, bot, top, ht;
            int32_t y0, y1;
            if (lv + fl < 0.03f || wx < c->x0 - 30.0f || wx > c->x1 + 30.0f)
                continue;
            tap = bo_smooth((wx - c->x0 + 30.0f) / 40.0f) * bo_smooth((c->x1 + 30.0f - wx) / 40.0f);
            ray = 0.55f + 0.3f * fm_sin_turns(wx * c->f3 + c->ph3) + 0.15f * fm_sin_turns(wx * c->f3 * 2.63f - c->ph3 * 1.7f + c->ph1);   /* (two
                                                       * sets of rays: never a comb) */
            b = fm_minf(1.0f, (lv + 0.5f * fl) * tap * (0.45f + 0.55f * ray * ray) * 1.3f);
            if (b < 0.04f)
                continue;
            bot = c->base + 9.0f * fm_sin_turns(wx * c->f1 + c->ph1) + 5.0f * fm_sin_turns(wx * c->f2 - c->ph2);
            ht = c->h * (0.65f + 0.35f * ray);
            top = bot - ht;
            y0 = (int32_t)(top * k);
            y1 = (int32_t)(bot * k);
            y0 = y0 < 0 ? 0 : y0;
            y1 = y1 >= H ? H - 1 : y1;
            if (b > best)
                best = b;
            for (y = y0; y <= y1; y++) {
                float u = (bot - ((float)y + 0.5f) / k) / ht, v;
                uint8_t *p = s->px + y * W + x;
                if (*p >= BO_MTN)
                    continue;                     /* (only the sky, its stars, the lights) */
                v = b * (u < 0.18f ? bo_smooth(u * 5.56f) : 1.0f - (u - 0.18f) * 1.22f);   /* (a soft lower edge, fading up) */
                v = v * (0.7f + 0.3f * v);
                if (v <= 0.0f || !r8_dith(x, y, (int)(v * 26.0f)))
                    continue;
                if (u > 0.6f)
                    *p = (uint8_t)(BO_VIO + (int)fm_minf(7.0f, v * 14.0f));
                else
                    *p = (uint8_t)(BO_GRN + (int)fm_minf(15.0f, v * 17.0f + 3.0f * (1.0f - u)));
            }
        }
        bo_colb[x] = (uint8_t)(best * 255.0f);
    }
}

/* the lights in the ice: under each column, a streak fading toward us (dithered), on the ice only */
static void bo_reflect_draw(surf_t *s, float k)
{
    int32_t W = s->w, x, y, y0 = (int32_t)((BO_HORIZON + 1.0f) * k), y1 = (int32_t)(BO_LAKE_BOT * k);
    for (x = 0; x < W; x++) {
        float b = (float)bo_colb[x] * (1.0f / 255.0f);
        if (b < 0.06f)
            continue;
        for (y = y0; y < y1 && y < s->h; y++) {
            float u = (float)(y - y0) / (float)(y1 - y0 + 1), v = b * (1.0f - u) * 0.8f;
            uint8_t *p = s->px + y * W + x;
            if (*p < BO_LAKE || *p >= BO_LAKE + 8 || !r8_dith(x, y, (int)(v * 20.0f)))
                continue;
            *p = (uint8_t)(BO_REFL + (int)fm_minf(7.0f, v * 10.0f));
        }
    }
}

/* ---------------------------------------------------------------------------------------------- the snow --- */
static void bo_flake_new(bo_flake_t *f, int top)
{
    f->d = sc_frand();
    f->d = f->d * f->d;                           /* (more far ones than near) */
    f->x = -20.0f + 280.0f * sc_frand();
    f->y = top ? -4.0f - 10.0f * sc_frand() : bo_land_y(f->d) * sc_frand();
    f->ph = sc_frand();
    f->on = 1;
}
static void bo_spark(float x, float y)
{
    int i;
    for (i = 0; i < BO_NSPARK; i++)
        if (bo_sp[i].t <= 0.0f) {
            bo_sp[i].x = x;
            bo_sp[i].y = y;
            bo_sp[i].t = 0.7f;
            return;
        }
}
static void bo_snow_step(float dt)
{
    int i, want = (int)(bo.snow * (float)BO_NFLAKE + 0.5f), n = 0;
    float vx = bo.wind + 70.0f * bo.gust * bo.gust_dir;
    for (i = 0; i < BO_NFLAKE; i++)
        n += bo_f[i].on;
    for (i = 0; i < BO_NFLAKE; i++) {
        bo_flake_t *f = &bo_f[i];
        if (!f->on) {
            if (n < want && sc_frand() < dt * 3.0f) {   /* (each comes on its own moment: never all at once) */
                bo_flake_new(f, 1);
                n++;
            }
            continue;
        }
        f->ph += dt * (0.25f + 0.2f * f->d);
        f->y += dt * (6.0f + 16.0f * f->d) * (1.0f + 0.6f * bo.cloud);
        f->x += dt * (vx * (0.4f + 0.6f * f->d) + 5.0f * fm_sin_turns(f->ph));
        if (f->x < -30.0f)
            f->x += 290.0f;
        else if (f->x > 260.0f)
            f->x -= 290.0f;
        if (f->y >= bo_land_y(f->d)) {            /* landed */
            if (f->d > 0.45f && f->x > 0.0f && f->x < 240.0f) {
                bo.landed++;
                if (f->d > 0.6f)
                    bo_spark(f->x, f->y);
                if ((bo.flk_acc += 0.6f + f->d) >= 1.0f) {   /* (heard: the near ones, the conductor keeps them sparse) */
                    bo.flk_acc = 0.0f;
                    cd_pluck(f->x / 240.0f, 0.2f + 0.55f * f->d, 1600);
                }
            }
            if (n > want)
                f->on = 0, n--;
            else
                bo_flake_new(f, 1);
        }
    }
    for (i = 0; i < BO_NSPARK; i++)
        if (bo_sp[i].t > 0.0f)
            bo_sp[i].t -= dt;
}
static void bo_snow_draw(surf_t *s, float k)
{
    int i;
    for (i = 0; i < BO_NFLAKE; i++) {
        const bo_flake_t *f = &bo_f[i];
        int32_t x, y;
        if (!f->on)
            continue;
        x = (int32_t)(f->x * k);
        y = (int32_t)(f->y * k);
        if (f->d < 0.3f)
            r8_pset(s, x, y, BO_FLK);
        else if (f->d < 0.65f)
            r8_pset(s, x, y, BO_FLK + 1 + (f->d > 0.5f));
        else {                                    /* (near: a little cross, its heart bright) */
            r8_pset(s, x, y, BO_FLK + 3);
            if (k > 0.75f || f->d > 0.85f) {
                r8_pset(s, x + 1, y, BO_FLK + 2);
                r8_pset(s, x - 1, y, BO_FLK + 1);
                r8_pset(s, x, y + 1, BO_FLK + 2);
                r8_pset(s, x, y - 1, BO_FLK + 1);
            }
        }
    }
    for (i = 0; i < BO_NSPARK; i++)
        if (bo_sp[i].t > 0.0f) {
            int32_t x = (int32_t)(bo_sp[i].x * k), y = (int32_t)(bo_sp[i].y * k), c = BO_SPARK + (int)((0.7f - bo_sp[i].t) * 5.0f);
            c = c > BO_SPARK + 3 ? BO_SPARK + 3 : c;
            r8_pset(s, x, y, (uint8_t)c);
            if (bo_sp[i].t > 0.45f) {
                r8_pset(s, x - 1, y, (uint8_t)(c + 1 > BO_SPARK + 3 ? BO_SPARK + 3 : c + 1));
                r8_pset(s, x + 1, y, (uint8_t)(c + 1 > BO_SPARK + 3 ? BO_SPARK + 3 : c + 1));
                r8_pset(s, x, y - 1, (uint8_t)(c + 1 > BO_SPARK + 3 ? BO_SPARK + 3 : c + 1));
            }
        }
}

/* ----------------------------------------------------------------------------------------------- drawing --- */
static void bo_draw(void)
{
    surf_t *s = &r8_fb;
    float k = bo_scale();
    int i;
    SC_PT_TAGS("salw");
    SC_PT_START();
    r8_copy(s, &r8_bg);
    for (i = 0; i < BO_NSTAR; i++) {                  /* the stars (behind the lights, over the sky only) */
        int32_t x = (int32_t)((float)bo_st[i].x * k), y = (int32_t)((float)bo_st[i].y * k);
        int lv = bo_st[i].lv;
        if (bo_st[i].tw && fm_sin_turns(bo.t * 0.6f + (float)i * 0.37f) > 0.6f)
            lv = lv > 1 ? lv - 2 : 0;
        if (x >= 0 && y >= 0 && x < s->w && y < s->h && s->px[y * s->w + x] < BO_GRN)
            s->px[y * s->w + x] = (uint8_t)(BO_STW + lv);
    }
    if (bo.star.t >= 0.0f) {                          /* a shooting star: a bright head, a fading tail */
        float l = fm_sqrtf(bo.star.vx * bo.star.vx + bo.star.vy * bo.star.vy) + 1e-3f;
        for (i = 0; i < 12; i++) {
            float b = (float)i * 2.2f;
            int32_t x = (int32_t)((bo.star.x - bo.star.vx / l * b) * k), y = (int32_t)((bo.star.y - bo.star.vy / l * b) * k);
            if (x >= 0 && y >= 0 && x < s->w && y < s->h && s->px[y * s->w + x] < BO_MTN)
                s->px[y * s->w + x] = (uint8_t)(BO_SHOOT + i / 3);
        }
    }
    SC_PT(0);
    bo_aurora_draw(s, k);
    SC_PT(1);
    bo_reflect_draw(s, k);
    for (i = 0; i < BO_NSMOKE; i++)                   /* the chimney's smoke: soft puffs, rising, thinning */
        if (bo_sm[i].t > 0.0f) {
            float u = bo_sm[i].t / 9.0f, r = (1.0f + 3.5f * (1.0f - u)) * k;
            int32_t y, x, x0 = (int32_t)(bo_sm[i].x * k - r), x1 = (int32_t)(bo_sm[i].x * k + r);
            for (y = (int32_t)(bo_sm[i].y * k - r); y <= (int32_t)(bo_sm[i].y * k + r); y++)
                for (x = x0; x <= x1; x++) {
                    float dx = ((float)x + 0.5f) - bo_sm[i].x * k, dy = ((float)y + 0.5f) - bo_sm[i].y * k;
                    if (dx * dx + dy * dy < r * r && x >= 0 && y >= 0 && x < s->w && y < s->h &&
                        r8_dith(x, y, (int)(u * 9.0f)) && s->px[y * s->w + x] < BO_TREE)
                        s->px[y * s->w + x] = (uint8_t)(BO_SMOKE + (u < 0.4f) + (u < 0.15f));
                }
        }
    SC_PT(2);
    bo_snow_draw(s, k);
    SC_PT(3);
}

/* -------------------------------------------------------------------------------------------- the sound --- */
static void bo_nature(void)                     /* the Texture (the Sound page's) at its volume (the Mix page's) */
{
    sc_tex_apply(bo.kv[BK_AIRIS], bo.kv[BK_AIR], cd_stopped);
}
/* the bass drone: the chord's root, low (41..73 Hz: under everything; the FM-1's speaker hears only Growl's upper
 * partials, a sound system or headphones the rest); when the chord or the key moves, the new note comes in as the
 * old one fades (part 7's long release), never a slide */
static void bo_bass_step(void)
{
    float c;
    if (!bo.kv[BK_BASS] || cd_stopped) {          /* (off; or stopped: heard again from Play) */
        if (bo.bass.on)
            fm_voice_off(BO_ID_BASS + bo.bass.bank);
        bo.bass.on = 0;
        return;
    }
    c = cd_root_cents();
    while (c > -2900.0f)                          /* (73 Hz: cents from A4 440) */
        c -= 1200.0f;
    while (c < -4100.0f)                          /* (41 Hz) */
        c += 1200.0f;
    if (bo.bass.on && fm_fabsf(c - bo.bass.cents) < 1.0f)
        return;
    if (bo.bass.on)
        fm_voice_off(BO_ID_BASS + bo.bass.bank);
    bo.bass.bank ^= 1;
    bo.bass.on = 1;
    bo.bass.cents = c;
    cd_voice(BO_ID_BASS + bo.bass.bank, 7, c, 100, 64, 0);
    bo.basses++;
}
static void bo_mix_levels(void)
{
    fm_part_level(1, bo.kv[BK_NOTES]);
    fm_part_level(3, bo.kv[BK_NOTES]);                /* (a shooting star's chime) */
    fm_part_level(4, 0);                              /* (no pad) */
    fm_part_level(7, bo.kv[BK_BASS]);
    cd_drone_level(bo.kv[BK_DRONE]);
}
static void bo_depth_send(void)
{
    int d = PROJ_G(G_WARMTH) + (int)(25.0f * bo.cloud);   /* (the FX's Warmth; a storm: muffled) */
    bo.depth_sent = d;
    cd_depth_send(d);
}

SC_SMALL static void bo_defaults(int16_t *kv)
{
    int i;
    for (i = 0; i < SC_NKNOB; i++)
        kv[i] = BO_KNOB[i][3];
}

SC_SMALL static void bo_enter(uint32_t seed, int16_t *kv)
{
    int i, m;
    memset(&bo, 0, sizeof bo);
    bo.kv = kv;
    for (i = 0; i < SC_NKNOB; i++)
        if (BO_KNOB[i][1] > BO_KNOB[i][0] && (kv[i] < BO_KNOB[i][0] || kv[i] > BO_KNOB[i][1]))
            kv[i] = BO_KNOB[i][3];
    for (i = 0; i < BO_NQ; i++)
        bo_q[i].at = 0;
    for (i = 0; i < BO_NSPARK; i++)
        bo_sp[i].t = 0.0f;
    for (i = 0; i < BO_NFLARE; i++)
        bo_fl[i].t = 0.0f;
    for (i = 0; i < BO_NSMOKE; i++)
        bo_sm[i].t = 0.0f;
    bo.seed = seed | 1u;
    m = sc_mood_base(kv[BK_MOOD], BO_NMOOD);
    bo.night = 0.08f + 0.2f * (float)(seed % 100u) * 0.01f;   /* (Natural: early in the night) */
    bo.hold = BO_MOOD_NIGHT[m];
    if (bo.hold >= 0.0f)
        bo.night = bo.hold;
    sc_glide_at(&bo.glide, bo.hold);
    bo.depth = 0.5f - 0.5f * fm_sin_turns(bo.night + 0.25f);
    bo.snow = (float)kv[BK_SNOW] * 0.01f;
    bo.cloud = fm_clampf((bo.snow - 0.55f) * 2.2f, 0.0f, 1.0f);
    bo.star.t = -1.0f;
    bo.star_next = 5.0f + 25.0f * (float)(seed % 64u) / 64.0f;
    bo.fb_sent = -1;
    bo.gust_next = 20.0f;
    bo.gust_dir = 1.0f;
    bo.surge_next = 12.0f;
    sc_seed(bo.seed * 2654435761u + 11u);
    for (i = 0; i < BO_NCUR; i++) {
        bo_cur_new(&bo_c[i], i);
        bo_c[i].lvl = bo_c[i].to = bo_lights() * (0.3f + 0.5f * sc_frand());
    }
    for (i = 0; i < BO_NFLAKE; i++) {                 /* the snow already falling */
        bo_f[i].on = 0;
        if ((float)i < bo.snow * (float)BO_NFLAKE)
            bo_flake_new(&bo_f[i], 0);
    }
    r8_dark(BO_DARK);
    cd_init(seed);
    kv[BK_ACT] = kv[BK_SNOW];                         /* (one knob: Snow, the notes with it) */
    cd_activity((float)kv[BK_ACT] * 0.01f);
    cd_echo_amount((float)kv[BK_ECHO] * 0.01f);
    cd_change_mode(1);
    if (m > 0)
        cd_tune(BO_MOOD_SCALE[m], BO_MOOD_KEY[m]);
    cd_range(BO_KLO, BO_KN);
    fm_part_patch(1, BO_TONE_SLOT[kv[BK_TONE] % BO_NTONE]);
    fm_part_patch(2, SC_PAD_SLOT[kv[BK_DRONET] % SC_NPADT]);   /* the drone */
    fm_part_patch(3, ZN_FURIN);                       /* a shooting star's chime */
    fm_part_patch(7, BO_BASS_SLOT[kv[BK_BASST] % BO_NBASS]);   /* the bass drone */
    fm_part_release(7, 7000);
    fm_part_keep(7, 1);
    fm_part_cutoff(2, kv[BK_SPACE]);                  /* the drone's Cutoff */
    fm_part_patch(5, ZN_RIN);                         /* (a big surge's low bowl: cd_heavy) */
    fm_part_release(1, 3000);
    fm_part_release(2, 9000);                     /* (the pad: a long fade, one chord into the next) */
    fm_part_release(3, 2600);
    fm_part_release(4, 7500);
    fm_part_release(5, 4000);
    bo_mix_levels();
    cd_drone(1);
    cd_pad_set(0, 0, 1);                              /* (no pad) */
    cd.no_rests = kv[BK_RESTS] == 1;
    fm_tape(PROJ_G(G_TAPE));                          /* (the FX's Tape) */
    bo_nature();
    bo.owl_next = 30.0f + 40.0f * sc_frand();
    bo.wind_sent = -1;
    cd_melody(kv[BK_MELODY] == 1);
    cd_arc_amount((float)kv[BK_ARC] * 0.01f);
    bo_depth_send();
}

SC_SMALL static void bo_leave(void)
{
    int b;
    if (bo.bass.on)
        fm_voice_off(BO_ID_BASS + bo.bass.bank);
    bo.bass.on = 0;
    fm_part_keep(7, 0);
    fm_part_cutoff(2, 100);
    cd_stop();
    fm_tape(0);                                       /* (the FX's Tape: the instrument's none) */
    fm_depth(0);
    r8_dark(0);
    for (b = 0; b < FM_NBED; b++)
        fm_bed(b, 0);
}

static void bo_step(uint32_t dt_ms)
{
    float dt = (float)dt_ms * 0.001f;
    int i;
    bo.t += dt;
    bo.ms += dt_ms;
    if (bo.hold < 0.0f) {                             /* Natural: the night goes round in half an hour */
        bo.night += dt * (1.0f / 1800.0f);
        if (bo.night >= 1.0f) {
            bo.night -= 1.0f;
            cd_dawn();
        }
        sc_glide_at(&bo.glide, bo.hold);
    } else
        bo.night = sc_glide(&bo.glide, bo.night, bo.hold, dt);
    bo.depth = 0.5f - 0.5f * fm_sin_turns(bo.night + 0.25f);
    {   /* the snow and the sky ease toward the knob: a storm closes the sky */
        float want = (float)bo.kv[BK_SNOW] * 0.01f;
        bo.snow += fm_clampf(want - bo.snow, -dt * 0.05f, dt * 0.05f);
        bo.cloud += fm_clampf(fm_clampf((bo.snow - 0.55f) * 2.2f, 0.0f, 1.0f) - bo.cloud, -dt * 0.04f, dt * 0.04f);
        bo.wind = 3.0f + 28.0f * bo.cloud;
    }
    {   /* the gusts: by themselves now and then (Gusts), or the top black key; up over ~2.5 s, down over ~8 s */
        float g = (float)PROJ_G(G_WINDRATE) * 0.01f, force = (float)PROJ_G(G_WINDFORCE) * 0.01f;   /* (the Elements
                                                                                                 * page's Wind, Gusts) */
        if (g > 0.0f && (bo.gust_next -= dt) <= 0.0f) {
            bo.gust_to = 1.0f;
            bo.gust_dir = sc_frand() < 0.7f ? 1.0f : -1.0f;
            bo.gust_next = 12.0f + 80.0f * (1.0f - g) * (0.5f + sc_frand());
            bo.gusts++;
        }
        if (bo.gust_to > 0.0f) {
            bo.gust = fm_minf(force, bo.gust + dt * 0.4f);
            if (bo.gust >= force)
                bo.gust_to = 0.0f;
        } else if (bo.gust > 0.0f)
            bo.gust = fm_maxf(0.0f, bo.gust - dt * 0.125f);
        sc_pad_cutoff(bo.kv[BK_SPACE], bo.gust);   /* (the wind opening the pad's Cutoff) */
        {
            int m = (int)(12.0f + 60.0f * bo.gust + 25.0f * bo.cloud);
            if (m / 4 != bo.wind_sent / 4) {
                fm_bed_mod(FM_BED_WIND, m);
                bo.wind_sent = m;
            }
        }
    }
    bo_aurora_step(dt);
    bo_snow_step(dt);
    for (i = 0; i < BO_NFLARE; i++)
        if (bo_fl[i].t > 0.0f)
            bo_fl[i].t -= dt;
    {   /* the chimney's smoke: a puff every second or so, rising, leaning with the wind */
        if ((bo.smoke_next -= dt) <= 0.0f) {
            bo.smoke_next = 0.9f + 0.6f * sc_frand();
            for (i = 0; i < BO_NSMOKE; i++)
                if (bo_sm[i].t <= 0.0f) {
                    bo_sm[i].x = bo.cab_x;
                    bo_sm[i].y = bo.cab_y;
                    bo_sm[i].t = 9.0f;
                    break;
                }
        }
        for (i = 0; i < BO_NSMOKE; i++)
            if (bo_sm[i].t > 0.0f) {
                bo_sm[i].t -= dt;
                bo_sm[i].y -= dt * 3.2f;
                bo_sm[i].x += dt * (1.2f + 0.4f * bo.wind + 25.0f * bo.gust * bo.gust_dir);
            }
    }
    {   /* a shooting star now and then on a clear night: a little chime */
        if (bo.star.t >= 0.0f) {
            bo.star.t += dt;
            bo.star.x += bo.star.vx * dt;
            bo.star.y += bo.star.vy * dt;
            if (bo.star.t > 0.8f)
                bo.star.t = -1.0f;
        } else if ((bo.star_next -= dt) <= 0.0f) {   /* (as often as the Elements page's Stars: 0 none, 50 about a
                                                    * minute apart, 100 every few seconds; never through a storm) */
            float st = (float)bo.kv[BK_STARS] * 0.01f;
            bo.star_next = (4.0f + 150.0f * (1.0f - st) * (1.0f - st)) * (0.6f + 0.8f * sc_frand());
            if (st > 0.0f && bo.cloud < 0.3f) {
                bo.star.t = 0.0f;
                bo.star.x = 30.0f + 180.0f * sc_frand();
                bo.star.y = 8.0f + 40.0f * sc_frand();
                bo.star.vx = (sc_frand() < 0.5f ? -1.0f : 1.0f) * (90.0f + 60.0f * sc_frand());
                bo.star.vy = 45.0f + 40.0f * sc_frand();
                bo.stars++;
                if (!cd_quiet())
                    cd_chime(bo.star.x / 240.0f, 2 + (int)(sc_rnd() % 2u), 0.55f);
            }
        }
    }
    {   /* the northern lights on the delay: the brighter they are, the longer its echoes ring (its feedback raised
         * from the FX page's toward 90 %; a quiet sky: a few points, a surge: much more) */
        int base = PROJ_G(G_DLYFB), fb = base + (int)((float)(90 - base) * fm_clampf((bo.aur - 0.3f) * 0.7f, 0.0f, 1.0f) + 0.5f);
        if (fb < base)
            fb = base;
        if (fb / 2 != bo.fb_sent / 2) {
            fm_fx(FX_DLY_FB, fb);
            bo.fb_sent = fb;
        }
    }
    cd_step(dt_ms);
    if (bo.stop_seen != (int)cd_stopped) {          /* Stop: the nature and the air too (and back with Play) */
        bo.stop_seen = (int)cd_stopped;
        bo_mix_levels();
        bo_nature();
    }
    cd_light(bo.night < 0.1f || bo.night > 0.9f ? SC_YO : SC_MINYO);
    bo_bass_step();
    if (bo.kv[BK_ANIMAL] && bo.kv[BK_CALLS] && (bo.owl_next -= dt) <= 0.0f) {   /* an animal, far off, now and then */
        bo.owl_next = sc_animal_wait(bo.kv[BK_CALLS]);   /* (the Animals page's Calls: how often, at random) */
        if (!cd_stopped && sc_animal_call(bo.kv[BK_ANIMAL], bo.kv[BK_ANIVOL]) >= 0)
            bo.owls++;
    }
    for (i = 0; i < BO_NQ; i++)
        if (bo_q[i].at && (int32_t)(bo.ms - bo_q[i].at) >= 0) {
            cd_voice(bo_q[i].id, bo_q[i].part, bo_q[i].cents, bo_q[i].vel, bo_q[i].pan, bo_q[i].dur);
            bo_q[i].at = 0;
        }
    bo_depth_send();
    bo_palette();
}

/* -------------------------------------------------------------------------------------------- the panel --- */
static void bo_flare(float x)
{
    int i, b = 0;
    for (i = 0; i < BO_NFLARE; i++)
        if (bo_fl[i].t < bo_fl[b].t)
            b = i;
    bo_fl[b].x = x;
    bo_fl[b].t = 5.0f;
}
SC_SMALL static void bo_key(int key, int on)
{
    int b;
    if (!on)
        return;
    for (b = 0; b < FM_NBLACK; b++)
        if (BLACK_K[b] == key) {
            if (b == FM_NBLACK - 1) {                 /* the top one: a gust of wind */
                bo.gust_to = 1.0f;
                bo.gust_dir = sc_frand() < 0.5f ? 1.0f : -1.0f;
                bo.gusts++;
            } else {                                  /* a low note, low to high; the nearest curtain surges with it */
                static const uint8_t BK_W[FM_NBLACK - 1] = {0, 2, 3, 5, 7, 8, 10, 12, 13, 15};
                float x = 12.0f + 216.0f * (float)BK_W[b] / (float)(FM_NWHITE - 1), bd = 1e9f;
                int j, best = 0;
                for (j = 0; j < BO_NCUR; j++) {
                    float d = fm_fabsf((bo_c[j].x0 + bo_c[j].x1) * 0.5f - x);
                    if (d < bd) {
                        bd = d;
                        best = j;
                    }
                }
                if (bo_c[best].lvl < 0.15f) {         /* (none near and lit: one comes to it) */
                    bo_c[best].x0 = x - 60.0f;
                    bo_c[best].x1 = x + 60.0f;
                }
                bo_c[best].surge_up = 0.8f;
                bo_flare(x);
                cd_note_key(BO_KLO - 3 + BK_W[b], x / 240.0f, 0.7f, 3500, 1, 0u);   /* (a low note) */
            }
            bo.keys++;
            return;
        }
    for (b = 0; b < FM_NWHITE; b++)
        if (WHITE_K[b] == key) {
            int k = b + BO_KLO;
            float x = 12.0f + 216.0f * (float)b / (float)(FM_NWHITE - 1);
            cd_note_key(k, x / 240.0f, 0.5f + 0.25f * (1.0f - (float)b / (float)(FM_NWHITE - 1)), 1800, 1, 0u);
            bo_flare(x);
            bo_spark(x, BO_LAKE_BOT + 18.0f + 30.0f * sc_frand());
            bo.keys++;
            return;
        }
}

SC_SMALL static void bo_knob(int i, int32_t e)
{
    if (i == BK_MOOD) {
        int m = sc_mood_base(bo.kv[BK_MOOD], BO_NMOOD), j;
        (void)e;
        for (j = 1; j < SC_NUSED; j++)
            bo_knob(j, 0);
        cd_tune(BO_MOOD_SCALE[m], BO_MOOD_KEY[m]);
        bo.hold = BO_MOOD_NIGHT[m];
        bo_mix_levels();
        bo_depth_send();
        return;
    }
    if (i < 0 || i >= SC_NKNOB || BO_KNOB[i][1] <= BO_KNOB[i][0])
        return;
    if (i == BK_RESTS) {                          /* (on, off: round) */
        sc_knob_wrap(&bo.kv[i], e, BO_KNOB[i][0], BO_KNOB[i][1]);
        cd.no_rests = bo.kv[BK_RESTS] == 1;
        return;
    }
    if (i == BK_BASST || i == BK_DRONET || i == BK_ANIMAL) {   /* (lists: round) */
        sc_knob_wrap(&bo.kv[i], e, BO_KNOB[i][0], BO_KNOB[i][1]);
        if (i == BK_BASST) {
            fm_part_patch(7, BO_BASS_SLOT[bo.kv[i] % BO_NBASS]);
            bo.bass.cents = 1e9f;                 /* (the new sound: the note again) */
        } else if (i == BK_DRONET)
            fm_part_patch(2, SC_PAD_SLOT[bo.kv[i] % SC_NPADT]);
        else if (e)
            bo.owl_next = 2.0f;                   /* (a new animal: heard soon) */
        return;
    }
    if (i == BK_AIRIS) {                          /* (the Texture: a list, round) */
        sc_knob_wrap(&bo.kv[i], e, BO_KNOB[i][0], BO_KNOB[i][1]);
        bo_nature();
        return;
    }
    if (i == BK_TONE || i == BK_MELODY)
        sc_knob_wrap(&bo.kv[i], e, BO_KNOB[i][0], BO_KNOB[i][1]);
    else
        sc_knob_turn(&bo.kv[i], e, BO_KNOB[i][0], BO_KNOB[i][1], BO_KNOB[i][2]);
    switch (i) {
    case BK_SPACE: sc_pad_cutoff(bo.kv[i], bo.gust); break;   /* (the pad's Cutoff, the wind opening it) */
    case BK_ACT: cd_activity((float)bo.kv[BK_ACT] * 0.01f); break;
    case BK_STARS:                                    /* (more stars: the next one sooner) */
        if (bo.star_next > 4.0f + 150.0f * (1.0f - (float)bo.kv[i] * 0.01f) * (1.0f - (float)bo.kv[i] * 0.01f))
            bo.star_next = 1.0f + 3.0f * sc_frand();
        break;
    case BK_SNOW:                                     /* (Snow: the snowfall and, with it, how many notes) */
        bo.kv[BK_ACT] = bo.kv[BK_SNOW];
        cd_activity((float)bo.kv[BK_ACT] * 0.01f);
        break;
    case BK_TONE: fm_part_patch(1, BO_TONE_SLOT[bo.kv[BK_TONE] % BO_NTONE]); break;
    case BK_ECHO: cd_echo_amount((float)bo.kv[BK_ECHO] * 0.01f); break;
    case BK_MELODY: cd_melody(bo.kv[BK_MELODY] == 1); break;
    case BK_ARC: cd_arc_amount((float)bo.kv[BK_ARC] * 0.01f); break;
    case BK_DEPTH: bo_depth_send(); break;
    case BK_NOTES: case BK_DRONE: case BK_BASS: bo_mix_levels(); break;
    case BK_AIR: bo_nature(); break;
    default: break;
    }
}

SC_SMALL static void bo_knob_text(int i, char *name, char *val)
{
    static const char *const N[SC_NKNOB] = {"Mood", "Activity", "Note", "Cutoff", "Note", "Pad", "Texture", "Bass",
                                            "Texture", "Snow", "Echo", "Warmth", "Lights", "Gusts", "Phrases",
                                            "Tide", 0, 0, 0, 0, "Bass", "Pad", "Rests", "Stars", "Nature",
                                            "Nature Vol", 0, 0, 0, 0, 0, 0, "Animals", "Animal Vol", "Calls", 0};
    if (i < 0 || i >= SC_NKNOB || !N[i] || BO_KNOB[i][1] <= BO_KNOB[i][0]) {
        name[0] = val[0] = 0;
        return;
    }
    copy_str(name, N[i], 11);
    switch (i) {
    case BK_MOOD: copy_str(val, BO_MOOD_NAME[sc_mood_base(bo.kv[BK_MOOD], BO_NMOOD)], 11); break;
    case BK_TONE: copy_str(val, BO_TONE_NAME[bo.kv[BK_TONE] % BO_NTONE], 11); break;
    case BK_AIRIS: copy_str(val, SC_TEX[bo.kv[BK_AIRIS] % SC_NTEX].name, 11); break;
    case BK_MELODY: copy_str(val, bo.kv[BK_MELODY] ? "Loops" : "Free", 11); break;
    case BK_BASST: copy_str(val, BO_BASS_NAME[bo.kv[i] % BO_NBASS], 11); break;
    case BK_DRONET: copy_str(val, SC_PAD_NAME[bo.kv[i] % SC_NPADT], 11); break;
    case BK_BASS: if (!bo.kv[i]) { copy_str(val, "Off", 11); break; } itoa_u((uint32_t)bo.kv[i], val); break;
    case BK_RESTS: copy_str(val, bo.kv[i] ? "Off" : "On", 11); break;
    case BK_ANIMAL: copy_str(val, SC_AN_NAME[bo.kv[i] % SC_NAN], 11); break;
    case BK_CALLS: if (!bo.kv[i]) { copy_str(val, "Never", 11); break; } itoa_u((uint32_t)bo.kv[i], val); break;
    default: itoa_u((uint32_t)bo.kv[i], val); break;
    }
}

/* a new picture (PLAY; the glue fades through dark): the mountains, the shore, the cabin, the spruces, the stars */
SC_SMALL static void bo_regrow(uint32_t seed)
{
    bo.seed = seed | 1u;
    bo_background();
}

SC_SMALL static void bo_mood_kv(int m, int16_t *kv)
{
    bo_defaults(kv);
    m = sc_mood_base(m, BO_NMOOD);
    kv[BK_MOOD] = (int16_t)m;
    sc_mood_set(kv, BO_MOODS[m], 10);
}
static const char *bo_mood_name(int m) { return BO_MOOD_NAME[sc_mood_base(m, BO_NMOOD)]; }

static const scene_t SCENE_BOREAL = {"Boreal", 1, bo_defaults, bo_enter, bo_leave, bo_background, bo_step, bo_draw, bo_key,
                                     bo_knob, bo_knob_text, bo_regrow, BO_SOUND, 0, 0, BO_NMOOD, bo_mood_kv,
                                     bo_mood_name, 0, BO_KNOB};
