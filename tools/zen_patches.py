#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""ZEN-1's own FM6 patches, for the scenes only -> firmware/src/dsp/zen_patches.h

  tools/zen_patches.py firmware/src/dsp/zen_patches.h

These are not instruments: PRESETS never reaches them, and they need no Japanese name on the screen. A scene
picks one with fm_part_patch(part, ZN_PATCH_BASE + n). Written as readable operator settings with the helpers of
tools/fumi_patches.py; no ROM data.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from fumi_patches import op, voice, pack  # noqa: E402

# Soft Pad: the drone. (it was barely heard even at 100 - its tones lay under ~300 Hz, which
# the FM-1's speaker hardly plays. The modulators now give it partials 2..4: ~60 % of it in 300 Hz..2 kHz, ~1 %
# above, a warm "ooh" rather than the Sho's buzz.) On the FM-1 the Sho drone was too sharp and loud, "more like a fan
# whine". So: three nearly pure stacks (algorithm 5, low modulation index: a touch of warmth, no buzz), the
# second a few cents sharp of the first so the two drift in and out (a slow shimmer, not a beat), the third an
# octave up and quiet; carrier levels ~19 steps (~14 dB) under full: it sits beneath the koto, never on it; every envelope slow to rise (seconds) and level while held; a slow, shallow LFO on the
# loudness of the carriers. No velocity response.
PATCHES = [
    ("SOFT_PAD", voice("Soft Pad", 5, [
        op(r=(28, 40, 99, 35), l=(99, 96, 96, 0), ol=86, ams=1),                    # OP1 carrier
        op(r=(24, 40, 99, 35), l=(99, 92, 92, 0), ol=92, fc=1),                     # OP2: partials 2..4, where the speaker plays
        op(r=(25, 40, 99, 35), l=(99, 96, 96, 0), ol=82, det=10, ams=1),            # OP3 carrier, a few cents up
        op(r=(22, 40, 99, 35), l=(99, 92, 92, 0), ol=86, fc=2),                     # OP4: the 2nd and 3rd partials
        op(r=(20, 40, 99, 35), l=(99, 94, 94, 0), ol=80, fc=2, det=5, ams=1),       # OP5: the octave
        op(r=(20, 40, 99, 35), l=(80, 80, 80, 0), ol=0, fc=1),                      # OP6: silent
    ], fb=0, oks=0, lfs=12, lfd=0, lpmd=0, lamd=14, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Soft Swell: a note that blooms rather than plucks (ambalek's "fall" plays its leaves with a slow attack and a
    # long release). A round carrier over a gentle 2:1 modulator, rising in ~0.4 s, then a long fall to nothing
    # (it rings ~4 s by itself, no sustain); a quieter octave stack with a touch of 3rd partial for air; a little
    # velocity response. For the distant petals, the heavy falls and the night.
    ("SOFT_SWELL", voice("Soft Swell", 5, [
        op(r=(52, 30, 20, 30), l=(99, 90, 0, 0), ol=92, kvs=2),                     # OP1 carrier: bloom, long fall
        op(r=(50, 28, 18, 30), l=(94, 82, 0, 0), ol=58, fc=2, kvs=2),               # OP2: warmth, falls with it
        op(r=(48, 30, 20, 30), l=(99, 88, 0, 0), ol=68, fc=2, det=9),               # OP3: the octave, quiet
        op(r=(45, 25, 15, 30), l=(90, 76, 0, 0), ol=44, fc=3),                      # OP4: a little air
        op(r=(50, 30, 20, 30), l=(99, 90, 0, 0), ol=70, det=5),                     # OP5: a slow chorus on OP1
        op(r=(50, 30, 20, 30), l=(80, 80, 0, 0), ol=0),                             # OP6: silent
    ], fb=0, oks=0, lfs=20, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0, trnsp=24)),
    # ---- each scene its own sounds. Sakura keeps the
    # koto (spring, the classic); the pond gets water voices, a bowl, a deeper drone and a wooden knock; Sakura's
    # gusts a wind chime. Loudness matched to the Koto at the same velocity (tools/zen_voicing.c, within ~2 dB).
    # Deep Pad: the pond's drone. Soft Pad's stacks, darker: the modulators lower (fewer upper partials), the
    # octave stack an octave *under* instead (a depth on headphones; the FM-1's speaker still gets the body's
    # 2nd..3rd partials, so it is heard), a slower LFO.
    ("DEEP_PAD", voice("Deep Pad", 5, [
        op(r=(26, 40, 99, 33), l=(99, 96, 96, 0), ol=89, ams=1),                    # OP1 carrier
        op(r=(22, 40, 99, 33), l=(99, 92, 92, 0), ol=88, fc=1),                     # OP2: partials 2..3, softer
        op(r=(23, 40, 99, 33), l=(99, 96, 96, 0), ol=85, det=10, ams=1),            # OP3 carrier, a few cents up
        op(r=(20, 40, 99, 33), l=(99, 92, 92, 0), ol=80, fc=2),                     # OP4: the 2nd partial, less
        op(r=(18, 40, 99, 33), l=(99, 94, 94, 0), ol=80, fc=0, det=5, ams=1),       # OP5: the octave under (ratio 0.5)
        op(r=(20, 40, 99, 33), l=(80, 80, 80, 0), ol=0, fc=1),                      # OP6: silent
    ], fb=0, oks=0, lfs=8, lfd=0, lpmd=0, lamd=14, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Drop: a water drop, "plip": a near-sine that starts a little flat and rises into tune in ~30 ms (the pitch
    # envelope from L4 to L1), a short glassy 3rd partial for the splash, a body that fades in about a second.
    ("DROP", voice("Drop", 5, [
        op(r=(99, 46, 28, 40), l=(99, 76, 0, 0), ol=99, kvs=2),                     # OP1 carrier: the drop
        op(r=(99, 72, 45, 50), l=(99, 40, 0, 0), ol=68, kvs=2),                     # OP2: a moment of brightness
        op(r=(99, 78, 50, 50), l=(99, 0, 0, 0), ol=78, fc=3, kvs=2),                # OP3: the splash (3rd partial, short)
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP4: off
        op(r=(99, 40, 26, 40), l=(99, 74, 0, 0), ol=88, det=10),                    # OP5: a little chorus on OP1
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP6: off
    ], fb=0, oks=0, pr=(82, 99, 99, 99), pl=(50, 50, 50, 43), lfs=30, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0,
       trnsp=24)),
    # Mallet: a soft wooden bar (marimba, kalimba): the fundamental with a little warmth, and the bar's 4th
    # partial, which dies in a few tens of ms: the "tock" of a felt mallet, never a click.
    ("MALLET", voice("Mallet", 5, [
        op(r=(99, 46, 26, 45), l=(99, 78, 0, 0), ol=99, kvs=2),                     # OP1 carrier: the bar
        op(r=(99, 80, 50, 50), l=(99, 30, 0, 0), ol=62, kvs=2),                     # OP2: warmth at the strike
        op(r=(99, 82, 55, 50), l=(99, 0, 0, 0), ol=80, fc=4, kvs=3),                # OP3: the 4th partial, short
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP4: off
        op(r=(99, 42, 24, 45), l=(99, 82, 0, 0), ol=82, det=9),                     # OP5: the body, a touch apart
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP6: off
    ], fb=0, oks=0, lfs=30, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0, trnsp=24)),
    # Bell: glassy and gentle: a carrier rounded by a modulator at 3.5 (the bell's clang, falling fast), a second
    # carrier at 2.76 (glass), a slow chorus.
    ("BELL", voice("Bell", 5, [
        op(r=(99, 30, 20, 30), l=(99, 84, 0, 0), ol=95, kvs=2),                     # OP1 carrier
        op(r=(99, 44, 26, 30), l=(99, 50, 0, 0), ol=60, fc=3, ff=17, kvs=3),        # OP2: the clang (3.5), falls
        op(r=(99, 40, 26, 30), l=(99, 64, 0, 0), ol=72, fc=2, ff=38, kvs=2),        # OP3: glass (2.76)
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP4: off
        op(r=(99, 28, 18, 30), l=(99, 86, 0, 0), ol=82, det=10),                    # OP5: the chorus
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP6: off
    ], fb=0, oks=0, lfs=30, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0, trnsp=24)),
    # Rin: a singing bowl struck softly: no hard edge (the attack ~20 ms), partials at 1 and 2.7 with a slow beat
    # between two fundamentals a few cents apart, a faint 5th mode, a long ring (~8 s); a slow wobble of the
    # loudness. For the pond's soft events: a koi rising, a pebble, two passing, the memories (soft velocities
    # soften it more, so a memory still blooms). ~3 dB down, and
    # less velocity response, so the loud ones are nearer the soft ones.
    ("RIN", voice("Rin", 5, [
        op(r=(80, 22, 14, 25), l=(99, 86, 0, 0), ol=88, kvs=1, ams=1),              # OP1 carrier
        op(r=(85, 30, 20, 30), l=(99, 50, 0, 0), ol=44),                            # OP2: a little warmth
        op(r=(80, 25, 16, 25), l=(99, 80, 0, 0), ol=74, fc=2, ff=35, det=9, kvs=1), # OP3: the 2.7 mode
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP4: off
        op(r=(80, 22, 14, 25), l=(99, 86, 0, 0), ol=82, det=12, kvs=1, ams=1),      # OP5: the beat against OP1
        op(r=(85, 32, 22, 30), l=(99, 50, 0, 0), ol=34, fc=5, ff=10),               # OP6: the 5th mode, faint
    ], fb=0, oks=0, lfs=24, lfd=0, lpmd=0, lamd=8, lks=0, lfw=0, lpms=0, trnsp=24)),
    # Bamboo: the shishi-odoshi's knock: hollow wood, "tok": two inharmonic resonances (1 and 2.6) gone in ~0.15 s,
    # a click of noise (feedback) in the first few ms. At the note's pitch: an octave down (ratio 0.5) put it at
    # ~185 Hz, under what the FM-1's speaker plays (the Taiko knock was 98 % there; so it hardly sounded).
    # Still too quiet, so its tube and 2.6 mode ring longer (~0.25 s), the mode louder.
    ("BAMBOO", voice("Bamboo", 5, [
        op(r=(99, 48, 60, 60), l=(99, 0, 0, 0), ol=99, kvs=1),                      # OP1 carrier: the tube
        op(r=(99, 85, 70, 70), l=(99, 0, 0, 0), ol=70, fc=1, ff=50),                # OP2: knock texture (1.5)
        op(r=(99, 54, 70, 70), l=(99, 0, 0, 0), ol=94, fc=2, ff=30),                # OP3: the 2.6 mode
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP4: off
        op(r=(99, 96, 90, 90), l=(99, 0, 0, 0), ol=72, fc=3),                       # OP5: the click
        op(r=(99, 96, 90, 90), l=(99, 0, 0, 0), ol=80, fc=7),                       # OP6: noise, by feedback
    ], fb=7, oks=0, lfs=30, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0, trnsp=24)),
    # Furin: a glass wind chime, an octave up (by the ratios), soft: a round fundamental, the 2.76 glass mode, a
    # faint 5.4 shimmer that fades first (nothing bright that lasts: the brook's birds were "distracting").
    ("FURIN", voice("Furin", 5, [
        op(r=(99, 34, 22, 34), l=(99, 80, 0, 0), ol=97, fc=2, kvs=2),               # OP1 carrier (2)
        op(r=(99, 50, 30, 34), l=(99, 40, 0, 0), ol=48, fc=4, kvs=2),               # OP2: a little edge, falls
        op(r=(99, 44, 30, 34), l=(99, 60, 0, 0), ol=82, fc=5, ff=10, det=9),        # OP3: glass (2 x 2.76)
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP4: off
        op(r=(99, 64, 40, 40), l=(99, 0, 0, 0), ol=46, fc=10, ff=8),                # OP5: the shimmer (2 x 5.4), short
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP6: off
    ], fb=0, oks=0, lfs=30, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0, trnsp=24)),
    # ---- Boreal (a winter night, the northern lights): darker, longer sounds.
    # Aurora: a pad that takes seconds to bloom and longer to go: three stacks whose modulators rise more slowly
    # than their carriers, so the tone opens as it swells (dark, then a glassy shimmer, then dark again as it
    # fades); the second carrier a few cents up, the third an octave up and quiet; a slow, gentle vibrato and a
    # slow tremolo. For the curtains of light brightening.
    ("AURORA", voice("Aurora", 22, [
        # (richer, deeper: four carriers under one slow modulator with feedback, algorithm 22. A detuned pair at the
        # note (a slow chorus), an octave under it for depth, an octave over it that blooms last, glassy; the
        # modulator rises after the carriers, so the tone opens as it swells, then closes as it fades)
        op(r=(18, 16, 99, 21), l=(99, 92, 92, 0), ol=70, fc=2, det=10, ams=1),      # OP1 carrier: the octave up
        op(r=(11, 10, 99, 20), l=(99, 84, 84, 0), ol=58, fc=3),                     # OP2: its glass, blooming last
        op(r=(22, 18, 99, 22), l=(99, 95, 95, 0), ol=90, det=4, ams=1),             # OP3 carrier: the note
        op(r=(21, 18, 99, 22), l=(99, 95, 95, 0), ol=88, det=11, ams=1),            # OP4 carrier: a few cents up
        op(r=(20, 18, 99, 21), l=(99, 94, 94, 0), ol=88, fc=0, det=7),              # OP5 carrier: the octave under
        op(r=(13, 12, 99, 20), l=(99, 86, 86, 0), ol=64, fc=1, ams=2),              # OP6: the warmth, opening slowly
    ], fb=4, oks=0, lfs=6, lfd=15, lpmd=4, lamd=14, lks=0, lfw=4, lpms=2, trnsp=24)),
    # Abyss: the deepest pad, nothing bright in it: pure sines (no modulation at all), the octave under it loudest,
    # two beating against it, and a slow, deep swell and ebb of its loudness (a breath every ~4 s).
    ("ABYSS", voice("Abyss", 32, [
        op(r=(16, 16, 99, 18), l=(99, 96, 96, 0), ol=90, fc=0, ams=3),              # the octave under
        op(r=(16, 16, 99, 18), l=(99, 96, 96, 0), ol=86, fc=0, det=11, ams=3),      # beating against it
        op(r=(17, 16, 99, 18), l=(99, 94, 94, 0), ol=78, det=4, ams=2),             # the note, quieter
        op(r=(17, 16, 99, 18), l=(99, 94, 94, 0), ol=74, det=10, ams=2),            # and a few cents up
        op(r=(18, 16, 99, 18), l=(99, 90, 90, 0), ol=60, fc=0, det=2),              # (depth)
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
    ], fb=0, oks=0, lfs=9, lfd=0, lpmd=0, lamd=55, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Glass: bright and crystalline: a struck glass ringing, then a shimmer held under it: high modulators (7, 11,
    # 4) loud, a quicker start (a second, not five), a fast shimmering vibrato.
    ("GLASS_PAD", voice("Glass", 5, [
        op(r=(40, 22, 99, 24), l=(99, 92, 92, 0), ol=92, ams=1),                    # OP1 carrier
        op(r=(60, 30, 99, 24), l=(99, 80, 78, 0), ol=72, fc=7, kvs=2),              # OP2: high glass
        op(r=(38, 22, 99, 24), l=(99, 92, 92, 0), ol=86, fc=2, det=12),             # OP3 carrier: the octave up
        op(r=(55, 26, 99, 24), l=(99, 82, 78, 0), ol=70, fc=11),                    # OP4: a sparkle
        op(r=(36, 22, 99, 24), l=(99, 94, 94, 0), ol=80, fc=4, det=3, ams=1),       # OP5 carrier: two octaves up
        op(r=(50, 26, 99, 24), l=(99, 80, 76, 0), ol=60, fc=1),                     # OP6: its edge (feedback)
    ], fb=4, oks=0, lfs=46, lfd=0, lpmd=6, lamd=6, lks=0, lfw=4, lpms=3, trnsp=24)),
    # Choir: voices singing "aah": three carriers at the note and its 2nd and 3rd partials (the vowel's body), a
    # light modulation for breath, a wide, singer's vibrato (~5 Hz) coming in after a moment, a slow start.
    ("CHOIR", voice("Choir", 22, [
        op(r=(30, 20, 99, 26), l=(99, 94, 94, 0), ol=88, fc=1),                     # OP1 carrier: the note
        op(r=(30, 20, 99, 26), l=(99, 86, 86, 0), ol=52, fc=1),                     # OP2: its breath
        op(r=(30, 20, 99, 26), l=(99, 94, 94, 0), ol=84, fc=2, det=9),              # OP3 carrier: the 2nd
        op(r=(31, 20, 99, 26), l=(99, 94, 94, 0), ol=80, fc=3, det=5),              # OP4 carrier: the 3rd (the "a")
        op(r=(30, 20, 99, 26), l=(99, 92, 92, 0), ol=78, fc=1, det=11),             # OP5 carrier: a second singer
        op(r=(30, 20, 99, 26), l=(99, 80, 80, 0), ol=46, fc=1),                     # OP6: a little air
    ], fb=3, oks=0, lfs=33, lfd=40, lpmd=9, lamd=4, lks=0, lfw=4, lpms=4, trnsp=24)),
    # Strings: a slow string section: two saw-like stacks (feedback and full modulators: every partial), a few cents
    # apart and an octave under, a slow bow, a late vibrato.
    ("STRINGS", voice("Strings", 5, [
        op(r=(26, 20, 99, 28), l=(99, 95, 95, 0), ol=86, ams=1),                    # OP1 carrier
        op(r=(26, 20, 99, 28), l=(99, 92, 92, 0), ol=78, fc=1),                     # OP2: saw-like
        op(r=(26, 20, 99, 28), l=(99, 95, 95, 0), ol=84, det=11),                   # OP3 carrier, a few cents up
        op(r=(26, 20, 99, 28), l=(99, 90, 90, 0), ol=76, fc=1),                     # OP4: saw-like
        op(r=(25, 20, 99, 28), l=(99, 95, 95, 0), ol=82, fc=0, det=3),              # OP5 carrier: the octave under
        op(r=(25, 20, 99, 28), l=(99, 90, 90, 0), ol=80, fc=1),                     # OP6: by feedback, a saw
    ], fb=6, oks=0, lfs=30, lfd=55, lpmd=5, lamd=0, lks=0, lfw=4, lpms=3, trnsp=24)),
    # Breath: wind through a reed, mostly air: a high, out-of-tune modulator with feedback (a hiss) on a quiet
    # carrier, over a soft hollow tone; it rises and falls with a slow tremolo.
    ("BREATH", voice("Breath", 5, [
        op(r=(24, 18, 99, 24), l=(99, 94, 94, 0), ol=88, ams=2),                    # OP1 carrier: the hollow tone
        op(r=(24, 18, 99, 24), l=(99, 70, 70, 0), ol=40, fc=2),                     # OP2: a little reed
        op(r=(24, 18, 99, 24), l=(99, 94, 94, 0), ol=76, fc=1, det=10, ams=2),      # OP3 carrier, beating
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP4: off
        op(r=(22, 18, 99, 24), l=(99, 94, 94, 0), ol=78, fc=3, ams=3),              # OP5 carrier: the air's body
        op(r=(22, 18, 99, 24), l=(99, 96, 96, 0), ol=90, fc=7, ff=37),              # OP6: the hiss (7.37x, feedback)
    ], fb=7, oks=0, lfs=12, lfd=0, lpmd=0, lamd=35, lks=0, lfw=4, lpms=0, trnsp=24)),
    # ---- the bass drones (Boreal's Bass): long and low, under everything; on headphones or a sound system (the
    # FM-1's own speaker carries only Growl's upper partials).
    # Sub: a pure low sine, a second one a few cents apart (a slow beat), a quiet 2nd partial; slow in, slow out.
    ("SUB_BASS", voice("Sub Bass", 5, [
        op(r=(24, 20, 99, 24), l=(99, 97, 97, 0), ol=99),                           # OP1 carrier: the sub
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP2: off
        op(r=(22, 20, 99, 24), l=(99, 94, 94, 0), ol=64, fc=2),                     # OP3 carrier: the 2nd partial
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP4: off
        op(r=(24, 20, 99, 24), l=(99, 96, 96, 0), ol=88, det=10),                   # OP5 carrier: the beat
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP6: off
    ], fb=0, oks=0, lfs=5, lfd=0, lpmd=0, lamd=0, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Pulse: the sub, breathing: a slow, deep tremolo (about every 2 s).
    ("PULSE_BASS", voice("Pulse Bass", 5, [
        op(r=(24, 20, 99, 24), l=(99, 97, 97, 0), ol=99, ams=3),                    # OP1 carrier, pulsing
        op(r=(22, 20, 99, 24), l=(99, 80, 80, 0), ol=40, fc=1),                     # OP2: a touch of warmth
        op(r=(22, 20, 99, 24), l=(99, 94, 94, 0), ol=62, fc=2, ams=3),              # OP3 carrier: the 2nd partial
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP4: off
        op(r=(24, 20, 99, 24), l=(99, 96, 96, 0), ol=84, det=10, ams=2),            # OP5 carrier: the beat
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP6: off
    ], fb=0, oks=0, lfs=14, lfd=0, lpmd=0, lamd=70, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Growl: a darker, grainier drone: saw-like partials (feedback) under the sub, slowly moving; it carries on
    # small speakers too.
    ("GROWL_BASS", voice("Growl Bass", 5, [
        op(r=(24, 20, 99, 24), l=(99, 96, 96, 0), ol=94),                           # OP1 carrier: the sub
        op(r=(20, 20, 99, 24), l=(99, 86, 86, 0), ol=62, fc=1, ams=2),              # OP2: its warmth, moving
        op(r=(22, 20, 99, 24), l=(99, 92, 92, 0), ol=70, fc=2, det=9),              # OP3 carrier: the octave
        op(r=(18, 20, 99, 24), l=(99, 80, 80, 0), ol=48, fc=3),                     # OP4: a little edge
        op(r=(24, 20, 99, 24), l=(99, 94, 94, 0), ol=84, det=4),                    # OP5 carrier: the grain
        op(r=(20, 20, 99, 24), l=(99, 88, 88, 0), ol=70, fc=1, ams=1),              # OP6: by feedback, saw-like
    ], fb=6, oks=0, lfs=6, lfd=0, lpmd=0, lamd=24, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Dark Drone: the winter night's drone. Deep Pad's stacks, darker and slower: the modulators low (the 2nd
    # partial only, a little), the third stack an octave under, a slow beat between the first two carriers; the
    # modulators breathe with the LFO a little (a slow movement inside the tone, never a steady hum).
    ("DARK_DRONE", voice("Dark Drone", 5, [
        op(r=(18, 30, 99, 28), l=(99, 96, 96, 0), ol=90, ams=1),                    # OP1 carrier
        op(r=(14, 30, 99, 28), l=(99, 90, 90, 0), ol=80, fc=1, ams=2),              # OP2: partials 2..3, breathing
        op(r=(17, 30, 99, 28), l=(99, 96, 96, 0), ol=86, det=11, ams=1),            # OP3 carrier, a slow beat
        op(r=(14, 30, 99, 28), l=(99, 88, 88, 0), ol=72, fc=2, ams=2),              # OP4: the 2nd partial, low
        op(r=(16, 30, 99, 28), l=(99, 94, 94, 0), ol=84, fc=0, det=5, ams=1),       # OP5: the octave under
        op(r=(20, 40, 99, 33), l=(80, 80, 80, 0), ol=0, fc=1),                      # OP6: silent
    ], fb=0, oks=0, lfs=5, lfd=0, lpmd=0, lamd=18, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Ice: a snowflake landing, a crystal: a pure fundamental ringing ~3 s, a glassy 3rd partial (an octave and a
    # fifth) that fades first, a tiny 7th-partial "tink" gone in a few tens of ms, a slow chorus.
    ("ICE", voice("Ice", 5, [
        op(r=(99, 32, 20, 30), l=(99, 82, 0, 0), ol=94, kvs=2),                     # OP1 carrier: the crystal
        op(r=(99, 70, 40, 40), l=(99, 20, 0, 0), ol=54, fc=7, kvs=3),               # OP2: the tink, short
        op(r=(99, 42, 26, 30), l=(99, 60, 0, 0), ol=70, fc=3, kvs=2),               # OP3 carrier: glass (3rd)
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP4: off
        op(r=(99, 30, 20, 30), l=(99, 84, 0, 0), ol=80, det=12),                    # OP5: the chorus
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP6: off
    ], fb=0, oks=0, lfs=30, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0, trnsp=24)),
    # ---- the notes' new instruments (Boreal's and Automne's Instrument)
    # Rhodes: the classic FM electric piano (after the DX7's E.PIANO 1): a tine's bright "ding" from a 14x modulator
    # gone in a moment, two warm stacks a few cents apart (velocity bites: harder, more bark), a slow tremolo.
    ("RHODES", voice("Rhodes", 5, [
        op(r=(96, 25, 25, 67), l=(99, 75, 0, 0), ol=99, kvs=2),                     # OP1 carrier: the tine
        op(r=(95, 50, 35, 78), l=(99, 75, 0, 0), ol=58, fc=14, kvs=7),              # OP2: its ding
        op(r=(95, 20, 20, 50), l=(99, 95, 0, 0), ol=99, det=6, kvs=2, ams=1),       # OP3 carrier: the body
        op(r=(95, 29, 20, 50), l=(99, 95, 0, 0), ol=86, fc=1, kvs=6),               # OP4: its bark
        op(r=(95, 20, 20, 50), l=(99, 95, 0, 0), ol=99, det=9, kvs=2, ams=1),       # OP5 carrier: the body, apart
        op(r=(95, 29, 20, 50), l=(99, 95, 0, 0), ol=76, fc=1, kvs=5),               # OP6: warmth (feedback)
    ], fb=6, oks=1, lfs=34, lfd=33, lpmd=0, lamd=12, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Piano: a soft felt piano: a quick hammer (a 5x modulator gone in a few tens of ms), a fundamental ringing a few
    # seconds, a slightly detuned second string, an octave partial fading first; brighter when struck harder.
    ("PIANO", voice("Piano", 5, [
        op(r=(99, 38, 24, 45), l=(99, 82, 0, 0), ol=98, kvs=2),                     # OP1 carrier: the string
        op(r=(99, 55, 30, 50), l=(99, 62, 0, 0), ol=68, fc=1, kvs=5),               # OP2: its tone, brighter struck
        op(r=(99, 38, 24, 45), l=(99, 80, 0, 0), ol=88, det=9, kvs=2),              # OP3 carrier: the second string
        op(r=(99, 80, 40, 60), l=(99, 30, 0, 0), ol=56, fc=5, kvs=6),               # OP4: the hammer
        op(r=(99, 48, 30, 50), l=(99, 70, 0, 0), ol=74, fc=2, kvs=3),               # OP5 carrier: the octave
        op(r=(99, 60, 40, 60), l=(99, 50, 0, 0), ol=50, fc=1, kvs=4),               # OP6: a little edge
    ], fb=2, oks=1, lfs=30, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0, trnsp=24)),
    # Sine: a pure sine, a soft attack and a long ring (a glass struck softly, a tuning fork).
    ("SINE", voice("Sine", 5, [
        op(r=(80, 30, 22, 35), l=(99, 86, 0, 0), ol=99, kvs=1),                     # OP1 carrier: the sine
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
    ], fb=0, oks=0, lfs=30, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0, trnsp=24)),
    # Kalimba: a thumb piano: a quick metallic "tick" (an inharmonic 3.5x partial, gone fast), a woody body ringing
    # a second or two, its overtone (about 6x) a little.
    ("KALIMBA", voice("Kalimba", 5, [
        op(r=(99, 45, 30, 50), l=(99, 70, 0, 0), ol=98, kvs=2),                     # OP1 carrier: the tine
        op(r=(99, 75, 40, 60), l=(99, 40, 0, 0), ol=62, fc=3, ff=50, kvs=5),        # OP2: the tick (3.5x)
        op(r=(99, 55, 35, 50), l=(99, 50, 0, 0), ol=72, fc=6, ff=25, kvs=3),        # OP3 carrier: its overtone
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(99, 40, 30, 50), l=(99, 75, 0, 0), ol=84, det=10, kvs=2),             # OP5 carrier: the box's body
        op(r=(99, 80, 50, 60), l=(99, 30, 0, 0), ol=50, fc=1),                      # OP6: a little wood
    ], fb=3, oks=1, lfs=30, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0, trnsp=24)),
    # Music Box: a comb's steel tooth: high and pure, a bright 4x and an inharmonic 5.4x shimmer gone first.
    ("MUSIC_BOX", voice("Music Box", 5, [
        op(r=(99, 36, 26, 40), l=(99, 75, 0, 0), ol=96, kvs=1),                     # OP1 carrier: the tooth
        op(r=(99, 60, 35, 50), l=(99, 50, 0, 0), ol=56, fc=4, kvs=3),               # OP2: brightness
        op(r=(99, 48, 30, 45), l=(99, 55, 0, 0), ol=70, fc=5, ff=40, kvs=2),        # OP3 carrier: the shimmer
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(99, 34, 26, 40), l=(99, 78, 0, 0), ol=80, fc=2, det=9),               # OP5 carrier: the octave
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
    ], fb=0, oks=1, lfs=30, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0, trnsp=36)),
    # Vibes: a vibraphone: a soft mallet on a metal bar (its 4x partial bright for a moment), a long ring and the
    # motor's tremolo, about 5 times a second.
    ("VIBES", voice("Vibes", 5, [
        op(r=(99, 28, 22, 35), l=(99, 80, 0, 0), ol=96, kvs=2, ams=3),              # OP1 carrier: the bar
        op(r=(99, 55, 30, 45), l=(99, 55, 0, 0), ol=58, fc=4, kvs=4),               # OP2: the mallet, bright
        op(r=(99, 30, 22, 35), l=(99, 78, 0, 0), ol=80, fc=4, kvs=2, ams=3),        # OP3 carrier: its 4th partial
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(99, 28, 22, 35), l=(99, 80, 0, 0), ol=82, det=10, ams=3),             # OP5 carrier: a second bar
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
    ], fb=0, oks=1, lfs=32, lfd=0, lpmd=0, lamd=40, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Handpan: a steel drum's dome: warm and round, an octave and a fifth (3x) ringing with it, a soft thump at the
    # start, a long hum.
    ("HANDPAN", voice("Handpan", 5, [
        op(r=(90, 26, 20, 32), l=(99, 82, 0, 0), ol=96, kvs=2),                     # OP1 carrier: the note
        op(r=(99, 50, 30, 40), l=(99, 50, 0, 0), ol=56, fc=1, kvs=4),               # OP2: warmth when struck
        op(r=(90, 30, 22, 32), l=(99, 76, 0, 0), ol=82, fc=2, det=9),               # OP3 carrier: the octave
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(90, 34, 24, 32), l=(99, 70, 0, 0), ol=74, fc=3, det=5),               # OP5 carrier: the 12th
        op(r=(99, 85, 50, 60), l=(99, 20, 0, 0), ol=48, fc=0),                      # OP6: the thump
    ], fb=2, oks=0, lfs=30, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0, trnsp=24)),
    # Harp: a plucked string: bright at the pluck (its modulator falling away), a warm, long ring.
    ("HARP", voice("Harp", 5, [
        op(r=(99, 32, 24, 38), l=(99, 82, 0, 0), ol=97, kvs=2),                     # OP1 carrier: the string
        op(r=(99, 45, 30, 45), l=(99, 55, 0, 0), ol=70, fc=2, kvs=4),               # OP2: the pluck, bright
        op(r=(99, 34, 24, 38), l=(99, 78, 0, 0), ol=80, det=10, kvs=2),             # OP3 carrier: a second string
        op(r=(99, 55, 35, 45), l=(99, 40, 0, 0), ol=56, fc=3, kvs=4),               # OP4: its edge
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
    ], fb=0, oks=1, lfs=30, lfd=0, lpmd=0, lamd=0, lks=0, lfw=0, lpms=0, trnsp=24)),
    # ---- the Pad types (the Sound page's): each its own colour, held for as long as a chord lasts
    # Organ: drawbars: six pure sines at once (algorithm 32), the octave under, the note, its octave, its twelfth,
    # two octaves, and one a few cents off (a slow Leslie); a gentle start, a flat hold, a slow tremolo.
    ("ORGAN", voice("Organ", 32, [
        op(r=(40, 40, 99, 30), l=(99, 98, 98, 0), ol=82, fc=0),                     # 16': the octave under
        op(r=(40, 40, 99, 30), l=(99, 98, 98, 0), ol=92, ams=1),                    # 8': the note
        op(r=(40, 40, 99, 30), l=(99, 98, 98, 0), ol=84, fc=2, ams=1),              # 4': its octave
        op(r=(40, 40, 99, 30), l=(99, 98, 98, 0), ol=76, fc=3),                     # 2 2/3': the twelfth
        op(r=(40, 40, 99, 30), l=(99, 98, 98, 0), ol=68, fc=4, ams=2),              # 2': two octaves
        op(r=(40, 40, 99, 30), l=(99, 98, 98, 0), ol=80, det=11, ams=2),            # the note, a few cents off
    ], fb=0, oks=0, lfs=38, lfd=0, lpmd=0, lamd=10, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Halo: a bright shimmer above the note: the note, its octave and its twelfth (an octave and a fifth), each
    # with a glassy modulator that opens slowly; a quick, light vibrato.
    ("HALO", voice("Halo", 5, [
        op(r=(26, 20, 99, 26), l=(99, 94, 94, 0), ol=84, ams=1),                    # OP1 carrier: the note
        op(r=(12, 20, 99, 26), l=(99, 88, 88, 0), ol=62, fc=4),                     # OP2: glass, opening
        op(r=(24, 20, 99, 26), l=(99, 94, 94, 0), ol=82, fc=2, det=11),             # OP3 carrier: the octave
        op(r=(10, 20, 99, 26), l=(99, 86, 86, 0), ol=56, fc=5),                     # OP4: higher glass, later
        op(r=(22, 20, 99, 26), l=(99, 92, 92, 0), ol=76, fc=3, det=3),              # OP5 carrier: the twelfth
        op(r=(12, 20, 99, 26), l=(99, 84, 84, 0), ol=48, fc=1),                     # OP6: a sheen
    ], fb=2, oks=0, lfs=58, lfd=10, lpmd=7, lamd=4, lks=0, lfw=4, lpms=3, trnsp=24)),
    # Brass: a soft horn section: saw-like stacks (feedback, full modulators) whose brightness swells in over
    # seconds and holds (the modulators slower than the carriers), the octave under; no vibrato.
    ("BRASS", voice("Brass", 5, [
        op(r=(32, 20, 99, 30), l=(99, 96, 96, 0), ol=88),                           # OP1 carrier
        op(r=(22, 20, 99, 30), l=(99, 96, 96, 0), ol=90, fc=1),                     # OP2: the brightness, swelling
        op(r=(32, 20, 99, 30), l=(99, 96, 96, 0), ol=84, det=10),                   # OP3 carrier, a few cents up
        op(r=(21, 20, 99, 30), l=(99, 94, 94, 0), ol=86, fc=1),                     # OP4: its brightness
        op(r=(30, 20, 99, 30), l=(99, 94, 94, 0), ol=80, fc=0, det=4),              # OP5 carrier: the octave under
        op(r=(14, 20, 99, 30), l=(99, 90, 90, 0), ol=82, fc=1),                     # OP6: by feedback, a saw
    ], fb=7, oks=0, lfs=20, lfd=0, lpmd=0, lamd=0, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Tape: a warm pad on an old tape: soft round tones, two carriers apart, and the pitch wobbling slowly (wow).
    ("TAPE", voice("Tape", 5, [
        op(r=(28, 30, 99, 30), l=(99, 96, 96, 0), ol=90),                           # OP1 carrier
        op(r=(26, 30, 99, 30), l=(99, 90, 90, 0), ol=70, fc=1),                     # OP2: warmth
        op(r=(28, 30, 99, 30), l=(99, 96, 96, 0), ol=86, det=3),                    # OP3 carrier, a few cents down
        op(r=(26, 30, 99, 30), l=(99, 88, 88, 0), ol=64, fc=2),                     # OP4: its 2nd partial
        op(r=(26, 30, 99, 30), l=(99, 94, 94, 0), ol=78, fc=2, det=12),             # OP5 carrier: the octave, sharp
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP6: off
    ], fb=0, oks=0, lfs=7, lfd=0, lpmd=16, lamd=6, lks=0, lfw=4, lpms=4, trnsp=24)),
    # Hollow: a wooden, clarinet-like tone: each modulator at twice its carrier (odd partials only), two voices a
    # few cents apart, a quiet octave under.
    ("HOLLOW", voice("Hollow", 5, [
        op(r=(30, 24, 99, 28), l=(99, 95, 95, 0), ol=88, ams=1),                    # OP1 carrier
        op(r=(30, 24, 99, 28), l=(99, 90, 90, 0), ol=76, fc=2),                     # OP2: odd partials
        op(r=(30, 24, 99, 28), l=(99, 95, 95, 0), ol=84, det=10, ams=1),            # OP3 carrier, a few cents up
        op(r=(30, 24, 99, 28), l=(99, 88, 88, 0), ol=72, fc=2),                     # OP4: odd partials
        op(r=(28, 24, 99, 28), l=(99, 92, 92, 0), ol=70, fc=0),                     # OP5 carrier: the octave under
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP6: off
    ], fb=0, oks=0, lfs=24, lfd=30, lpmd=3, lamd=0, lks=0, lfw=4, lpms=2, trnsp=24)),
    # Metal: a bowed metal plate: modulators off the harmonic series (3.5, 1.41), so it rings like a struck bowl
    # held; slow to rise, a slow sway.
    ("METAL", voice("Metal", 5, [
        op(r=(22, 20, 99, 26), l=(99, 94, 94, 0), ol=86, ams=1),                    # OP1 carrier
        op(r=(18, 20, 99, 26), l=(99, 88, 88, 0), ol=68, fc=3, ff=50),              # OP2: 3.5 x, metallic
        op(r=(22, 20, 99, 26), l=(99, 94, 94, 0), ol=82, det=11),                   # OP3 carrier, a few cents up
        op(r=(18, 20, 99, 26), l=(99, 86, 86, 0), ol=66, fc=1, ff=41),              # OP4: 1.41 x, the bowl
        op(r=(20, 20, 99, 26), l=(99, 90, 90, 0), ol=72, fc=2, det=4),              # OP5 carrier: the octave
        op(r=(16, 20, 99, 26), l=(99, 84, 84, 0), ol=58, fc=5, ff=20),              # OP6: 5.2 x, a ring
    ], fb=1, oks=0, lfs=10, lfd=0, lpmd=0, lamd=12, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Tremolo: Soft Pad's warm tones pulsing in loudness (a quick, deep tremolo, about five times a second).
    ("TREMOLO", voice("Tremolo", 5, [
        op(r=(30, 40, 99, 30), l=(99, 96, 96, 0), ol=88, ams=3),                    # OP1 carrier, pulsing
        op(r=(28, 40, 99, 30), l=(99, 92, 92, 0), ol=88, fc=1),                     # OP2: partials 2..4
        op(r=(30, 40, 99, 30), l=(99, 96, 96, 0), ol=84, det=10, ams=3),            # OP3 carrier, pulsing
        op(r=(28, 40, 99, 30), l=(99, 90, 90, 0), ol=82, fc=2),                     # OP4: the 2nd partial
        op(r=(28, 40, 99, 30), l=(99, 94, 94, 0), ol=78, fc=2, det=5, ams=3),       # OP5 carrier: the octave
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),                               # OP6: off
    ], fb=0, oks=0, lfs=52, lfd=0, lpmd=0, lamd=70, lks=0, lfw=4, lpms=0, trnsp=24)),
    # ---- the ambient pads (the second set): slow, soft, each its own colour
    # Warm: an analogue string-machine pad: two soft saws a few cents apart (gentle modulators, a little feedback)
    # and the octave under; a slow rise, a slow fade.
    ("WARM", voice("Warm", 5, [
        op(r=(22, 20, 99, 22), l=(99, 96, 96, 0), ol=88),                           # OP1 carrier
        op(r=(20, 20, 99, 22), l=(99, 90, 90, 0), ol=68, fc=1),                     # OP2: a soft saw
        op(r=(22, 20, 99, 22), l=(99, 96, 96, 0), ol=86, det=11),                   # OP3 carrier, a few cents up
        op(r=(20, 20, 99, 22), l=(99, 88, 88, 0), ol=64, fc=1),                     # OP4: its saw
        op(r=(20, 20, 99, 22), l=(99, 94, 94, 0), ol=76, fc=0, det=3),              # OP5 carrier: the octave under
        op(r=(20, 20, 99, 22), l=(99, 86, 86, 0), ol=56, fc=1),                     # OP6: a breath of saw (feedback)
    ], fb=4, oks=0, lfs=20, lfd=20, lpmd=4, lamd=0, lks=0, lfw=4, lpms=2, trnsp=24)),
    # Sweep: a pad whose brightness opens and closes by itself, slowly (the modulators swept by the LFO, about every
    # 6 s), the loudness steady.
    ("SWEEP", voice("Sweep", 5, [
        op(r=(24, 20, 99, 24), l=(99, 96, 96, 0), ol=88),                           # OP1 carrier
        op(r=(22, 20, 99, 24), l=(99, 92, 92, 0), ol=80, fc=1, ams=3),              # OP2: swept
        op(r=(24, 20, 99, 24), l=(99, 96, 96, 0), ol=84, det=10),                   # OP3 carrier
        op(r=(22, 20, 99, 24), l=(99, 90, 90, 0), ol=76, fc=2, ams=3),              # OP4: swept, an octave up
        op(r=(22, 20, 99, 24), l=(99, 94, 94, 0), ol=74, fc=2, det=4),              # OP5 carrier: the octave
        op(r=(22, 20, 99, 24), l=(99, 88, 88, 0), ol=62, fc=1, ams=3),              # OP6: swept
    ], fb=2, oks=0, lfs=4, lfd=0, lpmd=0, lamd=55, lks=0, lfw=0, lpms=0, trnsp=24)),
    # Bowl: a singing bowl held: pure partials off the harmonic series (1, 2.71, 5.2), two beating at the bottom;
    # slow to rise, a slow sway.
    ("BOWL", voice("Bowl", 32, [
        op(r=(18, 20, 99, 20), l=(99, 96, 96, 0), ol=92, ams=1),                    # 1
        op(r=(16, 20, 99, 20), l=(99, 92, 92, 0), ol=80, fc=2, ff=71, det=9),       # 2.71
        op(r=(14, 20, 99, 20), l=(99, 88, 88, 0), ol=68, fc=5, ff=20),              # 5.2
        op(r=(12, 20, 99, 20), l=(99, 84, 84, 0), ol=56, fc=8, ff=50, ams=2),       # 8.5: a glint
        op(r=(18, 20, 99, 20), l=(99, 96, 96, 0), ol=86, det=11, ams=1),            # 1, a few cents up: the beat
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
    ], fb=0, oks=0, lfs=12, lfd=0, lpmd=0, lamd=14, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Vapor: an airy, breathy pad: a soft tone with a noisy breath on top (a modulator high and fed back on itself).
    ("VAPOR", voice("Vapor", 5, [
        op(r=(22, 20, 99, 24), l=(99, 96, 96, 0), ol=90),                           # OP1 carrier: the tone
        op(r=(20, 20, 99, 24), l=(99, 84, 84, 0), ol=52, fc=1),                     # OP2: soft
        op(r=(22, 20, 99, 24), l=(99, 94, 94, 0), ol=82, fc=2, det=10),             # OP3 carrier: the octave
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(20, 20, 99, 24), l=(99, 92, 92, 0), ol=74, fc=1),                     # OP5 carrier: the breath
        op(r=(18, 20, 99, 24), l=(99, 90, 90, 0), ol=78, fc=9),                     # OP6: high and fed back: noise
    ], fb=7, oks=0, lfs=16, lfd=0, lpmd=3, lamd=8, lks=0, lfw=4, lpms=2, trnsp=24)),
    # Celeste: high and shining: the note, its octave and its twelfth, glassy modulators barely there; a slow rise
    # and a light vibrato.
    ("CELESTE", voice("Celeste", 5, [
        op(r=(20, 20, 99, 22), l=(99, 95, 95, 0), ol=84),                           # OP1 carrier: the note
        op(r=(18, 20, 99, 22), l=(99, 86, 86, 0), ol=50, fc=4),                     # OP2: glass
        op(r=(20, 20, 99, 22), l=(99, 95, 95, 0), ol=84, fc=2, det=11),             # OP3 carrier: the octave
        op(r=(18, 20, 99, 22), l=(99, 84, 84, 0), ol=46, fc=6),                     # OP4: higher glass
        op(r=(20, 20, 99, 22), l=(99, 92, 92, 0), ol=78, fc=3, det=4),              # OP5 carrier: the twelfth
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
    ], fb=0, oks=0, lfs=50, lfd=30, lpmd=5, lamd=0, lks=0, lfw=4, lpms=3, trnsp=24)),
    # Bowed: a cello section held: bowed saws (full modulators), its vibrato coming in after a moment.
    ("BOWED", voice("Bowed", 5, [
        op(r=(26, 20, 99, 26), l=(99, 96, 96, 0), ol=88),                           # OP1 carrier
        op(r=(24, 20, 99, 26), l=(99, 92, 92, 0), ol=82, fc=1),                     # OP2: the bow
        op(r=(26, 20, 99, 26), l=(99, 96, 96, 0), ol=84, det=4),                    # OP3 carrier, a few cents down
        op(r=(24, 20, 99, 26), l=(99, 90, 90, 0), ol=80, fc=1),                     # OP4: its bow
        op(r=(26, 20, 99, 26), l=(99, 94, 94, 0), ol=74, fc=0, det=10),             # OP5 carrier: the octave under
        op(r=(24, 20, 99, 26), l=(99, 88, 88, 0), ol=70, fc=1),                     # OP6: rosin (feedback)
    ], fb=5, oks=0, lfs=34, lfd=50, lpmd=7, lamd=0, lks=0, lfw=4, lpms=3, trnsp=24)),
    # Ether: pure sines only, three a few cents apart (a slow shimmer of beats), the octave over and under soft;
    # the slowest rise.
    ("ETHER", voice("Ether", 32, [
        op(r=(16, 20, 99, 20), l=(99, 97, 97, 0), ol=90),                           # the note
        op(r=(16, 20, 99, 20), l=(99, 97, 97, 0), ol=88, det=3),                    # a few cents down
        op(r=(16, 20, 99, 20), l=(99, 97, 97, 0), ol=88, det=11),                   # a few cents up
        op(r=(14, 20, 99, 20), l=(99, 92, 92, 0), ol=74, fc=2, det=9),              # the octave
        op(r=(16, 20, 99, 20), l=(99, 94, 94, 0), ol=72, fc=0),                     # the octave under
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
    ], fb=0, oks=0, lfs=10, lfd=0, lpmd=0, lamd=0, lks=0, lfw=4, lpms=0, trnsp=24)),
    # ---- the basses (the second set): the sub's depth with a texture over it, for a speaker that hears the
    # partials, not the 40..70 Hz
    # Reese: two saws a hair apart, beating slowly against each other (the drum-and-bass bass), the sub under.
    ("REESE_BASS", voice("Reese", 5, [
        op(r=(30, 20, 99, 24), l=(99, 97, 97, 0), ol=92),                           # OP1 carrier
        op(r=(30, 20, 99, 24), l=(99, 92, 92, 0), ol=82, fc=1),                     # OP2: a saw
        op(r=(30, 20, 99, 24), l=(99, 97, 97, 0), ol=92, det=14),                   # OP3 carrier, apart
        op(r=(30, 20, 99, 24), l=(99, 92, 92, 0), ol=82, fc=1),                     # OP4: its saw
        op(r=(30, 20, 99, 24), l=(99, 96, 96, 0), ol=90),                           # OP5 carrier: the sub
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
    ], fb=0, oks=0, lfs=6, lfd=0, lpmd=3, lamd=0, lks=0, lfw=4, lpms=2, trnsp=24)),
    # Saw: one bright saw (an operator fed back on itself, fully), the sub under it.
    ("SAW_BASS", voice("Saw Bass", 5, [
        op(r=(30, 20, 99, 24), l=(99, 97, 97, 0), ol=94),                           # OP1 carrier: the sub
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(30, 20, 99, 24), l=(99, 96, 96, 0), ol=88),                           # OP5 carrier: the saw
        op(r=(30, 20, 99, 24), l=(99, 94, 94, 0), ol=84, fc=1),                     # OP6: fed back: the saw's teeth
    ], fb=7, oks=0, lfs=6, lfd=0, lpmd=0, lamd=0, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Square: hollow, odd partials only (each modulator at twice its carrier), two a hair apart.
    ("SQUARE_BASS", voice("Square Bs", 5, [
        op(r=(30, 20, 99, 24), l=(99, 97, 97, 0), ol=94),                           # OP1 carrier
        op(r=(30, 20, 99, 24), l=(99, 92, 92, 0), ol=84, fc=2),                     # OP2: odd partials
        op(r=(30, 20, 99, 24), l=(99, 97, 97, 0), ol=86, det=12),                   # OP3 carrier, apart
        op(r=(30, 20, 99, 24), l=(99, 90, 90, 0), ol=80, fc=2),                     # OP4: odd partials
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
    ], fb=0, oks=0, lfs=6, lfd=0, lpmd=0, lamd=0, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Fuzz: overdriven: the modulators far over a clean tone's (a gritty buzz of partials), the sub under.
    ("FUZZ_BASS", voice("Fuzz Bass", 5, [
        op(r=(30, 20, 99, 24), l=(99, 97, 97, 0), ol=90),                           # OP1 carrier
        op(r=(30, 20, 99, 24), l=(99, 96, 96, 0), ol=96, fc=1),                     # OP2: driven hard
        op(r=(30, 20, 99, 24), l=(99, 96, 96, 0), ol=84, det=11),                   # OP3 carrier
        op(r=(30, 20, 99, 24), l=(99, 94, 94, 0), ol=92, fc=3),                     # OP4: a third partial, hard
        op(r=(30, 20, 99, 24), l=(99, 97, 97, 0), ol=92),                           # OP5 carrier: the sub
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
    ], fb=0, oks=0, lfs=6, lfd=0, lpmd=0, lamd=0, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Organ: a pipe organ's pedal: 16', 8', 5 1/3' and 4' (four sines at once), a slow swell.
    ("ORGAN_BASS", voice("Organ Bs", 32, [
        op(r=(26, 20, 99, 24), l=(99, 98, 98, 0), ol=94),                           # 16'
        op(r=(26, 20, 99, 24), l=(99, 98, 98, 0), ol=84, fc=2),                     # 8'
        op(r=(26, 20, 99, 24), l=(99, 98, 98, 0), ol=74, fc=3),                     # 5 1/3'
        op(r=(26, 20, 99, 24), l=(99, 98, 98, 0), ol=64, fc=4),                     # 4'
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
    ], fb=0, oks=0, lfs=6, lfd=0, lpmd=0, lamd=0, lks=0, lfw=4, lpms=0, trnsp=24)),
    # Rumble: the sub with a low growl of noise over it (a high modulator fed back on itself), slowly breathing.
    ("RUMBLE_BASS", voice("Rumble", 5, [
        op(r=(28, 20, 99, 24), l=(99, 97, 97, 0), ol=96, ams=1),                    # OP1 carrier: the sub
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(28, 20, 99, 24), l=(99, 94, 94, 0), ol=70, fc=2, det=10),             # OP3 carrier: the 2nd partial
        op(r=(99, 99, 99, 99), l=(0, 0, 0, 0), ol=0),
        op(r=(28, 20, 99, 24), l=(99, 94, 94, 0), ol=80, ams=2),                    # OP5 carrier: the growl
        op(r=(26, 20, 99, 24), l=(99, 92, 92, 0), ol=72, fc=11),                    # OP6: high, fed back: noise
    ], fb=7, oks=0, lfs=8, lfd=0, lpmd=0, lamd=20, lks=0, lfw=4, lpms=0, trnsp=24)),
    # (Hotaru's Frog and Owl patches went: recordings call now; the shakuhachi the owl
    # replaced had fixed-frequency operators, "Stranger Things creepy")
    # (the earlier Whistle for the bush warbler went: a recording sings now)
]


# the Pad types side by side (a held chord, the Cutoff open): their loudness evened out, the carriers' output levels
# moved by so many steps (~0.75 dB each), the patches above as they were voiced
PAD_GAIN = {"SOFT_PAD": 6, "AURORA": -4, "ABYSS": 8, "ORGAN": -8, "TAPE": -4, "HOLLOW": 5, "TREMOLO": 4,
            "STRINGS": 5, "WARM": 4, "BRASS": -4}
CARRIERS = {5: (1, 3, 5), 22: (1, 3, 4, 5), 32: (1, 2, 3, 4, 5, 6)}
for _key, _v in PATCHES:
    if _key in PAD_GAIN:
        for _k in CARRIERS[_v[134] + 1]:
            _i = (6 - _k) * 21 + 16                 # (OP6 first; its output level the 17th of its 21)
            if _v[_i]:
                _v[_i] = max(0, min(99, _v[_i] + PAD_GAIN[_key]))


def main(path):
    L = ["/* generated by tools/zen_patches.py: ZEN-1's own patches for the scenes, packed 128-byte voices */",
         "#pragma once", "#include <stdint.h>", "#define ZN_PATCH_BASE 100              /* fm_part_patch slots from here */",
         f"#define ZN_NPATCH {len(PATCHES)}"]
    L += [f"#define ZN_{key} (ZN_PATCH_BASE + {i})" for i, (key, _) in enumerate(PATCHES)]
    L.append("#ifdef ZN_PATCH_DATA                    /* the engine (fumi.c) only: the scenes need the ids */")
    L.append("static const uint8_t ZN_PATCH[ZN_NPATCH][128] = {")
    for key, v in PATCHES:
        b = pack(v)
        L.append(f"    {{ /* {key} */")
        for i in range(0, 128, 16):
            L.append("        " + ", ".join(f"{x:3d}" for x in b[i:i + 16]) + ",")
        L.append("    },")
    L += ["};", "#endif", ""]
    Path(path).write_text("\n".join(L))
    print(f"patches: {path} ({len(PATCHES)})")


if __name__ == "__main__":
    main(sys.argv[1])
