/* SPDX-License-Identifier: GPL-3.0-only */
/* Automne: the boreal forest in autumn, in Quebec. A lake below hills covered in color (maples red and orange,
 * birches gold, the dark green of the spruces and firs between), their colors upside down in the water; a big red
 * maple and a white birch on the shore close by. Leaves fall from them, and drift in from beyond: a leaf landing on
 * the water is a note (where it lands across picks it; the conductor keeps them in the chord, never too many) with
 * its ripple; one landing on the shore, a softer one. A gust of wind tears a flurry of leaves loose, and a slow
 * swell rises with it. A loon on the lake, geese crossing the sky now and then (a little chime).
 * In Natural the day goes round in half an hour: misty dawn, the clear morning, golden afternoon, dusk.
 *
 *   KNOB 1 Activity   2 Instrument (Piano, Rhodes, Sine, Kalimba, Music Box, Vibes, Handpan, Harp, Koto, Mallet,
 *                     Bell, Ice, Furin)   3 Space (reverb)
 *   MIX: Notes, Drone, Air, Pad (the swells' level)
 *   NATURE: Wind (how often it gusts), Mist, Air Type, Leaves (how many fall)
 *   MUSIC: Echo, Warmth, Phrases (Free, Loops), Tide
 *   SOUND: Pad (Aurora, Abyss, Glass, Choir, Strings, Breath, Soft), Bass (a low drone: its level, 0 off), Bass Type, Drone Type
 *   WILD: Nature (Off, Brook, Trickle, Fire, Lake Ice, Deep), Nature Vol, Animals (Off, Owl, Loon, Wolf, Bullfrog,
 *         All), Calls (how often)
 *   White keys  a note at once; a leaf lets go above where the key is, and the water rings there
 *   Black keys  a swell each, low to high; the top one: a gust of wind
 *
 * The world is 240 x 240; drawing scales by r8_fb.w / 240 for pixel art. Every loop has a fixed bound. */
#define AU_LAKE 136.0f                          /* the far shore (the lake's top) */
#define AU_SHORE 184.0f                         /* the near shore: the ground from here down */
#define AU_NLEAF 56
#define AU_NRIP 8
#define AU_NQ 4
#define AU_KLO 6
#define AU_KN 9
#define AU_NTONE 13
#define AU_SOUND 1
#define AU_ID_SWELL (FM_VOICE_ID + 48)          /* swells: + 48 .. 53 */
#define AU_ID_BASS (FM_VOICE_ID + 56)           /* the bass drone: + 56, 57 */
enum { AU_SKY = 0, AU_HILL = 48, AU_REFL = 96, AU_WATER = 120, AU_GND = 128, AU_BARK = 136, AU_BIRCH = 139,
       AU_MAPLE = 142, AU_GOLD = 150, AU_SPRUCE = 154, AU_LEAF = 158, AU_RIP = 166, AU_MIST = 169, AU_LOON = 173,
       AU_GOOSE = 176 };
/* AU_SKY 48; the hills 3 x 16 (far, middle, near: eight hues, two shades each); their reflections 3 x 8; the water
 * 8; the ground 8; bark 3; birch 3 (white, its marks, shade); the maple's crown 8; the birch's crown 4; spruces 4;
 * falling leaves 8; ripples 3; mist 4; the loon 3; geese 1 */

enum { AK_MOOD, AK_ACT, AK_TONE, AK_SPACE, AK_NOTES, AK_DRONE, AK_AIR, AK_PADL, AK_AIRIS, AK_LEAVES, AK_ECHO,
       AK_DEPTH, AK_WIND, AK_MIST, AK_MELODY, AK_ARC,
       AK_PAD = SC_EXT0, AK_BASS, AK_BASST, AK_DRONET, AK_NATURE, AK_NATVOL, AK_WILD3, AK_WILD4,
       AK_PADMODE, AK_VOICING, AK_PADOCT, AK_RESTS, AK_ANIMAL, AK_ANIVOL, AK_CALLS };
static const int16_t AU_KNOB[SC_NKNOB][4] = {   /* lo, hi, step, default; SPACE is the reverb (P_REVERB) */
    {0, 4, 1, 0}, {0, 100, 1, 30}, {0, AU_NTONE - 1, 1, 0}, {0, 0, 0, 0},     /* Mood, Activity, Instrument, Space */
    {0, 100, 1, 55}, {0, 100, 1, 35}, {0, 100, 1, 30}, {0, 100, 1, 40},       /* Notes, Drone, Air, Pad */
    {0, 3, 1, FM_AIR_BREEZE}, {0, 100, 1, 45}, {0, 100, 1, 45}, {0, 100, 1, 15},   /* Air Type, Leaves, Echo, Warmth */
    {0, 100, 1, 35}, {0, 100, 1, 40}, {0, 1, 1, 0}, {0, 100, 1, 50},          /* Wind, Mist, Phrases, Tide */
    {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0},                   /* (the Key page: the glue's) */
    {0, 6, 1, 0}, {0, 100, 1, 25}, {0, 2, 1, 0}, {0, 2, 1, 1},     /* Sound: Pad, Bass, Bass Type, Drone */
    {0, 5, 1, 1}, {0, 100, 1, 35}, {0, 0, 0, 0}, {0, 0, 0, 0},                /* Wild: Nature (Brook), Nature Vol */    {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 2, 1, 1}, {0, 1, 1, 0},                   /* Pad: Mode (Swells), Voicing (Close),
                                                                               * Octave (Mid), Rests (On) */
    {0, SC_NAN - 1, 1, SC_AN_LOON}, {0, 100, 1, 45}, {0, 100, 1, 30}, {0, 0, 0, 0},   /* Fauna: Animals, Animal Vol,
                                                                               * Calls */
};
#define AU_NMOOD 5
static const char *const AU_MOOD_NAME[AU_NMOOD] = {"Natural", "Mist", "Golden", "Windy", "Dusk"};
static const float AU_MOOD_DAY[AU_NMOOD] = {-1.0f, 0.06f, 0.6f, 0.4f, 0.86f};
static const int8_t AU_MOOD_SCALE[AU_NMOOD] = {-1, SC_YO, CD_MAJOR, CD_MINOR, CD_PHRYG};
static const float AU_MOOD_KEY[AU_NMOOD] = {0.0f, 0.0f, 0.0f, -300.0f, -500.0f};
static const sc_set_t AU_MOODS[AU_NMOOD][10] = {
    {{AK_ACT, 30}, {AK_NOTES, 55}, {AK_DRONE, 35}, {AK_AIR, 30}, {AK_PADL, 40}, {AK_LEAVES, 45}, {AK_WIND, 35},
     {AK_MIST, 40}, {AK_ECHO, 45}, {AK_DEPTH, 15}},
    {{AK_ACT, 22}, {AK_NOTES, 50}, {AK_DRONE, 40}, {AK_AIR, 15}, {AK_PADL, 45}, {AK_LEAVES, 20}, {AK_WIND, 10},
     {AK_MIST, 90}, {AK_ECHO, 60}, {AK_DEPTH, 30}},  /* (the morning: still, the mist on the water) */
    {{AK_ACT, 35}, {AK_NOTES, 60}, {AK_DRONE, 30}, {AK_AIR, 30}, {AK_PADL, 35}, {AK_LEAVES, 55}, {AK_WIND, 30},
     {AK_MIST, 0}, {AK_ECHO, 40}, {AK_DEPTH, 5}},  /* (the afternoon light, warm) */
    {{AK_ACT, 45}, {AK_NOTES, 50}, {AK_DRONE, 35}, {AK_AIR, 60}, {AK_PADL, 50}, {AK_LEAVES, 100}, {AK_WIND, 90},
     {AK_MIST, 0}, {AK_ECHO, 35}, {AK_DEPTH, 20}},  /* (the wind taking the leaves) */
    {{AK_ACT, 15}, {AK_NOTES, 45}, {AK_DRONE, 50}, {AK_AIR, 20}, {AK_PADL, 50}, {AK_LEAVES, 25}, {AK_WIND, 15},
     {AK_MIST, 30}, {AK_ECHO, 65}, {AK_DEPTH, 40}},  /* (the last light: sparse, low) */
};
static const uint8_t AU_TONE_SLOT[AU_NTONE] = {ZN_PIANO, ZN_RHODES, ZN_SINE, ZN_KALIMBA, ZN_MUSIC_BOX, ZN_VIBES, ZN_HANDPAN,
                                               ZN_HARP, FM_P_KOTO, ZN_MALLET, ZN_BELL, ZN_ICE, ZN_FURIN};
static const char *const AU_TONE_NAME[AU_NTONE] = {"Piano", "Rhodes", "Sine", "Kalimba", "Music Box", "Vibes", "Handpan",
                                                   "Harp", "Koto", "Mallet", "Bell", "Ice", "Furin"};
#define AU_NPAD 7
static const uint8_t AU_PAD_SLOT[AU_NPAD] = {ZN_AURORA, ZN_ABYSS, ZN_GLASS_PAD, ZN_CHOIR, ZN_STRINGS, ZN_BREATH, ZN_SOFT_SWELL};
static const char *const AU_PAD_NAME[AU_NPAD] = {"Aurora", "Abyss", "Glass", "Choir", "Strings", "Breath", "Soft"};
static const uint8_t AU_BASS_SLOT[3] = {ZN_SUB_BASS, ZN_PULSE_BASS, ZN_GROWL_BASS};
static const char *const AU_BASS_NAME[3] = {"Sub", "Pulse", "Growl"};
static const uint8_t AU_DRONE_SLOT[3] = {ZN_DARK_DRONE, ZN_DEEP_PAD, ZN_SOFT_PAD};
static const char *const AU_DRONE_NAME[3] = {"Dark", "Deep", "Soft"};
static const int8_t AU_NAT_STYLE[6] = {-1, FM_WATER_BROOK, FM_WATER_TRICKLE, FM_WATER_FIRE, FM_WATER_ICE, FM_WATER_DEEP};
static const char *const AU_NAT_NAME[6] = {"Off", "Brook", "Trickle", "Fire", "Lake Ice", "Deep"};
/* the foliage: eight hues (the light shade; the dark one a third darker): spruce green, fir green, scarlet maple,
 * crimson, orange, gold (birch, aspen), yellow, rust (oak, larch) */
static const uint32_t AU_HUES[8] = {0x234A30u, 0x2E5A34u, 0xD8301Eu, 0xA8182Au, 0xF07A1Cu, 0xF2B428u, 0xE8D040u,
                                    0x9A4A1Eu};
static const uint8_t AU_HUE_W[8] = {5, 3, 4, 2, 4, 4, 2, 2};   /* (how often each: a weight of 26) */

typedef struct {
    float x, y, d, ph, vx;                      /* where; depth (0 far .. 1 near); its flutter; its drift */
    uint8_t on, hue;                            /* its color: 0..7 of AU_LEAF */
    uint8_t front;                              /* from the two trees close by: in front of them (else behind) */
} au_leaf_t;
static au_leaf_t au_l[AU_NLEAF];
static struct {
    float x, y, t;
} au_rp[AU_NRIP];
static struct {
    uint32_t seed, ms;
    int16_t *kv;
    float t, day, hold, light, gust, gust_to, gust_dir, gust_next, mist, spawn;
    float loon_x, loon_v, loon_dive, geese_x, geese_y, geese_next;
    float maple_x, maple_y, birch_x, birch_y;   /* the two crowns' centers (leaves come from them) */
    sc_glide_t glide;
    int depth_sent, wind_sent, swell_n, geese_on;
    uint32_t landed, gusts, keys, swells, calls, geese, basses;
    float call_next;
    struct {
        int on, bank;
        float cents;
    } bass;
} au;

static float au_scale(void) { return (float)r8_fb.w / 240.0f; }
/* the trees close by (the maple, the birch, the spruces on the shore) stand in front: what is behind them (the lake's
 * leaves, ripples, the loon, the geese) is drawn only where they are not */
static int au_tree_px(uint8_t p) { return p >= AU_BARK && p < AU_SPRUCE + 4; }
static void au_back_pset(surf_t *s, int32_t x, int32_t y, uint8_t c)
{
    if (x >= 0 && y >= 0 && x < s->w && y < s->h && !au_tree_px(s->px[y * s->w + x]))
        s->px[y * s->w + x] = c;
}
static void au_back_rect(surf_t *s, int32_t x, int32_t y, int32_t w, int32_t h, uint8_t c)
{
    int32_t i, j;
    for (j = 0; j < h && j < 16; j++)
        for (i = 0; i < w && i < 32; i++)
            au_back_pset(s, x + i, y + j, c);
}
static float au_land_y(float d) { return AU_LAKE + 3.0f + d * (236.0f - AU_LAKE); }   /* far ones on the far water */
static uint32_t au_hash(int32_t x, int32_t y)
{
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + au.seed;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}
static float au_ridge(float x, int layer, float salt)   /* a hill layer's ridge (world y) */
{
    static const float BASE[3] = {84.0f, 100.0f, 116.0f}, AMP[3] = {9.0f, 10.0f, 8.0f};
    float s = salt + 1.7f * (float)layer;
    return BASE[layer] + AMP[layer] * fm_sin_turns(x * (0.0045f + 0.002f * (float)layer) + s) +
           0.5f * AMP[layer] * fm_sin_turns(x * 0.013f + 2.1f * s) + 2.0f * fm_sin_turns(x * 0.05f + 3.3f * s) +
           1.2f * fm_sin_turns(x * 0.21f + s);   /* (the treetops' little bumps) */
}

/* ------------------------------------------------------------------------------------------------ palette --- */
static void au_palette(void)
{
    float d = au.day, gold = fm_clampf(1.0f - fm_fabsf(d - 0.66f) * 4.0f, 0.0f, 1.0f),   /* golden hour */
          dawn = fm_clampf(1.0f - d * 6.0f, 0.0f, 1.0f), dusk = fm_clampf((d - 0.72f) * 4.0f, 0.0f, 1.0f),
          lt = 1.0f - 0.55f * dusk - 0.25f * dawn;   /* how much light */
    uint32_t warm = r8_mix(0xFFFFFFu, 0xFFC890u, 0.6f * gold + 0.5f * dusk + 0.3f * dawn);   /* the light's tint */
    int i, l;
    au.light = lt;
    {   /* the sky: clear autumn blue; pink and pale at dawn; warm at the golden hour; violet and orange at dusk */
        uint32_t top = 0x2F6FC8u, low = 0xA8D0F0u;
        top = r8_mix(top, 0x6A80B8u, dawn);
        low = r8_mix(low, 0xF4C8C0u, dawn);
        low = r8_mix(low, 0xF8D8A0u, 0.7f * gold);
        top = r8_mix(top, 0x2A2A6Au, dusk);
        low = r8_mix(low, 0xF08850u, dusk);
        r8_pal_ramp(AU_SKY, 48, top, low);
    }
    for (l = 0; l < 3; l++) {                    /* the hills: far ones hazed toward the sky (blue), near ones clear */
        float haze = l == 0 ? 0.5f : l == 1 ? 0.25f : 0.06f;
        uint32_t sky = r8_base[AU_SKY + 44];
        for (i = 0; i < 8; i++) {
            uint32_t c = r8_mix(AU_HUES[i], 0x000000u, 1.0f - lt);
            c = r8_mix(c, r8_mix(c, warm, 0.5f), 0.4f);
            c = r8_mix(c, sky, haze);
            r8_pal_set(AU_HILL + l * 16 + i, c);
            r8_pal_set(AU_HILL + l * 16 + 8 + i, r8_mix(c, 0x000000u, 0.32f - 0.12f * haze));
            r8_pal_set(AU_REFL + l * 8 + i, r8_mix(r8_mix(c, 0x0A2240u, 0.5f), sky, 0.1f));   /* (in the water:
                                                       * darker, bluer) */
        }
    }
    {   /* the water: the sky's colors, deeper; its lines */
        uint32_t s0 = r8_mix(r8_base[AU_SKY + 40], 0x0E2440u, 0.45f), s1 = r8_mix(r8_base[AU_SKY + 10], 0x0A1830u, 0.6f);
        r8_pal_ramp(AU_WATER, 6, s0, s1);
        r8_pal_set(AU_WATER + 6, r8_mix(s0, 0xFFFFFFu, 0.35f));   /* (a glint line) */
        r8_pal_set(AU_WATER + 7, r8_mix(s1, 0x000000u, 0.3f));
    }
    {   /* the shore: dry grass, ochre and brown, leaves fallen on it */
        uint32_t g0 = r8_mix(r8_mix(0xA88A4Au, 0x000000u, 1.0f - lt), warm, 0.25f),
                 g1 = r8_mix(r8_mix(0x5A4424u, 0x000000u, 1.0f - lt), warm, 0.15f);
        r8_pal_ramp(AU_GND, 8, g0, g1);
    }
    {
        uint32_t k = r8_mix(0xFFFFFFu, 0x000000u, 1.0f - lt);
        r8_pal_ramp(AU_BARK, 3, r8_mix(0x5A3E2Cu, k, 0.0f), 0x24180Eu);
        r8_pal_set(AU_BIRCH, r8_mix(r8_mix(0xF0EEE4u, 0x000000u, 1.0f - lt), warm, 0.3f));
        r8_pal_set(AU_BIRCH + 1, 0x24201Cu);
        r8_pal_set(AU_BIRCH + 2, r8_mix(r8_base[AU_BIRCH], 0x6A6A70u, 0.45f));
        for (i = 0; i < 8; i++)                   /* the maple's crown: scarlet to orange, lit to shaded */
            r8_pal_set(AU_MAPLE + i, r8_mix(r8_mix(r8_mix(0xF0441Eu, 0xF8901Cu, (float)(i & 3) / 3.0f), 0x000000u,
                                                   (1.0f - lt) + (i >= 4 ? 0.3f : 0.0f)), warm, 0.2f));
        for (i = 0; i < 4; i++)                   /* the birch's: gold */
            r8_pal_set(AU_GOLD + i, r8_mix(r8_mix(r8_mix(0xFAD040u, 0xE8A020u, (float)(i & 1)), 0x000000u,
                                                  (1.0f - lt) + (i >= 2 ? 0.3f : 0.0f)), warm, 0.2f));
        r8_pal_ramp(AU_SPRUCE, 4, r8_mix(0x2A5434u, 0x000000u, 1.0f - lt), r8_mix(0x0E2414u, 0x000000u, 1.0f - lt));
        for (i = 0; i < 8; i++) {                 /* leaves falling: their own colors, near and bright */
            static const uint32_t LC[8] = {0xF03A1Cu, 0xC81E28u, 0xF8801Cu, 0xFAB82Au, 0xF0D840u, 0xB85A1Eu, 0xE85A20u, 0xFFA030u};
            r8_pal_set(AU_LEAF + i, r8_mix(r8_mix(LC[i], 0x000000u, 1.0f - lt), warm, 0.15f));
        }
    }
    r8_pal_ramp(AU_RIP, 3, r8_mix(r8_base[AU_WATER + 1], 0xFFFFFFu, 0.5f), r8_base[AU_WATER + 2]);
    {   /* the mist: the morning's white over the water (the knob, the dawn), thinning to nothing */
        uint32_t m = r8_mix(0xF0F0F4u, r8_base[AU_SKY + 40], 0.3f);
        for (i = 0; i < 4; i++)
            r8_pal_set(AU_MIST + i, m);
    }
    r8_pal_set(AU_LOON, r8_mix(0x101418u, 0x000000u, 1.0f - lt));
    r8_pal_set(AU_LOON + 1, r8_mix(0xE8ECF0u, 0x000000u, 1.0f - lt));
    r8_pal_set(AU_LOON + 2, r8_mix(0x1A3A2Au, 0x000000u, 1.0f - lt));
    r8_pal_set(AU_GOOSE, r8_mix(0x2A2A30u, r8_base[AU_SKY + 10], 0.25f));
    r8_pal_commit(0xFFFFFFu, 0, 0);
}

/* ------------------------------------------------------------------------------------------- background --- */
static int au_pick_hue(uint32_t h)              /* a hue by its weight */
{
    int w = (int)(h % 26u), i;
    for (i = 0; i < 8; i++) {
        w -= AU_HUE_W[i];
        if (w < 0)
            return i;
    }
    return 0;
}
SC_SMALL static void au_crown(surf_t *s, float k, float cx, float cy, float r, int base, int n, int nb)
{   /* a broadleaf crown: clumps of leaves, lit above left, shaded below right */
    int i;
    for (i = 0; i < nb; i++) {                   /* (shaded clumps first, the lit ones over them) */
        float a = sc_frand(), rr = r * fm_sqrtf(sc_frand()), x = cx + 1.15f * rr * fm_sin_turns(a),
              y = cy + 0.85f * rr * fm_sin_turns(a + 0.25f), cr = r * (0.09f + 0.1f * sc_frand());
        int sh = i < nb / 2 || y > cy + 0.25f * r || x > cx + 0.45f * r ? n : 0;
        r8_disc(s, x * k, y * k, cr * k, (uint8_t)(base + sh + (int)(sc_rnd() % (uint32_t)n)));
    }
    for (i = 0; i < nb * 2; i++) {               /* (single leaves around its edge: never a smooth ball) */
        float a = sc_frand(), rr = r * (0.85f + 0.3f * sc_frand());
        r8_pset(s, (int32_t)((cx + 1.15f * rr * fm_sin_turns(a)) * k), (int32_t)((cy + 0.85f * rr * fm_sin_turns(a + 0.25f)) * k),
                (uint8_t)(base + (int)(sc_rnd() % (uint32_t)(2 * n))));
    }
}
SC_SMALL static void au_background(void)
{
    surf_t *s = &r8_bg;
    float k = au_scale(), salt;
    int32_t x, y, W = s->w, H = s->h, yl = (int32_t)(AU_LAKE * k), ys = (int32_t)(AU_SHORE * k);
    int i, j;
    sc_seed(au.seed);
    salt = sc_frand();
    r8_vgrad_wide(s, 0, yl, AU_SKY, 48, 8);
    {   /* the hills: three layers of forest, far to near; each a dark understory, then crowns, bottom up, round
         * and overlapping, the colors of the season (a crown's lit side lighter); the ridge their tops */
        int l;
        for (l = 0; l < 3; l++) {
            float cr = l == 0 ? 2.2f : l == 1 ? 3.2f : 4.4f;
            int n = l == 0 ? 900 : l == 1 ? 560 : 340;
            for (x = 0; x < W; x++) {
                int32_t y0 = (int32_t)((au_ridge(((float)x + 0.5f) / k, l, salt) + cr) * k);
                for (y = y0 < 0 ? 0 : y0; y < yl && y < H; y++)
                    s->px[y * W + x] = (uint8_t)(AU_HILL + l * 16 + 8 + (((uint32_t)x * 7u + (uint32_t)y * 3u) % 3u == 0u ? 0 : 1));
            }
            for (i = 0; i < n; i++) {             /* (from the water up: the far ones painted first) */
                float u = (float)i / (float)n, cx = 240.0f * sc_frand(), top = au_ridge(cx, l, salt),
                      cy = AU_LAKE + 2.0f - (AU_LAKE + 2.0f - top - cr * 0.6f) * fm_sqrtf(u) * (0.92f + 0.08f * sc_frand()),
                      r = cr * (0.7f + 0.5f * sc_frand());
                int hue = au_pick_hue(sc_rnd());
                if (hue < 2) {                    /* a spruce or a fir: a narrow point, dark */
                    r8_tri(s, cx * k, (cy - 2.6f * r) * k, (cx - 0.8f * r) * k, (cy + 0.6f * r) * k, (cx + 0.8f * r) * k,
                           (cy + 0.6f * r) * k, (uint8_t)(AU_HILL + l * 16 + 8 + hue));
                    continue;
                }
                r8_disc(s, cx * k, cy * k, r * k, (uint8_t)(AU_HILL + l * 16 + 8 + hue));
                r8_disc(s, (cx - 0.3f * r) * k, (cy - 0.3f * r) * k, 0.62f * r * k, (uint8_t)(AU_HILL + l * 16 + hue));
            }
        }
    }
    for (y = yl; y < ys && y < H; y++) {         /* the lake: the hills upside down, a little broken; the sky's
                                                  * color between */
        int32_t dy = y - yl, src = yl - 1 - dy * 92 / 100;
        float wob = (1.0f + 3.0f * (float)dy / (float)(ys - yl + 1)) * k;   /* (more broken nearer) */
        for (x = 0; x < W; x++) {
            int32_t sx = x + (int32_t)(wob * fm_sin_turns((float)y * 0.37f / k + (float)(x >> 3) * 0.07f)), p;
            uint8_t c;
            sx = sx < 0 ? 0 : sx >= W ? W - 1 : sx;
            p = src < 0 ? AU_SKY : s->px[(src < 0 ? 0 : src) * W + sx];
            if (p >= AU_HILL && p < AU_REFL) {
                int l = (p - AU_HILL) / 16, hue = (p - AU_HILL) & 7;
                c = (uint8_t)(AU_REFL + l * 8 + hue);
            } else
                c = (uint8_t)(AU_WATER + (dy * 6 / (ys - yl + 1)));
            if (dy < (int32_t)k + 1)
                c = AU_WATER + 6;                 /* (the far shore's bright line) */
            else if (((y + (x >> 5)) % (int32_t)(4.0f * k + 1.0f)) == 0 && r8_dith(x, y, 7))
                c = (uint8_t)(c >= AU_WATER ? AU_WATER + 6 : AU_WATER + 1);   /* (a glint line on the water) */
            s->px[y * W + x] = c;
        }
    }
    for (y = ys; y < H; y++) {                   /* the near shore: grass, its fallen leaves */
        float wy = ((float)y + 0.5f) / k;
        for (x = 0; x < W; x++) {
            float wx = ((float)x + 0.5f) / k, e = AU_SHORE + 2.0f * fm_sin_turns(wx * 0.017f + salt);
            int f;
            if (wy < e) {
                s->px[y * W + x] = (uint8_t)(AU_WATER + 5);
                continue;
            }
            f = (int)((wy - e) * 7.0f * 16.0f / (240.0f - e)) + (int)(au_hash(x >> 1, y) % 9u) - 4;   /* (grass: rough) */
            f = f < 0 ? 0 : f > 111 ? 111 : f;
            s->px[y * W + x] = (uint8_t)(AU_GND + (f >> 4) + r8_dith(x, y, f & 15));
            if ((au_hash(x, y) & 63u) == 0u)      /* (a fallen leaf) */
                s->px[y * W + x] = (uint8_t)(AU_LEAF + (au_hash(y, x) & 7u));
        }
    }
    for (i = 0; i < 3; i++) {                    /* spruces on the shore, dark among the color */
        float tx = 150.0f + 30.0f * (float)i + 10.0f * sc_frand(), top = 118.0f + 14.0f * sc_frand(), base = AU_SHORE + 6.0f;
        for (j = 0; j < 6; j++) {
            float u = (float)j / 5.0f, ty = top + (base - top) * 0.8f * u, w = 2.0f + 7.0f * u;
            r8_tri(s, tx * k, (ty - 2.0f) * k, (tx - w) * k, (ty + (base - top) * 0.22f) * k, (tx + w) * k,
                   (ty + (base - top) * 0.22f) * k, (uint8_t)(AU_SPRUCE + (j & 1) + 1));
        }
    }
    {   /* the birch, right: a white trunk with its black marks, a gold crown */
        float bx = 196.0f + 18.0f * sc_frand(), top = 70.0f + 14.0f * sc_frand();
        r8_limb(s, bx * k, 238.0f * k, 7.0f * k, bx * k, top * k, 3.0f * k, AU_BIRCH);
        r8_limb(s, (bx + 2.0f) * k, 238.0f * k, 2.0f * k, (bx + 1.0f) * k, top * k, 1.0f * k, AU_BIRCH + 2);
        r8_limb(s, bx * k, (top + 40.0f) * k, 2.0f * k, (bx - 22.0f) * k, (top + 18.0f) * k, 1.0f * k, AU_BIRCH);
        r8_limb(s, bx * k, (top + 30.0f) * k, 2.0f * k, (bx + 20.0f) * k, (top + 12.0f) * k, 1.0f * k, AU_BIRCH);
        for (j = 0; j < 14; j++) {
            float my = top + 20.0f + 150.0f * sc_frand();
            r8_rect(s, (int32_t)((bx - 3.0f + 2.0f * sc_frand()) * k), (int32_t)(my * k), (int32_t)(3.0f * k + 1.0f),
                    (int32_t)(k + 0.5f), AU_BIRCH + 1);
        }
        au_crown(s, k, bx - 4.0f, top + 8.0f, 28.0f, AU_GOLD, 2, 260);
        au.birch_x = bx - 4.0f;
        au.birch_y = top + 8.0f;
    }
    {   /* the maple, left: a dark trunk, its branches, a great scarlet crown */
        float mx = 34.0f + 16.0f * sc_frand(), top = 34.0f + 10.0f * sc_frand();
        r8_limb(s, mx * k, 240.0f * k, 14.0f * k, (mx + 4.0f) * k, (top + 70.0f) * k, 7.0f * k, AU_BARK + 1);
        r8_limb(s, (mx + 4.0f) * k, (top + 72.0f) * k, 6.0f * k, (mx - 24.0f) * k, (top + 40.0f) * k, 3.0f * k, AU_BARK + 1);
        r8_limb(s, (mx + 4.0f) * k, (top + 72.0f) * k, 6.0f * k, (mx + 34.0f) * k, (top + 36.0f) * k, 3.0f * k, AU_BARK + 1);
        r8_limb(s, (mx - 2.0f) * k, 240.0f * k, 4.0f * k, (mx + 1.0f) * k, (top + 74.0f) * k, 2.0f * k, AU_BARK);
        au_crown(s, k, mx + 4.0f, top + 34.0f, 48.0f, AU_MAPLE, 4, 520);
        au.maple_x = mx + 4.0f;
        au.maple_y = top + 34.0f;
    }
}

/* ---------------------------------------------------------------------------------------------- leaves --- */
static void au_ripple(float x, float y)
{
    int i, b = 0;
    for (i = 0; i < AU_NRIP; i++)
        if (au_rp[i].t < au_rp[b].t)
            b = i;
    au_rp[b].x = x;
    au_rp[b].y = y;
    au_rp[b].t = 2.4f;
}
static void au_leaf_new(au_leaf_t *f, float x, float y)
{
    f->x = x;
    f->y = y;
    f->d = 0.35f + 0.65f * sc_frand();
    f->ph = sc_frand();
    f->vx = 0.0f;
    f->hue = (uint8_t)(sc_rnd() & 7u);
    f->front = 0;
    f->on = 1;
}
static void au_leaf_from_tree(au_leaf_t *f)    /* a leaf lets go: from the maple, the birch, or from beyond */
{
    float r = sc_frand();
    if (r < 0.5f) {
        au_leaf_new(f, au.maple_x + 46.0f * (sc_frand() - 0.5f) * 2.0f, au.maple_y + 30.0f * (sc_frand() - 0.5f));
        f->front = 1;
    } else if (r < 0.75f) {
        au_leaf_new(f, au.birch_x + 26.0f * (sc_frand() - 0.5f) * 2.0f, au.birch_y + 18.0f * (sc_frand() - 0.5f));
        f->hue = (uint8_t)(3 + (sc_rnd() & 1u));   /* (gold) */
        f->front = 1;
    } else
        au_leaf_new(f, -10.0f + 260.0f * sc_frand(), -6.0f);
}
static void au_leaves_step(float dt)
{
    int i, n = 0, want = (int)((float)au.kv[AK_LEAVES] * 0.01f * (float)AU_NLEAF * (0.5f + 0.5f * au.gust) + 0.5f);
    float vx = 3.0f + 50.0f * au.gust * au.gust_dir;
    for (i = 0; i < AU_NLEAF; i++)
        n += au_l[i].on;
    au.spawn += dt * (0.4f + 4.0f * (float)au.kv[AK_LEAVES] * 0.01f) * (1.0f + 6.0f * au.gust);
    for (i = 0; i < AU_NLEAF; i++) {
        au_leaf_t *f = &au_l[i];
        float ly;
        if (!f->on) {
            if (n < want && au.spawn >= 1.0f) {
                au.spawn -= 1.0f;
                au_leaf_from_tree(f);
                n++;
            }
            continue;
        }
        f->ph += dt * (0.7f + 0.5f * f->d);
        f->vx += (vx - f->vx) * fm_minf(1.0f, dt * 1.5f);
        f->x += dt * (f->vx * (0.5f + 0.5f * f->d) + 14.0f * fm_sin_turns(f->ph));   /* (it swings as it falls) */
        f->y += dt * (9.0f + 10.0f * f->d) * (0.7f + 0.6f * fm_fabsf(fm_sin_turns(f->ph + 0.25f)));
        if (f->x < -30.0f || f->x > 270.0f) {
            f->on = 0;
            continue;
        }
        ly = au_land_y(f->d);
        if (f->y >= ly) {                         /* landed: on the water, a note and its ripple; on the shore, softer */
            if (f->x > 0.0f && f->x < 240.0f) {
                au.landed++;
                if (ly < AU_SHORE) {
                    au_ripple(f->x, ly);
                    cd_pluck(f->x / 240.0f, 0.3f + 0.5f * f->d, 1800);
                } else if (sc_frand() < 0.35f)
                    cd_pluck(f->x / 240.0f, 0.15f + 0.2f * f->d, 1200);
            }
            f->on = 0;
        }
    }
    if (au.spawn > 3.0f)
        au.spawn = 3.0f;
    for (i = 0; i < AU_NRIP; i++)
        if (au_rp[i].t > 0.0f)
            au_rp[i].t -= dt;
}
static void au_leaves_draw(surf_t *s, float k, int front)
{
    int i;
    for (i = 0; i < AU_NLEAF; i++) {
        const au_leaf_t *f = &au_l[i];
        int32_t x, y;
        uint8_t c;
        if (!f->on || f->front != front)
            continue;
        x = (int32_t)(f->x * k);
        y = (int32_t)(f->y * k);
        c = (uint8_t)(AU_LEAF + f->hue);
        if (k < 0.75f || f->d < 0.4f) {
            (front ? r8_pset : au_back_pset)(s, x, y, c);
            if (k < 0.75f && f->d > 0.7f)
                (front ? r8_pset : au_back_pset)(s, x + 1, y, c);
        } else {                                  /* (its face turning: wide, then edge on) */
            float w = fm_sin_turns(f->ph * 2.0f), sz = 1.0f + 2.2f * f->d;
            int32_t ww = (int32_t)(sz * (0.35f + 0.65f * fm_fabsf(w)) + 0.5f), hh = (int32_t)(sz * 0.8f + 0.5f), i2, j2;
            for (i2 = 0; i2 < hh; i2++)
                for (j2 = -ww / 2; j2 <= ww - ww / 2 - 1 + (i2 == 0); j2++)
                    (front ? r8_pset : au_back_pset)(s, x + j2, y + i2, (uint8_t)(i2 ? c : AU_LEAF + ((f->hue + 2) & 7)));
        }
    }
}
static void au_ripples_draw(surf_t *s, float k)   /* ripples: widening rings, fading (behind the trees) */
{
    int i;
    for (i = 0; i < AU_NRIP; i++)
        if (au_rp[i].t > 0.0f) {
            float u = 1.0f - au_rp[i].t / 2.4f, r = (2.0f + 14.0f * u) * k, ry = r * 0.28f;
            int32_t j, n = 8 + (int32_t)(r * 7.0f);
            n = n > 360 ? 360 : n;
            for (j = 0; j < n; j++) {
                float t = (float)j / (float)n;
                au_back_pset(s, (int32_t)fm_floorf(au_rp[i].x * k + r * fm_sin_turns(t + 0.25f)),
                             (int32_t)fm_floorf(au_rp[i].y * k + ry * fm_sin_turns(t)), (uint8_t)(AU_RIP + (int)(u * 2.9f)));
            }
        }
}

/* ----------------------------------------------------------------------------------------------- drawing --- */
static void au_draw(void)
{
    surf_t *s = &r8_fb;
    float k = au_scale(), m = au.mist;
    int32_t x, y;
    int i;
    SC_PT_TAGS("mlgi");
    SC_PT_START();
    r8_copy(s, &r8_bg);
    if (m > 0.02f) {                              /* the mist: low over the water and the foot of the hills, drifting */
        int32_t y0 = (int32_t)((AU_LAKE - 22.0f) * k), y1 = (int32_t)((AU_LAKE + 22.0f) * k);
        for (y = y0; y < y1 && y < s->h; y++) {
            float wy = ((float)y + 0.5f) / k, v = m * (1.0f - fm_fabsf(wy - AU_LAKE + 2.0f) / 22.0f);
            for (x = 0; x < s->w; x++) {
                float wx = ((float)x + 0.5f) / k,
                      dn = v * (0.6f + 0.4f * fm_sin_turns(wx * 0.011f + au.t * 0.004f + wy * 0.02f));
                uint8_t *p = s->px + y * s->w + x;
                if (*p >= AU_GND)
                    continue;
                if (r8_dith(x, y, (int)(dn * 14.0f)))
                    *p = AU_MIST;
            }
        }
    }
    SC_PT(0);
    if (au.kv[AK_ANIMAL] == SC_AN_LOON || au.kv[AK_ANIMAL] == SC_AN_ALL) {   /* the loon: low on the water */
        if (au.loon_dive <= 0.0f) {
            float lx = au.loon_x * k, ly = (AU_LAKE + 14.0f) * k;
            au_back_rect(s, (int32_t)(lx - 3.0f * k), (int32_t)ly, (int32_t)(7.0f * k + 1.0f), (int32_t)(1.6f * k + 1.0f), AU_LOON);
            au_back_rect(s, (int32_t)(lx + (au.loon_v > 0.0f ? 3.0f : -4.0f) * k), (int32_t)(ly - 2.0f * k), (int32_t)(k + 1.0f),
                         (int32_t)(2.0f * k + 1.0f), AU_LOON);   /* (its head) */
            au_back_pset(s, (int32_t)(lx - k), (int32_t)ly, AU_LOON + 1);
            au_back_pset(s, (int32_t)(lx + k), (int32_t)ly, AU_LOON + 1);
        }
    }
    SC_PT(1);
    if (au.geese_on) {                            /* geese, a V crossing the sky */
        for (i = 0; i < 9; i++) {
            int arm = i & 1, n = (i + 1) / 2;
            float gx = au.geese_x + 5.0f * (float)n, gy = au.geese_y + (arm ? 3.0f : -3.0f) * (float)n * 0.9f;
            float fl = fm_sin_turns(au.t * 1.8f + (float)i * 0.3f);
            au_back_pset(s, (int32_t)(gx * k), (int32_t)(gy * k), AU_GOOSE);
            au_back_pset(s, (int32_t)((gx - 1.0f) * k), (int32_t)((gy + (fl > 0.0f ? -1.0f : 0.0f)) * k), AU_GOOSE);
            au_back_pset(s, (int32_t)((gx + 1.0f) * k), (int32_t)((gy + (fl > 0.0f ? -1.0f : 0.0f)) * k), AU_GOOSE);
        }
    }
    au_ripples_draw(s, k);
    au_leaves_draw(s, k, 0);                      /* (behind the trees) */
    au_leaves_draw(s, k, 1);                      /* (the trees' own: in front) */
    SC_PT(2);
    SC_PT(3);
}

/* -------------------------------------------------------------------------------------------- the sound --- */
static void au_nature(void)
{
    int st = AU_NAT_STYLE[au.kv[AK_NATURE] % 6];
    if (st < 0 || !au.kv[AK_NATVOL]) {
        fm_bed(FM_BED_STREAM, 0);
        return;
    }
    fm_bed_style(FM_BED_STREAM, st);
    fm_bed_mod(FM_BED_STREAM, 30);
    fm_bed(FM_BED_STREAM, au.kv[AK_NATVOL]);
}
static void au_bass_step(void)                  /* (as Boreal's: the chord's root, 41..73 Hz) */
{
    float c;
    if (!au.kv[AK_BASS]) {
        if (au.bass.on)
            fm_voice_off(AU_ID_BASS + au.bass.bank);
        au.bass.on = 0;
        return;
    }
    c = cd_cents(cd_root());
    while (c > -2900.0f)
        c -= 1200.0f;
    while (c < -4100.0f)
        c += 1200.0f;
    if (au.bass.on && fm_fabsf(c - au.bass.cents) < 1.0f)
        return;
    if (au.bass.on)
        fm_voice_off(AU_ID_BASS + au.bass.bank);
    au.bass.bank ^= 1;
    au.bass.on = 1;
    au.bass.cents = c;
    fm_voice(AU_ID_BASS + au.bass.bank, 7, c, 100, 64, 0);
    au.basses++;
}
static void au_swell_note(int k, int vel, float pos)   /* a swell: the chord sounding, from k up */
{
    cd_swell_chord(k, vel, pos, 7000);
    au.swells++;
}
static void au_mix_levels(void)
{
    fm_part_level(1, au.kv[AK_NOTES]);
    fm_part_level(3, au.kv[AK_NOTES]);
    fm_part_level(4, au.kv[AK_PADL]);
    fm_part_level(7, au.kv[AK_BASS]);
    cd_drone_level(au.kv[AK_DRONE]);
    fm_bed(FM_BED_WIND, au.kv[AK_AIR]);
}
static void au_depth_send(void)
{
    au.depth_sent = au.kv[AK_DEPTH];
    cd_depth_send(au.kv[AK_DEPTH]);
}

SC_SMALL static void au_defaults(int16_t *kv)
{
    int i;
    for (i = 0; i < SC_NKNOB; i++)
        kv[i] = AU_KNOB[i][3];
}

SC_SMALL static void au_enter(uint32_t seed, int16_t *kv)
{
    int i, m;
    memset(&au, 0, sizeof au);
    au.kv = kv;
    for (i = 0; i < SC_NKNOB; i++)
        if (AU_KNOB[i][1] > AU_KNOB[i][0] && (kv[i] < AU_KNOB[i][0] || kv[i] > AU_KNOB[i][1]))
            kv[i] = AU_KNOB[i][3];
    for (i = 0; i < AU_NRIP; i++)
        au_rp[i].t = 0.0f;
    au.seed = seed | 1u;
    m = sc_mood_base(kv[AK_MOOD], AU_NMOOD);
    au.day = 0.1f + 0.3f * (float)(seed % 100u) * 0.01f;
    au.hold = AU_MOOD_DAY[m];
    if (au.hold >= 0.0f)
        au.day = au.hold;
    sc_glide_at(&au.glide, au.hold);
    au.gust_dir = 1.0f;
    au.gust_next = 15.0f;
    au.geese_next = 50.0f + 60.0f * (float)(seed % 64u) / 64.0f;
    au.loon_x = 120.0f;
    au.loon_v = 1.5f;
    au.call_next = 8.0f;
    sc_seed(au.seed * 2654435761u + 7u);
    for (i = 0; i < AU_NLEAF; i++)
        au_l[i].on = 0;
    cd_init(seed);
    cd_activity((float)kv[AK_ACT] * 0.01f);
    cd_echo_amount((float)kv[AK_ECHO] * 0.01f);
    cd_change_mode(1);
    if (m > 0)
        cd_tune(AU_MOOD_SCALE[m], AU_MOOD_KEY[m]);
    cd_range(AU_KLO, AU_KN);
    fm_part_patch(1, AU_TONE_SLOT[kv[AK_TONE] % AU_NTONE]);
    fm_part_patch(2, AU_DRONE_SLOT[kv[AK_DRONET] % 3]);
    fm_part_patch(3, ZN_MALLET);                      /* the geese's chime */
    fm_part_patch(4, AU_PAD_SLOT[kv[AK_PAD] % AU_NPAD]);
    fm_part_patch(5, ZN_RIN);
    fm_part_patch(7, AU_BASS_SLOT[kv[AK_BASST] % 3]);
    fm_part_release(1, 3200);
    fm_part_release(2, 5000);
    fm_part_release(3, 2000);
    fm_part_release(4, 7500);
    fm_part_release(5, 4000);
    fm_part_release(7, 7000);
    fm_part_keep(7, 1);
    au_mix_levels();
    cd_drone(1);
    cd_pad_set(kv[AK_PADMODE], kv[AK_VOICING], kv[AK_PADOCT]);
    cd.no_rests = kv[AK_RESTS] == 1;
    fm_tape(0);
    fm_bed_style(FM_BED_WIND, kv[AK_AIRIS]);
    fm_bed(FM_BED_RAIN, 0);
    au_nature();
    au.wind_sent = -1;
    cd_melody(kv[AK_MELODY] == 1);
    cd_arc_amount((float)kv[AK_ARC] * 0.01f);
    au_depth_send();
}

SC_SMALL static void au_leave(void)
{
    int b;
    if (au.bass.on)
        fm_voice_off(AU_ID_BASS + au.bass.bank);
    au.bass.on = 0;
    fm_part_keep(7, 0);
    cd_stop();
    fm_tape(0);
    fm_depth(0);
    for (b = 0; b < FM_NBED; b++)
        fm_bed(b, 0);
}

static void au_gust(float dir)
{
    au.gust_to = 1.0f;
    au.gust_dir = dir;
    au.gusts++;
    au.spawn += 6.0f;                              /* (a flurry torn loose) */
    if (!cd_quiet())
        au_swell_note(-100, 60, dir > 0.0f ? 0.3f : 0.7f);   /* (where the Pad page puts it) */
}

static void au_step(uint32_t dt_ms)
{
    float dt = (float)dt_ms * 0.001f;
    au.t += dt;
    au.ms += dt_ms;
    if (au.hold < 0.0f) {                          /* Natural: the day goes round in half an hour */
        au.day += dt * (1.0f / 1800.0f);
        if (au.day >= 1.0f) {
            au.day -= 1.0f;
            cd_dawn();
        }
        sc_glide_at(&au.glide, au.hold);
    } else
        au.day = sc_glide(&au.glide, au.day, au.hold, dt);
    {   /* the mist: the knob's, thickest at dawn, gone by noon (a mood holds its own) */
        float want = (float)au.kv[AK_MIST] * 0.01f * (au.hold < 0.0f ? fm_clampf(1.2f - au.day * 3.0f, 0.0f, 1.0f) : 1.0f);
        au.mist += fm_clampf(want - au.mist, -dt * 0.03f, dt * 0.03f);
    }
    {   /* the gusts */
        float g = (float)au.kv[AK_WIND] * 0.01f;
        if (g > 0.0f && (au.gust_next -= dt) <= 0.0f) {
            au.gust_next = 10.0f + 70.0f * (1.0f - g) * (0.5f + sc_frand());
            au_gust(sc_frand() < 0.7f ? 1.0f : -1.0f);
        }
        if (au.gust_to > 0.0f) {
            au.gust = fm_minf(1.0f, au.gust + dt * 0.5f);
            if (au.gust >= 1.0f)
                au.gust_to = 0.0f;
        } else if (au.gust > 0.0f)
            au.gust = fm_maxf(0.0f, au.gust - dt * 0.14f);
        {
            int m = (int)(15.0f + 65.0f * au.gust);
            if (m / 4 != au.wind_sent / 4) {
                fm_bed_mod(FM_BED_WIND, m);
                au.wind_sent = m;
            }
        }
    }
    au_leaves_step(dt);
    {   /* the loon: swimming slowly, now and then under for a while */
        if (au.loon_dive > 0.0f) {
            au.loon_dive -= dt;
            if (au.loon_dive <= 0.0f)
                au.loon_x = 40.0f + 160.0f * sc_frand();
        } else {
            au.loon_x += au.loon_v * dt;
            if (au.loon_x < 70.0f || au.loon_x > 190.0f)
                au.loon_v = -au.loon_v;
            if (sc_frand() < dt * 0.01f)
                au.loon_dive = 8.0f + 10.0f * sc_frand();
        }
    }
    {   /* geese: a V crossing now and then, their chime */
        if (au.geese_on) {
            au.geese_x -= dt * 16.0f;
            if (au.geese_x < -60.0f)
                au.geese_on = 0;
        } else if ((au.geese_next -= dt) <= 0.0f) {
            au.geese_next = 150.0f + 150.0f * sc_frand();
            if (au.day > 0.1f && au.day < 0.9f) {
                au.geese_on = 1;
                au.geese_x = 250.0f;
                au.geese_y = 20.0f + 40.0f * sc_frand();
                au.geese++;
                if (!cd_quiet())
                    cd_chime(0.8f, 3, 0.45f);
            }
        }
    }
    cd_step(dt_ms);
    cd_light(au.day < 0.15f || au.day > 0.85f ? SC_MINYO : SC_YO);
    au_bass_step();
    if (au.kv[AK_ANIMAL] && au.kv[AK_CALLS] && (au.call_next -= dt) <= 0.0f) {
        au.call_next = sc_animal_wait(au.kv[AK_CALLS]);
        if (sc_animal_call(au.kv[AK_ANIMAL], au.kv[AK_ANIVOL]) >= 0)
            au.calls++;
    }
    if (au.depth_sent != au.kv[AK_DEPTH])
        au_depth_send();
    au_palette();
}

/* -------------------------------------------------------------------------------------------- the panel --- */
SC_SMALL static void au_key(int key, int on)
{
    int b;
    if (!on)
        return;
    for (b = 0; b < FM_NBLACK; b++)
        if (BLACK_K[b] == key) {
            if (b == FM_NBLACK - 1)
                au_gust(sc_frand() < 0.5f ? 1.0f : -1.0f);
            else {
                static const uint8_t BK_W[FM_NBLACK - 1] = {0, 2, 3, 5, 7, 8, 10, 12, 13, 15};
                float x = 12.0f + 216.0f * (float)BK_W[b] / (float)(FM_NWHITE - 1);
                au_swell_note(AU_KLO - 3 + BK_W[b], 82, x / 240.0f);
            }
            au.keys++;
            return;
        }
    for (b = 0; b < FM_NWHITE; b++)
        if (WHITE_K[b] == key) {
            int i, n = 0;
            float x = 12.0f + 216.0f * (float)b / (float)(FM_NWHITE - 1);
            cd_note_key(b + AU_KLO, x / 240.0f, 0.5f + 0.25f * (1.0f - (float)b / (float)(FM_NWHITE - 1)), 1800, 1, 0u);
            au_ripple(x, AU_LAKE + 8.0f + 20.0f * sc_frand());
            for (i = 0; i < AU_NLEAF && n < 2; i++)  /* (a leaf or two let go above it) */
                if (!au_l[i].on) {
                    au_leaf_new(&au_l[i], x + 8.0f * (sc_frand() - 0.5f), -4.0f);
                    n++;
                }
            au.keys++;
            return;
        }
}

SC_SMALL static void au_knob(int i, int32_t e)
{
    if (i == AK_MOOD) {
        int m = sc_mood_base(au.kv[AK_MOOD], AU_NMOOD), j;
        (void)e;
        for (j = 1; j < SC_NUSED; j++)
            if (j != AK_SPACE)
                au_knob(j, 0);
        cd_tune(AU_MOOD_SCALE[m], AU_MOOD_KEY[m]);
        au.hold = AU_MOOD_DAY[m];
        au_mix_levels();
        au_depth_send();
        return;
    }
    if (i == AK_SPACE) {
        knob_set(P_REVERB, proj.par[P_REVERB] + (int)(e * sc_knob_mul));
        return;
    }
    if (i < 0 || i >= SC_NKNOB || AU_KNOB[i][1] <= AU_KNOB[i][0])
        return;
    if (i == AK_AIRIS) {
        sc_air_wrap(&au.kv[i], e);
        fm_bed_style(FM_BED_WIND, au.kv[i]);
        return;
    }
    if (i >= AK_PADMODE && i <= AK_RESTS) {       /* the Pad page: lists, round */
        sc_knob_wrap(&au.kv[i], e, AU_KNOB[i][0], AU_KNOB[i][1]);
        cd_pad_set(au.kv[AK_PADMODE], au.kv[AK_VOICING], au.kv[AK_PADOCT]);
        cd.no_rests = au.kv[AK_RESTS] == 1;
        return;
    }
    if (i == AK_TONE || i == AK_MELODY || i == AK_PAD || i == AK_BASST || i == AK_DRONET || i == AK_NATURE ||
        i == AK_ANIMAL) {
        sc_knob_wrap(&au.kv[i], e, AU_KNOB[i][0], AU_KNOB[i][1]);
        switch (i) {
        case AK_TONE: fm_part_patch(1, AU_TONE_SLOT[au.kv[i] % AU_NTONE]); break;
        case AK_MELODY: cd_melody(au.kv[i] == 1); break;
        case AK_PAD: fm_part_patch(4, AU_PAD_SLOT[au.kv[i] % AU_NPAD]); break;
        case AK_BASST:
            fm_part_patch(7, AU_BASS_SLOT[au.kv[i] % 3]);
            au.bass.cents = 1e9f;
            break;
        case AK_DRONET: fm_part_patch(2, AU_DRONE_SLOT[au.kv[i] % 3]); break;
        case AK_NATURE: au_nature(); break;
        default:
            if (e)
                au.call_next = 2.0f;
            break;
        }
        return;
    }
    sc_knob_turn(&au.kv[i], e, AU_KNOB[i][0], AU_KNOB[i][1], AU_KNOB[i][2]);
    switch (i) {
    case AK_ACT: cd_activity((float)au.kv[AK_ACT] * 0.01f); break;
    case AK_ECHO: cd_echo_amount((float)au.kv[AK_ECHO] * 0.01f); break;
    case AK_ARC: cd_arc_amount((float)au.kv[AK_ARC] * 0.01f); break;
    case AK_DEPTH: au_depth_send(); break;
    case AK_NOTES: case AK_DRONE: case AK_AIR: case AK_PADL: case AK_BASS: au_mix_levels(); break;
    case AK_NATVOL: au_nature(); break;
    default: break;
    }
}

SC_SMALL static void au_knob_text(int i, char *name, char *val)
{
    static const char *const N[SC_NKNOB] = {"Mood", "Activity", "Instrument", "Space", "Notes", "Drone", "Air", "Pad",
                                            "Air Type", "Leaves", "Echo", "Warmth", "Wind", "Mist", "Phrases",
                                            "Tide", 0, 0, 0, 0, "Pad", "Bass", "Bass Type", "Drone Type", "Nature",
                                            "Nature Vol", 0, 0, "Pad Mode", "Voicing", "Pad Octave", "Rests", "Animals",
                                            "Animal Vol", "Calls", 0};
    static const char *const AIR[4] = {"Soft", "Leaves", "Leaves", "Insects"};
    if (i < 0 || i >= SC_NKNOB || !N[i] || (i != AK_SPACE && AU_KNOB[i][1] <= AU_KNOB[i][0])) {
        name[0] = val[0] = 0;
        return;
    }
    copy_str(name, N[i], 11);
    switch (i) {
    case AK_MOOD: copy_str(val, AU_MOOD_NAME[sc_mood_base(au.kv[AK_MOOD], AU_NMOOD)], 11); break;
    case AK_TONE: copy_str(val, AU_TONE_NAME[au.kv[i] % AU_NTONE], 11); break;
    case AK_SPACE: itoa_u((uint32_t)proj.par[P_REVERB], val); break;
    case AK_AIRIS: copy_str(val, AIR[au.kv[i] & 3], 11); break;
    case AK_MELODY: copy_str(val, au.kv[i] ? "Loops" : "Free", 11); break;
    case AK_PAD: copy_str(val, AU_PAD_NAME[au.kv[i] % AU_NPAD], 11); break;
    case AK_BASST: copy_str(val, AU_BASS_NAME[au.kv[i] % 3], 11); break;
    case AK_DRONET: copy_str(val, AU_DRONE_NAME[au.kv[i] % 3], 11); break;
    case AK_NATURE: copy_str(val, AU_NAT_NAME[au.kv[i] % 6], 11); break;
    case AK_PADMODE: copy_str(val, au.kv[i] ? "Held" : "Swells", 11); break;
    case AK_VOICING: copy_str(val, au.kv[i] ? "Wide" : "Close", 11); break;
    case AK_PADOCT: copy_str(val, au.kv[i] == 0 ? "Low" : au.kv[i] == 1 ? "Mid" : "High", 11); break;
    case AK_RESTS: copy_str(val, au.kv[i] ? "Off" : "On", 11); break;
    case AK_ANIMAL: copy_str(val, SC_AN_NAME[au.kv[i] % SC_NAN], 11); break;
    case AK_BASS: if (!au.kv[i]) { copy_str(val, "Off", 11); break; } itoa_u((uint32_t)au.kv[i], val); break;
    case AK_CALLS: if (!au.kv[i]) { copy_str(val, "Never", 11); break; } itoa_u((uint32_t)au.kv[i], val); break;
    default: itoa_u((uint32_t)au.kv[i], val); break;
    }
}

SC_SMALL static void au_regrow(uint32_t seed)
{
    au.seed = seed | 1u;
    au_background();
}
SC_SMALL static void au_mood_kv(int m, int16_t *kv)
{
    au_defaults(kv);
    m = sc_mood_base(m, AU_NMOOD);
    kv[AK_MOOD] = (int16_t)m;
    sc_mood_set(kv, AU_MOODS[m], 10);
}
static const char *au_mood_name(int m) { return AU_MOOD_NAME[sc_mood_base(m, AU_NMOOD)]; }

static const scene_t SCENE_AUTOMNE = {"Automne", 0, au_defaults, au_enter, au_leave, au_background, au_step, au_draw,
                                      au_key, au_knob, au_knob_text, au_regrow, AU_SOUND, 0, 0, AU_NMOOD, au_mood_kv,
                                      au_mood_name, 0, AU_KNOB};
