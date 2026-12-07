/* SPDX-License-Identifier: GPL-3.0-only */
/* ZEN-1 app: the project (everything that is saved) and the app's entry points. Included by the unity
 * build after gfx.c (drawing helpers in scope) and by the host simulator. */
#pragma once
#include <stdint.h>
#include "plat.h"
#include "../dsp/fumi.h"

#ifndef ZN_HUD                           /* the load readout in the header: dev builds (ZN_HUD=0|1 ./build.sh overrides) */
#ifdef FM_VERSION
#define ZN_HUD 0
#else
#define ZN_HUD 1
#endif
#endif
#ifndef FM_VERSION                       /* a release build passes its own (tools/build.py --release) */
#define FM_VERSION "DEV"
#endif
#define PROJ_MAGIC 0x314D624Bu           /* "KbM1": ZEN-1 (FuMi's "FuM1" saved setup is not loaded) */
#define PROJ_FORMAT 3u                   /* (3: FuMi 1.0.7's fourteen instruments; a 2 is brought up to it,
                                          * project_upgrade; one from before is not read) */

typedef struct {
    uint32_t magic, format;
    int16_t par[P_NPARAMS];              /* fumi.h P_* */
    uint8_t leds;                        /* a scene's lights (ENV): 0 off, 1 on, 2 auto (off after 30 s untouched) */
    uint8_t mode;                        /* 0 the instrument (FuMi), 1 ambient (a scene) */
    uint8_t scene;                       /* which scene */
    uint8_t style;                       /* 0 painterly, 1 pixel art */
    uint8_t sound[4];                    /* each scene's sounds' version its knobs were saved with (scene.h) */
    uint8_t frogs;                       /* (Hotaru's frogs, recorded or synthesized; unused now) */
    uint8_t key, scale, chord, drift;    /* the scenes' Key page, every mood and scene (0 each: as the mood has it):
                                          * key 1..12 C..B; scale 1..3 Yo, In, Min'yo; chord 1 held; drift 1 off, 2 often */
    uint8_t midi_out;                    /* a scene's notes sent out over MIDI (LFO): 0 off, 1 on */
    uint8_t chord_type;                  /* the Key page's Chord: 0 Triad, 1 Fifth, 2 Seventh (held: proj.chord) */
    uint8_t rsv[1];                      /* room to grow: an older, shorter project loads (zeros here) */
    uint8_t mood[4];                     /* each scene's mood (by its slot; 0 Natural) */
    uint8_t tweak[4];                    /* bit m: scene's mood m has the player's tweaks (mk), else as it was made */
    uint8_t mk[4][5][16];                /* each scene's knobs as the player left them (each 0..255): mk[slot][0]
                                          * (the moods gone: the first only); mk[3][4] the scenes' own settings
                                          * every scene shares (PROJ_G: the FX, the elements, the octave) */
    uint32_t save_seq;                   /* counts every save: at boot the newest of the journal and OBJ_PROJ wins */
    uint8_t ext[2][16];                  /* each scene's extra pages' knobs (Sound, Wild, Pad, Fauna), value + 1 (0: as
                                          * made), by its slot (two scenes: slot & 1). After
                                          * save_seq: an older, shorter project loads with zeros here */
    uint8_t tempo, sync, chord_bars, phrase;   /* the Tempo page (EDIT): BPM (0: 80), the notes' grid (0 off), how
                                          * often the chords change (0 free), the phrase's bars (0 off). After ext:
                                          * older projects load these as made */
    uint8_t seq[8][2];                   /* the Chords page (EDIT twice): the pad's own chords, in turn. [0] bits
                                          * 0..3 the root + 1 (1..12 C..B; 0 Off: the chords end before it), bits
                                          * 4..5 its octave (0..3: 3, 4, 5, 2, so 0 is octave 3), [1] its kind
                                          * (bits 0..2: Maj Triad, Min Triad, Maj 7, Min 7, Fifth) and its length
                                          * (bits 3..7: an index, turned round so 0 is 4 bars). After the Tempo page's:
                                          * older projects load none (the drone as before) */
} project_t;
/* Sync and Chords as set: kept turned round from what is shown, so a project that never set them (zeros) plays on
 * the grid (1/8) with the chords every 2 bars: the tempo heard from the start */
/* the settings every scene shares (the Main, FX, Elements and Key pages' own): in mk[3][4] (no scene's), G_MAGIC set
 * once they were given their first values (ui.c amb_g_defaults) */
#define PROJ_G(i) (proj.mk[3][4][(i)])
enum { G_BASSCUT, G_REVWET, G_DLYWET, G_REVTYPE, G_REVLEN, G_DLYTIME, G_DLYFB, G_WINDRATE, G_WINDFORCE, G_OCTAVE,
       G_CHORUS, G_TAPE, G_WARMTH, G_LOFI, G_NG, G_MAGIC = 15 };
#define G_MAGIC_V 0xA5u
#define proj_octave() ((int)(PROJ_G(G_OCTAVE) <= 4u ? PROJ_G(G_OCTAVE) : 2u) - 2)   /* -2 .. +2 */
#define PROJ_SYNC() ((proj.sync % 5u + 2u) % 5u)
#define PROJ_CHORDS() ((proj.chord_bars % 14u + 3u) % 14u)

extern project_t proj;

void project_defaults(void);
int project_load(void);                  /* 0 = loaded; else defaults are in place */
extern uint8_t project_fresh;            /* nothing was saved (a first start): the welcome card */
int project_save(void);                  /* 0 = saved and verified (the journal: no pause; else a sector erase) */
int project_save_quick(void);            /* 1: the next save goes to the journal (no pause in the sound) */
int project_save_begin(void);            /* a journal save a piece at a time: 0 begun, -1 no room */
int project_save_step(void);             /* its next piece: 1 more to come, 0 saved and verified, -1 failed */
int project_reclaim(void);               /* the journal full: erase a sector of it (a pause: call it in the quiet) */
void project_apply(void);                /* every value to the engine (boot, load) */

void ui_init(void);
void ui_frame(void);
void ui_input_only(void);
int ui_dirty(void);
void ui_say(const char *a, const char *b);
