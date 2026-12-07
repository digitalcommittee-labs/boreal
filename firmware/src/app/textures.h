/* SPDX-License-Identifier: GPL-3.0-only */
/* The Texture list (a scene's Sound page; its volume the Mix page's): each a mix of the beds, as much of each:
 * the air (FM_AIR_*), the water (FM_WATER_*), the rain, and the textures' own sounds (FM_TEX_*, tex.c). -1: none.
 * Their loudness evened out on the host (each at 100 % about the same: the knob is the level). */
typedef struct {
    const char *name;
    int8_t air;
    uint8_t air_l;
    int8_t water;
    uint8_t water_l, rain_l;
    int8_t tex;
    uint8_t tex_l;
} sc_tex_t;
#define SC_NTEX 23
static const sc_tex_t SC_TEX[SC_NTEX] = {
    {"Off", -1, 0, -1, 0, 0, -1, 0},
    {"Winter", FM_AIR_BREEZE_SYNTH, 45, FM_WATER_ICE, 80, 0, -1, 0},     /* the breeze, the ice's pews and booms */
    {"Breeze", FM_AIR_BREEZE_SYNTH, 100, -1, 0, 0, -1, 0},
    {"Forest", FM_AIR_BREEZE, 100, -1, 0, 0, -1, 0},                         /* (a breeze in trees, recorded) */
    {"Night", FM_AIR_INSECTS, 100, -1, 0, 0, FM_TEX_CRICKETS, 100},          /* (night insects, recorded), crickets */
    {"Fire", -1, 0, FM_WATER_FIRE, 100, 0, -1, 0},
    {"Brook", -1, 0, FM_WATER_BROOK, 100, 0, -1, 0},
    {"Trickle", -1, 0, FM_WATER_TRICKLE, 100, 0, -1, 0},
    {"Pond", -1, 0, FM_WATER_SLOW, 100, 0, -1, 0},
    {"Rain", -1, 0, FM_WATER_PINK, 45, 100, -1, 0},                  /* drops, a soft hiss under them */
    {"Storm", FM_AIR_BREEZE_SYNTH, 90, FM_WATER_PINK, 25, 100, FM_TEX_THUNDER, 100},       /* wind, rain, thunder */
    {"Ocean", -1, 0, -1, 0, 0, FM_TEX_WAVES, 100},
    {"Rainforest", FM_AIR_INSECTS, 70, FM_WATER_TRICKLE, 35, 30, FM_TEX_BIRDS, 100},   /* insects, water, a light rain, birds */
    {"Marsh", FM_AIR_INSECTS, 45, FM_WATER_SLOW, 60, 0, FM_TEX_FROGS, 100},  /* insects, a pond, peepers, frogs */
    {"City", -1, 0, -1, 0, 0, FM_TEX_CITY, 100},
    {"City Rain", -1, 0, FM_WATER_PINK, 15, 80, FM_TEX_CITY, 80},
    {"Vinyl", -1, 0, -1, 0, 0, FM_TEX_VINYL, 100},
    {"Vinyl Rain", -1, 0, FM_WATER_PINK, 15, 70, FM_TEX_VINYL, 90},
    {"Fireside", FM_AIR_BREEZE_SYNTH, 25, FM_WATER_FIRE, 80, 55, -1, 0},     /* a fire, the rain outside, a draught */
    {"Radio", -1, 0, -1, 0, 0, FM_TEX_STATIC, 100},
    {"Undersea", -1, 0, FM_WATER_SLOW, 55, 0, FM_TEX_RUMBLE, 100},         /* the deep, slow bubbles */
    {"Cave", -1, 0, FM_WATER_DEEP, 30, 0, FM_TEX_DRIPS, 100},                /* drips and their echoes, a low air */
    {"Tape Hiss", -1, 0, FM_WATER_PINK, 60, 0, FM_TEX_VINYL, 30},            /* hiss, a few clicks */
};
/* the beds to texture t at vol (0..100; stopped: silent) */
static void sc_tex_apply(int t, int vol, int stopped)
{
    const sc_tex_t *x = &SC_TEX[t < 0 || t >= SC_NTEX ? 0 : t];
    int v = stopped ? 0 : vol / 2;                 /* (half: the textures under the music, subtle) */
    if (x->air >= 0)
        fm_bed_style(FM_BED_WIND, x->air);
    fm_bed(FM_BED_WIND, x->air >= 0 ? x->air_l * v / 100 : 0);
    if (x->water >= 0) {
        fm_bed_style(FM_BED_STREAM, x->water);
        fm_bed_mod(FM_BED_STREAM, 30);
    }
    fm_bed(FM_BED_STREAM, x->water >= 0 ? x->water_l * v / 100 : 0);
    fm_bed(FM_BED_RAIN, x->rain_l * v / 100);
    fm_bed_style(FM_BED_TEX, x->tex >= 0 ? x->tex : 0);
    fm_bed(FM_BED_TEX, x->tex >= 0 ? x->tex_l * v / 100 : 0);
}
