# Boreal for the M-VAVE FM-1

**Boreal** is ambient custom firmware for the M-VAVE FM-1, by **Digital Committee**. It turns the little synth
into a winter night in the boreal forest: snow falls over a frozen lake, the northern lights swell above the
spruces, a cabin glows by the shore. Every snowflake that lands is a note, the lights make the echoes ring longer,
and a pad plays the chords you choose. Switch it on, set it down, and let it play for hours.

<p>
<img src="docs/img/boreal-aurora.png" width="240" alt="Boreal: the northern lights over the lake">
<img src="docs/img/boreal-night.png" width="240" alt="Boreal: a quiet night">
<img src="docs/img/boreal-pixel.png" width="240" alt="Boreal in pixel art">
</p>

Boreal is inspired by and built on **[ZEN-1](https://github.com/aceyprime/zen-1) by AceyPrime**, the ambient
firmware whose scenes, conductor and renderer it grew from. Thank you, AceyPrime, for making ZEN-1 and sharing it.

**Status:** 1.0. Installing custom firmware is at your own risk; the installer can put M-VAVE's own firmware back.

## What it does

- **Music from the scene.** Notes come from the snow (Snow sets how much falls, and so how many), over a pad
  that plays your own chord sequence (up to 8 chords, each with its root, type and length in bars) and a bass
  drone. The northern lights raise the delay's feedback as they brighten. Shooting stars ring a chime.
- **Sounds.** 13 note sounds, 12 pads, 7 basses (sub to fuzz), 22 textures (winter wind, forest, marsh with frogs,
  rain, ocean, campfire, city, vinyl, radio, undersea, cave...), and animals that call now and then (owl, loon,
  wolf, bullfrog).
- **Effects.** Reverb (Plate, Room, Hall, Cathedral, Shimmer, Dark) and a ping-pong delay on the tempo, then
  chorus, tape, warmth and lo-fi. The bass stays dry.
- **Five memories.** Whole ambiances: Nuit claire, Marais, Feu de camp, Aurore, Sous la glace. Turn PRESETS to
  go from one to the next; they glide in over a few seconds, the chords change on the bar. Hold REC to keep your
  own.
- **Drift.** Press ARP and the ambiance moves by itself, slowly, for hours: levels and effects wander, the pad and
  the texture change now and then, the key moves a fourth or a fifth.
- **MIDI.** A MIDI clock sets the tempo, Start and Stop play and stop, CCs reach every knob, program changes pick a
  memory, and the notes can go out over USB MIDI.

## Controls

| Control | What it does |
|---|---|
| PRESETS | The five memories |
| SELECT · SEL | The knob pages: Main, Mix, Sound, Animals, Elements |
| KNOB 1–4 | The four settings on the page that's showing |
| FX | The effects' pages: Space (reverb, delay), then Color (chorus, tape, warmth, lo-fi) |
| GLO | Tempo, then Key, then Chords |
| PLAY | Play / Stop (everything fades out, nature and animals too) |
| REC | Hold 1 s: keep the ambiance in the memory shown |
| ARP | Drift on / off |
| EDIT | Painted look or pixel art |
| LFO | The notes out over USB MIDI |
| ENV | The panel's lights: on, auto, off |
| HOME | The battery and the scene |
| SAVE | Tap: save now (it also saves by itself, never cutting the sound). Hold 3 s: reset everything |
| OCT− · OCT+ | The notes an octave down or up. **Both held 5 s: update mode**, for installing firmware |
| Keys | White keys play notes that fit and flare the lights; black keys a low note, the top one a gust of wind |

The full list of pages and settings is in the emulator's help.

## Building and testing

See [BUILDING.md](BUILDING.md). The firmware package is built on GitHub's machines by
`.github/workflows/build.yml` (the JieLi toolchain is Linux x86-64 only): Actions → Build firmware → Run workflow.

```
tests/run_tests.sh                    # host tests, the simulator scenarios, the tools
./build.sh --release 1.0.0            # the package, build/boreal-1.0.0.fwsc (JieLi toolchain and AC79 SDK)
build/host/zen_host SCRIPT OUTDIR     # the whole app on a computer, from a script (tests/scenarios/*.zen)
web/emu/build.sh                      # the browser emulator
```

The host simulator runs the same app code as the FM-1, writing audio and screenshots, so nearly everything can
be developed and tested without the hardware. Boreal accepts both flash chips the FM-1 has shipped with (Puya
P25Q80 and UC25HQ80).

## Layout

| Path | What |
|---|---|
| `firmware/src/app/` | The app: the scene (`scene_boreal.c`), the conductor (the music), the memories and drift, the renderer, the UI |
| `firmware/src/dsp/` | Sound: the FM6 voice engine, the effects, the textures and nature recordings |
| `firmware/hal/`, `firmware/loader/`, `firmware/src/*.c` | The platform (Felucca's, via FoMni), kept byte-for-byte; `tools/guard_platform.sh` checks it |
| `host/`, `web/emu/` | The host simulator and the browser emulator |
| `tools/` | Build, install, rescue, and the generators for patches, samples and fonts |
| `assets/` | Fonts and the CC0 recordings, each with its source |
| `tests/` | Host unit tests and the simulator scenarios |

## Credits

Boreal is inspired by and built on [ZEN-1](https://github.com/aceyprime/zen-1) by AceyPrime. ZEN-1 itself is built
on [FuMi-1](https://github.com/cartesive/fumi-1) by cartesive (its FM voice engine), on
[FoMni](https://github.com/charlesvestal/fm1-fomni) by Charles Vestal, and on the platform of
[Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita (Hügelton Instruments), by way of
[X0X](https://github.com/charlesvestal/fm1-x0x). The 6-operator FM core is Felucca's C port of msfa (Dexed, Google
and Pascal Gauthier, Apache-2.0).

The recordings are CC0, from Freesound ([assets/sounds/README.md](assets/sounds/README.md)); every other sound is
synthesized.

## License

GPL-3.0-only; see [LICENSING.md](LICENSING.md). M-VAVE and FM-1 are trademarks of their owners. Boreal is
independent firmware, not affiliated with or endorsed by M-VAVE. It never enables the hardware's Bluetooth or
Wi-Fi radio.
