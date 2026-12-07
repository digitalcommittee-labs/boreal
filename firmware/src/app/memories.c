/* SPDX-License-Identifier: GPL-3.0-only */
/* Boreal's memories and its drift. Part of ui.c (the unity build): after the shared settings (amb_g_send) and
 * before the panel's input (amb_input).
 *
 * MEMORIES: five whole ambiances, each its chords, key, tempo, sounds, mix, effects, textures, animals and
 * elements (not the volume, the lights, MIDI out or the picture's style). PRESETS turns through them (the name
 * shown; the one chosen comes in half a second after the last click), a MIDI program picks one at once, REC
 * held a second keeps the ambiance as it is now in the one shown. One comes in gently: the levels, the
 * effects, the elements and the tempo glide there over four seconds; the sounds' types change at once (a new
 * pad sound: on its next chord); the key and the chords wait for the next bar, and the chords start again from
 * their first. Never set: as made (AMB_MEM_FACTORY).
 *
 * They are kept in the project, in the rows the moods and the other scenes once had (mk[0], mk[2], mk[1][1..4],
 * mk[3][0..3], ext[0]: Boreal's own are mk[1][0], mk[3][4] and ext[1]), 58 bytes each with a mark and a check:
 * an older project's leftovers there fail the check, and that memory is as made.
 *
 * DRIFT (ARP; its light on while on): the ambiance moves by itself, slowly. Every minute or two a level, an
 * effect or an element glides somewhere near over half a minute to a minute and a half; every quarter hour or
 * so the pad's sound or the texture changes; every half hour or so the key and the chords move a fourth or a
 * fifth (on a bar). Turning a knob holds it a while. What it moves is not saved as such, and the memories are
 * untouched: a memory brings back the ambiance as kept. */

#define AMB_NMEM 5
#define AMB_MEM_SZ 58u                             /* the mark, the ambiance (amb_mem_t), the check */
#define AMB_MEM_MARK 0xB5u
#define AMB_MEM_GLIDE_MS 4000.0f

typedef struct {
    uint8_t g[14];                                 /* PROJ_G 0..13 */
    uint8_t kv[12];                                /* the scene's knobs 2..13 */
    uint8_t ext[7];                                /* BK_BASST, BK_DRONET, BK_RESTS, BK_STARS, BK_ANIMAL, BK_ANIVOL,
                                                    * BK_CALLS */
    uint8_t key, scale, ctype, tempo, sync, cbars, phrase;
    uint8_t seq[8][2];
} amb_mem_t;
typedef char amb_mem_fits[(sizeof(amb_mem_t) == AMB_MEM_SZ - 2u) ? 1 : -1];

static const int8_t AMB_MEM_EXT[7] = {BK_BASST, BK_DRONET, BK_RESTS, BK_STARS, BK_ANIMAL, BK_ANIVOL, BK_CALLS};
static const char *const AMB_MEM_NAME[AMB_NMEM] = {"Nuit claire", "Marais", "Feu de camp", "Aurore", "Sous la glace"};

/* a chord of the Chords page: its root (1..12, C..B), octave (2..5), kind (0 Maj, 1 Min triad ..) and bars (4 or 8) */
#define MS(r, o, k, b) {(uint8_t)((r) | (((o) - 3) & 3) << 4), (uint8_t)((k) | ((b) == 8 ? 2 : 0) << 3)}
static const amb_mem_t AMB_MEM_FACTORY[AMB_NMEM] = {
    {   /* Nuit claire: a still, clear night; D minor, Hall, the lights up, an owl */
        {100, 80, 25, 2, 70, 6, 40, 30, 30, 2, 20, 0, 10, 0},
        {0, 85, 50, 45, 40, 30, 1, 25, 0, 10, 70, 15},
        {0, 11, 0, 70, 1, 35, 25},
        3, 2, 0, 70, 0, 0, 0,
        {MS(3, 3, 1, 4), MS(11, 2, 0, 4), MS(6, 3, 0, 4), MS(1, 3, 0, 4)}},
    {   /* Marais: the marsh at dusk; E minor, a dark room, frogs */
        {100, 65, 30, 5, 55, 3, 45, 20, 15, 2, 10, 25, 30, 0},
        {4, 70, 45, 40, 60, 30, 13, 30, 0, 25, 30, 10},
        {1, 5, 0, 30, 4, 45, 50},
        5, 2, 0, 64, 0, 0, 0,
        {MS(5, 3, 1, 4), MS(1, 3, 0, 4), MS(8, 3, 0, 4), MS(3, 3, 0, 4)}},
    {   /* Feu de camp: by the fire; G major, warm and taped, a wolf far off */
        {100, 60, 20, 0, 45, 2, 35, 25, 25, 2, 15, 45, 45, 10},
        {2, 75, 55, 35, 60, 35, 18, 35, 0, 30, 40, 20},
        {0, 10, 0, 50, 3, 30, 15},
        8, 1, 0, 76, 0, 0, 0,
        {MS(8, 3, 0, 4), MS(5, 3, 1, 4), MS(1, 3, 0, 4), MS(3, 3, 0, 4)}},
    {   /* Aurore: the sky alight; A major, Shimmer, many stars, a loon */
        {100, 85, 35, 4, 85, 5, 50, 35, 35, 2, 35, 0, 0, 0},
        {6, 100, 50, 50, 30, 30, 2, 30, 0, 0, 95, 25},
        {0, 9, 0, 85, 2, 30, 20},
        10, 1, 0, 72, 0, 0, 0,
        {MS(10, 3, 0, 4), MS(5, 3, 0, 4), MS(7, 3, 1, 4), MS(3, 3, 0, 4)}},
    {   /* Sous la glace: under the ice; C minor, slow chords, deep and dark */
        {70, 90, 30, 5, 90, 7, 55, 15, 10, 2, 25, 10, 50, 0},
        {3, 55, 40, 55, 55, 40, 20, 15, 0, 40, 15, 5},
        {0, 8, 0, 10, 0, 0, 0},
        1, 2, 0, 60, 0, 0, 0,
        {MS(1, 3, 1, 8), MS(9, 2, 0, 8), MS(6, 3, 1, 8), MS(8, 2, 1, 8)}},
};
#undef MS

/* ---- where they are kept: a byte k (0 .. 5 x 58) of the rows no one else uses */
static uint8_t *amb_mem_byte(uint32_t k)
{
    if (k < 80u)
        return &proj.mk[0][0][0] + k;
    if ((k -= 80u) < 80u)
        return &proj.mk[2][0][0] + k;
    if ((k -= 80u) < 64u)
        return &proj.mk[1][1][0] + k;
    if ((k -= 64u) < 64u)
        return &proj.mk[3][0][0] + k;
    return &proj.ext[0][0] + (k - 64u);            /* (16 more: 304 in all, 290 used) */
}
typedef char amb_mem_room[(AMB_NMEM * AMB_MEM_SZ <= 304u) ? 1 : -1];
static uint8_t amb_mem_check(const uint8_t *b)
{
    uint32_t i, s = 0x5Au;
    for (i = 0; i < AMB_MEM_SZ - 1u; i++)
        s = (s * 31u + b[i]) & 0xFFu;
    return (uint8_t)s;
}
static void amb_mem_get(int i, amb_mem_t *m)       /* memory i, as kept, or as made */
{
    uint8_t b[AMB_MEM_SZ];
    uint32_t k;
    for (k = 0; k < AMB_MEM_SZ; k++)
        b[k] = *amb_mem_byte((uint32_t)i * AMB_MEM_SZ + k);
    if (b[0] == AMB_MEM_MARK && b[AMB_MEM_SZ - 1u] == amb_mem_check(b))
        memcpy(m, b + 1, sizeof *m);
    else
        *m = AMB_MEM_FACTORY[i];
}
static void amb_mem_put(int i, const amb_mem_t *m)
{
    uint8_t b[AMB_MEM_SZ];
    uint32_t k;
    b[0] = AMB_MEM_MARK;
    memcpy(b + 1, m, sizeof *m);
    b[AMB_MEM_SZ - 1u] = amb_mem_check(b);
    for (k = 0; k < AMB_MEM_SZ; k++)
        *amb_mem_byte((uint32_t)i * AMB_MEM_SZ + k) = b[k];
}
static int amb_mem_cur(void) { return proj.frogs >= 1u && proj.frogs <= AMB_NMEM ? proj.frogs - 1 : 0; }
static void amb_mem_label(int i, char *t)          /* "3 Feu de camp" */
{
    t[0] = (char)('1' + i);
    t[1] = ' ';
    copy_str(t + 2, AMB_MEM_NAME[i], 20);
}

/* ---- the ambiance now, and one value of it to the sound. A field k: 0..13 PROJ_G, 14..25 the knobs 2..13,
 * 26..32 the extra knobs (AMB_MEM_EXT), 33.. the rest of amb_mem_t (the key .. the phrase) */
static void amb_mem_capture(amb_mem_t *m)
{
    int j;
    for (j = 0; j < 14; j++)
        m->g[j] = PROJ_G(j);
    for (j = 0; j < 12; j++)
        m->kv[j] = (uint8_t)(amb.kv[2 + j] < 0 ? 0 : amb.kv[2 + j] > 255 ? 255 : amb.kv[2 + j]);
    for (j = 0; j < 7; j++)
        m->ext[j] = (uint8_t)(amb.kv[AMB_MEM_EXT[j]] < 0 ? 0 : amb.kv[AMB_MEM_EXT[j]]);
    m->key = proj.key;
    m->scale = proj.scale;
    m->ctype = proj.chord_type;
    m->tempo = proj.tempo >= 30u ? proj.tempo : 80u;
    m->sync = proj.sync;
    m->cbars = proj.chord_bars;
    m->phrase = proj.phrase;
    memcpy(m->seq, proj.seq, sizeof m->seq);
}
static void amb_mem_set(int k, int v)              /* field k to v, and to the sound */
{
    if (k < 14) {
        PROJ_G(k) = (uint8_t)v;
        amb_g_send(k);
        if (k == G_OCTAVE)
            cd_retune();
    } else if (k < 26) {
        int j = k - 12;
        amb.kv[j] = (int16_t)v;
        if (j != BK_ECHO && amb.sc)                /* (Echo: kept at none) */
            amb.sc->knob(j, 0);
    } else if (k < 33) {
        amb.kv[AMB_MEM_EXT[k - 26]] = (int16_t)v;
        if (amb.sc)
            amb.sc->knob(AMB_MEM_EXT[k - 26], 0);
    } else if (k == 36)
        proj.tempo = (uint8_t)v;
    else if (k == 37)
        proj.sync = (uint8_t)v;
    else if (k == 38)
        proj.chord_bars = (uint8_t)v;
    else if (k == 39)
        proj.phrase = (uint8_t)v;
}
static int amb_mem_field(const amb_mem_t *m, int k) { return ((const uint8_t *)m)[k]; }
/* a field that glides (a level, an amount, the tempo), else a list that changes at once (k < 40) */
static int amb_mem_glides(int k)
{
    if (k < 14)
        return k != G_REVTYPE && k != G_DLYTIME && k != G_OCTAVE;
    if (k < 26)
        return k - 12 != BK_TONE && k - 12 != BK_AIRIS;
    if (k < 33)
        return AMB_MEM_EXT[k - 26] == BK_STARS || AMB_MEM_EXT[k - 26] == BK_ANIVOL || AMB_MEM_EXT[k - 26] == BK_CALLS;
    return k == 36;
}

/* ---- going to one */
static struct {
    amb_mem_t from, to;
    float t;                                       /* 0..1 of the glide; >= 1: none */
    uint8_t pend;                                  /* the key and the chords: waiting for the next bar */
    uint32_t pend_bar;
    int8_t sel;                                    /* PRESETS: the memory shown, not yet gone to (-1 none) */
    uint32_t sel_at;
} amb_mem = {.t = 1.0f, .sel = -1};

static uint32_t amb_mem_bar(void) { return cd.tk / (4u * CD_PPQ); }
static void amb_mem_store_kv(void)                 /* the scene's knobs as they are now, into the project */
{
    int j, i = amb_slot();
    proj.tweak[i] |= 1u;
    amb_kv_store();
    for (j = 0; j < 7; j++) {
        int n = AMB_MEM_EXT[j];
        proj.ext[i & 1][n - SC_EXT0] = (uint8_t)(amb.kv[n] < 0 ? 1 : amb.kv[n] > 254 ? 255 : amb.kv[n] + 1);
    }
}
static void amb_mem_go_to(const amb_mem_t *to)     /* from the ambiance now to this one (a memory, or the drift's) */
{
    int k;
    amb_mem_capture(&amb_mem.from);
    amb_mem.to = *to;
    for (k = 0; k < 40; k++)
        if (k < 33 || k >= 36) {
            int v = amb_mem_field(to, k);
            if (!amb_mem_glides(k) && v != amb_mem_field(&amb_mem.from, k))
                amb_mem_set(k, v);                 /* (the types and the lists: at once) */
        }
    amb_mem.t = 0.0f;
    amb_mem.pend = 1;
    amb_mem.pend_bar = amb_mem_bar();
}
static void amb_mem_recall(int i)
{
    amb_mem_t m;
    amb_mem_get(i, &m);
    proj.frogs = (uint8_t)(i + 1);
    amb_mem_go_to(&m);
    mark_dirty();
}
static void amb_mem_tick(uint32_t dt)
{
    int k;
    if (amb_mem.t < 1.0f) {
        float x;
        amb_mem.t += (float)dt / AMB_MEM_GLIDE_MS;
        if (amb_mem.t > 1.0f)
            amb_mem.t = 1.0f;
        x = amb_mem.t * amb_mem.t * (3.0f - 2.0f * amb_mem.t);   /* (eased in and out) */
        for (k = 0; k < 40; k++)
            if ((k < 33 || k == 36) && amb_mem_glides(k)) {
                int a = amb_mem_field(&amb_mem.from, k), b = amb_mem_field(&amb_mem.to, k),
                    v = a + (int)((float)(b - a) * x + (b > a ? 0.5f : -0.5f));
                int now = k < 14 ? PROJ_G(k) : k < 26 ? amb.kv[k - 12] : k < 33 ? amb.kv[AMB_MEM_EXT[k - 26]]
                        : proj.tempo;
                if (v != now)
                    amb_mem_set(k, v);
            }
        if (amb_mem.t >= 1.0f)
            amb_mem_store_kv();
    }
    if (amb_mem.pend && (cd_stopped || amb_mem_bar() != amb_mem.pend_bar)) {   /* the key and the chords: on the bar */
        amb_mem.pend = 0;
        proj.key = amb_mem.to.key;
        proj.scale = amb_mem.to.scale;
        proj.chord_type = amb_mem.to.ctype;
        if (memcmp(proj.seq, amb_mem.to.seq, sizeof proj.seq)) {
            memcpy(proj.seq, amb_mem.to.seq, sizeof proj.seq);
            cd.seq_bar0 = cd_stopped ? 0u : amb_mem_bar();   /* (from their first chord, on this bar) */
        }
        cd_retune();
    }
}
static void amb_mem_store(void)                    /* REC held: the ambiance now, kept in the memory shown */
{
    amb_mem_t m;
    char t[24];
    int i = amb_mem.sel >= 0 ? amb_mem.sel : amb_mem_cur();
    amb_mem_capture(&m);
    amb_mem_put(i, &m);
    proj.frogs = (uint8_t)(i + 1);
    amb_mem.sel = -1;
    amb_mem_label(i, t);
    mark_dirty();
    amb_quiet_save(0);
    say("STORED", t);
    ui.msg_until = plat_ms() + 2500u;
}
static void amb_mem_turn(int32_t e)                /* PRESETS: the next memory shown */
{
    char t[24];
    int from = amb_mem.sel >= 0 ? amb_mem.sel : amb_mem_cur();
    amb_mem.sel = (int8_t)((from + (e > 0 ? 1 : AMB_NMEM - 1)) % AMB_NMEM);
    amb_mem.sel_at = plat_ms();
    amb_mem_label(amb_mem.sel, t);
    say("MEMORY", t);
    ui.msg_until = plat_ms() + 2000u;
}
#define AMB_MEM_PICK_MS 600u
static void amb_mem_pick_tick(void)                /* the memory shown: gone to after the last click */
{
    if (amb_mem.sel < 0 || plat_ms() - amb_mem.sel_at < AMB_MEM_PICK_MS)
        return;
    if (amb_mem.sel != amb_mem_cur() || !(proj.frogs >= 1u))
        amb_mem_recall(amb_mem.sel);
    amb_mem.sel = -1;
}

/* ---- the drift (ARP: proj.rsv[0]) */
static const uint8_t AMB_DRIFT_K[17][3] = {        /* a field, its range while drifting */
    {G_REVWET, 50, 90}, {G_DLYWET, 10, 45}, {G_REVLEN, 40, 90}, {G_DLYFB, 25, 55}, {G_WINDRATE, 15, 60},
    {G_WINDFORCE, 10, 50}, {G_CHORUS, 0, 40}, {G_TAPE, 0, 35}, {G_WARMTH, 0, 50},
    {14 + BK_SPACE - 2, 45, 100}, {14 + BK_NOTES - 2, 35, 60}, {14 + BK_DRONE - 2, 30, 60}, {14 + BK_AIR - 2, 20, 70},
    {14 + BK_SNOW - 2, 15, 70}, {14 + BK_LIGHTS - 2, 20, 95}, {14 + BK_GUSTS - 2, 5, 50}, {29, 20, 90},   /* (29: Stars) */
};
static const uint8_t AMB_DRIFT_TEX[14] = {1, 2, 3, 4, 6, 7, 8, 9, 11, 12, 13, 18, 20, 21};   /* (nature's textures) */
static struct {
    int8_t k[2];                                   /* two glides at most (-1 none) */
    int16_t a[2], b[2];
    float t[2], dur[2];
    float next, next_list, next_key;               /* seconds to the next glide, sound change, key change */
    int8_t tr;                                     /* the key moved, all told (semitones, -7 .. +7) */
    uint32_t act_seen;
} amb_dr = {{-1, -1}, {0}, {0}, {0}, {0}, 20.0f, 600.0f, 1500.0f, 0, 0};

static int amb_dr_now(int k)
{
    return k < 14 ? PROJ_G(k) : k < 26 ? amb.kv[k - 12] : amb.kv[AMB_MEM_EXT[k - 26]];
}
static void amb_dr_transpose(int d)                /* the key and the chords d semitones (on the next bar) */
{
    amb_mem_t m;
    int i;
    amb_mem_capture(&m);
    m.key = (uint8_t)(((int)(m.key >= 1u && m.key <= 12u ? m.key : 1u) - 1 + d + 12) % 12 + 1);
    for (i = 0; i < 8; i++) {
        int r = m.seq[i][0] & 15, o, s;
        if (r < 1 || r > 12)
            break;
        o = 2 + (int)(((m.seq[i][0] >> 4) + 1u) & 3u);
        s = o * 12 + r - 1 + d;
        if (s < 24)
            s += 12;
        if (s >= 72)
            s -= 12;
        m.seq[i][0] = (uint8_t)((s % 12 + 1) | (((s / 12) - 3) & 3) << 4);
    }
    amb_mem.to = m;                                /* (only the key and the chords: nothing glides) */
    amb_mem.pend = 1;
    amb_mem.pend_bar = amb_mem_bar();
    amb_dr.tr = (int8_t)(amb_dr.tr + d);
}
static void amb_drift_tick(uint32_t dt)
{
    float s = (float)dt * 0.001f;
    int g;
    if (!proj.rsv[0] || !amb.sc || cd_stopped)
        return;
    if (amb.act_t != amb_dr.act_seen) {            /* a knob turned: the drift lets go a while */
        amb_dr.act_seen = amb.act_t;
        amb_dr.k[0] = amb_dr.k[1] = -1;
        if (amb_dr.next < 45.0f)
            amb_dr.next = 45.0f;
        return;
    }
    if (amb_mem.t < 1.0f || amb_mem.pend)          /* (a memory coming in: after it) */
        return;
    for (g = 0; g < 2; g++)
        if (amb_dr.k[g] >= 0) {
            float x;
            int v;
            amb_dr.t[g] += s / amb_dr.dur[g];
            x = amb_dr.t[g] > 1.0f ? 1.0f : amb_dr.t[g];
            x = x * x * (3.0f - 2.0f * x);
            v = amb_dr.a[g] + (int)((float)(amb_dr.b[g] - amb_dr.a[g]) * x + (amb_dr.b[g] > amb_dr.a[g] ? 0.5f : -0.5f));
            if (v != amb_dr_now(amb_dr.k[g]))
                amb_mem_set(amb_dr.k[g], v);
            if (amb_dr.t[g] >= 1.0f)
                amb_dr.k[g] = -1;
        }
    if ((amb_dr.next -= s) <= 0.0f) {              /* a level, an effect or an element: somewhere near */
        amb_dr.next = 50.0f + 70.0f * sc_frand();
        for (g = 0; g < 2 && amb_dr.k[g] >= 0; g++)
            ;
        if (g < 2) {
            const uint8_t *d = AMB_DRIFT_K[sc_rnd() % 17u];
            int a = amb_dr_now(d[0]), step = 8 + (int)(sc_rnd() % 13u), b;
            b = a + (sc_rnd() & 1u ? step : -step);
            if (a < d[1] || a > d[2])
                b = a < d[1] ? d[1] + step / 2 : d[2] - step / 2;
            else if (b < d[1] || b > d[2])
                b = 2 * a - b;                     /* (at the edge: back the other way) */
            b = b < d[1] ? d[1] : b > d[2] ? d[2] : b;
            if (b != a && (amb_dr.k[!g] != (int8_t)d[0])) {
                amb_dr.k[g] = (int8_t)d[0];
                amb_dr.a[g] = (int16_t)a;
                amb_dr.b[g] = (int16_t)b;
                amb_dr.t[g] = 0.0f;
                amb_dr.dur[g] = 30.0f + 60.0f * sc_frand();
            }
        }
    }
    if ((amb_dr.next_list -= s) <= 0.0f) {         /* the pad's sound, or the texture (a nature's for a nature's) */
        int i;
        amb_dr.next_list = 600.0f + 600.0f * sc_frand();
        if (sc_rnd() & 1u) {
            for (i = 0; i < 14 && AMB_DRIFT_TEX[i] != amb.kv[BK_AIRIS]; i++)
                ;
            if (i < 14) {
                int to = AMB_DRIFT_TEX[(i + 1 + (int)(sc_rnd() % 13u)) % 14];
                amb_mem_set(14 + BK_AIRIS - 2, to);
            }
        } else
            amb_mem_set(26 + 1, (int)((amb.kv[BK_DRONET] + 1 + (int)(sc_rnd() % (SC_NPADT - 1))) % SC_NPADT));
    }
    if ((amb_dr.next_key -= s) <= 0.0f) {          /* the key: a fourth or a fifth away, staying near home */
        static const int8_t D[4] = {5, -5, 7, -7};
        int d = D[sc_rnd() % 4u];
        amb_dr.next_key = 1500.0f + 1200.0f * sc_frand();
        if (amb_dr.tr + d > 7 || amb_dr.tr + d < -7)
            d = -d;
        if (amb_dr.tr + d > 7 || amb_dr.tr + d < -7)
            d = amb_dr.tr > 0 ? -5 : 5;
        amb_dr_transpose(d);
    }
}
static void amb_drift_toggle(void)
{
    proj.rsv[0] = (uint8_t)!proj.rsv[0];
    amb_dr.k[0] = amb_dr.k[1] = -1;
    amb_dr.next = 20.0f;
    amb_dr.next_list = 600.0f;
    amb_dr.next_key = 1500.0f;
    amb_dr.act_seen = amb.act_t;
    mark_dirty();
    say("DRIFT", proj.rsv[0] ? "ON" : "OFF");
}
