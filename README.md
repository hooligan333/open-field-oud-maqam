# oud and maqam

Two [open-field](https://github.com/LaP0573/open-field) packs for the OP-1 Field on OS 1.7.3: **a synth engine of plucked strings in courses, and a sequencer that tunes the synth to a maqam as you play.**

They belong together: maqam is made for playing oud's sounds, though each works alone. Neither changes any place of the firmware. The two have not been tried together on a unit yet: maqam's tests played a stock sound.

| Pack | Version | What it is | Full guide |
| --- | --- | --- | --- |
| [oud](#oud) | 6 | A synth engine: plucked strings in courses, with eight sounds | [docs/oud.md](docs/oud.md) |
| [maqam](#maqam) | 3 | A sequencer for the synth: each key sounds a maqam's own pitch | [docs/maqam.md](docs/maqam.md) |

## oud

An [open-field](https://github.com/LaP0573/open-field) pack for the OP-1 Field on OS 1.7.3: **a synth engine of plucked strings in courses: the oud and its relatives saz, qanun, kora, harp, bouzouki and lute.**

![oud's page with a double course](media/oud-double-course.jpg)

*A photo of the unit's screen: oud's page with the type `oud` and a double course, its two strings 5.67 cents apart.*

![oud's page with the sound qanun](media/oud-qanun-triple-course.jpg)

*The same page with the sound `qanun`: a triple course.*

Each voice plays one, two or three strings, a course. Each string is a delay line one period of the note long (Karplus-Strong), set from the pitch the unit hands the engine, so that glide, bend and other tunings are followed. The strings of a course are detuned a few cents and plucked a few ms apart, which gives a double course its chorus. A body of three resonances colours the sum, and the strings can be spread left and right. You get four instrument types, eight values on the knobs and eight sounds: `oud`, `oud dark`, `saz`, `qanun`, `kora`, `bouzouki`, `harp` and `lute`.

### Listen

| Recording | What it shows |
| --- | --- |
| [A taqsim in rast](media/oud-01-taqsim-in-rast.mp3) | The sound `oud` alone, in free time, with the tuning pack on maqam / rast (E and B a quarter tone flat) |
| [The eight sounds](media/oud-02-the-eight-sounds.mp3) | The same phrase on `oud`, `oud dark`, `lute`, `kora`, `harp`, `bouzouki`, `saz` and `qanun` |
| [Three parts in hijaz](media/oud-03-three-parts-in-hijaz.mp3) | `oud dark` (bass), `harp` (figures) and `bouzouki` (tune) in D hijaz. The unit plays one synth sound at a time, so the parts were played one by one and summed on a computer |

Played over MIDI by a script and recorded from the unit's own USB audio; only the level was changed. They also play in the browser on [the packs page](https://hooligan333.github.io/open-field-packs/#oud).

### Use

1. On a synth sound, hold **shift** and press **T1**, then pick `oud`. The list is sorted by name, so it comes after `fm`. Or load one of its eight sounds from the folder `oud` in the sound list (see [Install](#install)).
2. Play. A held key rings for the time `decay` sets, and letting go stops the note like a damped string. A harder key is brighter; loudness follows the unit's own velocity setting.
3. Press **T1** for the page.

| Knob | Value | What it does |
| --- | --- | --- |
| blue | `pluck` | Where the string is plucked: at the bridge (thin, nasal) to the middle (round, hollow) |
| second | `tone` | How long the highs last |
| third | `course` | 0-15 one string, 16-71 a double course, 72-127 a triple course; inside each, the detune rises from 0 to 12 cents |
| red | `decay` | The ring time while the key is held, 0.15 s to 12 s |
| shift + blue | `body` | How much of the body's three resonances is mixed in |
| shift + second | `type` | The instrument: 0 oud, 1 saz, 2 qanun, 3 kora or harp |
| shift + third | `pick` | Soft finger to hard plectrum |
| shift + red | `width` | Stereo spread of the course's strings |

`type`, `course`, `pluck` and `pick` are taken when a note is plucked. `tone`, `decay`, `body` and `width` act on ringing notes too.

[oud/manual.md](oud/manual.md) has the steps card by card; the install page shows it beside the pack.

### Status

**Tried on a unit** on 2026-11-25: OS 1.7.3, open-field 0.19 (base 37); it also starts on open-field 0.21 (base 39). The tests were run by remote control over USB: keys and knobs sent as MIDI, the unit's log, its USB audio, and a webcam on the screen.

- **The eight sounds**, sent to the unit over MIDI and played at C4: pitch within 3 cents, a held key rings 1.5 s (`oud`) to 4.3 s (`bouzouki`), every sound is gone within 0.13 s of key-up, and no sample clipped.
- **The page** is drawn, with `SINGLE`, `DOUBLE`, `TRIPLE`, the cents and the cost mark whole.
- **The cost.** The base times every render of an engine and switches the engine off when renders take too long. Version 5 was switched off on triple courses (the sounds `saz` and `qanun`, `course` 72 and up) while the unit's USB audio was streaming. Version 6 runs a triple course at half the unit's rate, so that it costs about what a double course does. It was not switched off in about six minutes of hard triple-course playing with USB audio streaming. Single and double courses sound as in version 5.
- **Not tried:** picking the sounds from the unit's sound list, what each knob does to the sound, glide and bend, oud played through maqam. Nothing was judged by ear: every check was a measurement or a look through the webcam.

The first and third recordings were made with version 5 (single and double courses, which version 6 leaves as they were), the second with version 6.

### Limits

- **With the unit's USB audio streaming** (the unit used as a USB sound card), the largest renders of double and triple courses come close to the base's limit. Version 6 was not switched off in the tests, but the margin is small. If the base does switch it off, oud is silent until the next start.
- A triple course (`saz`, `qanun`, `course` 72 and up) runs its strings at half the unit's rate (44.1 kHz). From notes of about 784 Hz up it has less above 9 kHz than it had at the full rate, and nothing above 22 kHz.
- Up to six voices. No bridge buzz (jawari) and no sympathetic strings. Types 4 to 7 play as kora.
- At the top of the keyboard (C7 and up) the highs die faster than `tone` says, unevenly from note to note. Notes under 22.9 Hz are held at 22.9 Hz.
- The body lifts the notes that sit on its resonances, so levels are uneven from note to note.
- The page shows the values as set: an LFO moving a value does not move its number.
- The instruments' numbers are estimates, not measurements of instruments (see [Sources and thanks](#sources-and-thanks)). The other limits are in [the guide](docs/oud.md#limits).

## maqam

An [open-field](https://github.com/LaP0573/open-field) pack for the OP-1 Field on OS 1.7.3: **a sequencer for the synth that tunes as you play: each key sounds a maqam's own pitch, quarter tones included, with ornaments.**

![maqam's page with rast on C](media/maqam-rast.jpg)

*A photo of the unit's screen: maqam's page with rast on C at flavour 64, ornament `both`. E and B stand 50 cents low; on the way down B flat is played and B is not (`x`).*

maqam makes no patterns. While it is the synth's chosen sequencer and switched on, it takes every key and every MIDI note, plays it at the velocity you played, and at once bends it by a number of cents. The same keys then play a maqam's own pitches. There are eleven maqam modes (rast, bayati, saba, hijaz, nahawand, kurd, ajam, sikah, huzam, suznak, hijazkar) and two pure modes, which tune held chords in just intonation above the lowest held note. Notes struck hard can get a slide or a trill.

### Listen

| Recording | What it shows |
| --- | --- |
| [Rast with the four ornaments](media/maqam-01-rast-ornament-off-slide-trill-both.mp3) | One phrase in rast on C, four times: ornament off, slide, trill, both. The accented notes carry the ornament |
| [Rast at three flavours](media/maqam-02-rast-at-flavour-0-64-127.mp3) | The same phrase at flavour 0 (equal), 64 (24-tone: E and B at -50 cents) and 127 (fine) |
| [Rast, bayati, saba](media/maqam-03-rast-bayati-saba-on-c.mp3) | Rast, bayati and saba on C, a phrase each, ornament slide |

Played over MIDI by a script and recorded from the unit's own USB audio; only the level was changed. They also play in the browser on [the packs page](https://hooligan333.github.io/open-field-packs/#maqam).

All three play a stock sound, with the tuning pack on 12 equal.

### Use

1. If the [tuning pack](https://github.com/hooligan333/open-field-tuning) is installed, set it to `12 equal`: maqam's bends add to it.
2. On the synth, choose `maqam` in the sequencer list. It stands at the end, after the unit's own.
3. Press the sequencer key: maqam's page stands in for the sequencer's screen, and maqam is switched on. Pressed again there, the key switches it off.
4. Play. The four knobs work while the page shows.

| Knob | Value |
| --- | --- |
| blue | Mode: the eleven maqam modes, then `pure 5` and `pure 7` |
| second (ochre) | Tonic, C to B. Not used in the pure modes |
| third (grey) | Flavour, 0-127: 0 is 12-tone equal, 64 the 24-tone standard (half-flats at -50 cents), 127 the finer values. Starts at 64 |
| red | Ornament: off, slide, trill, both. Only on notes struck harder than velocity 96 |

For ornaments the unit's keyboard velocity must be on (a system setting), or an external MIDI keyboard with velocity is used. The four values are kept with the tape, not with each sound.

[maqam/manual.md](maqam/manual.md) has the steps card by card; the install page shows it beside the pack.

### Status

**Tried on a unit** on 2026-11-25: OS 1.7.3, open-field 0.19 (base 37); it also starts on open-field 0.21 (base 39). Run by remote control over USB, as for oud.

- The page stands in for the sequencer's screen and is drawn, the sequencer key switches maqam on and off, and the four knobs are taken.
- **The pitch.** With rast on C, flavour 64, ornament off and the tuning pack on 12 equal, E was measured at -50 cents each time, in all four play modes: poly (alone, ten in a row with a 3.6 s release, as a seventh note, on a stolen voice), mono, unison and legato.
- In one run of 88 notes the pack sent 1,163 bends; none was refused and no note ended late.
- **Not measured:** the other modes' pitches, the finer values, direction, the shape of the ornaments and the pure modes. Some of them are in the recordings, which were checked by level, length and pitch, not by ear.
- **Not checked:** maqam playing a pack's engine such as oud, and whether the four values come back with the tape after a restart.

### Limits

- It is a sequencer, so it takes the place of the synth's own sequencers while chosen: no arpeggio and maqam at once. The drum is not affected.
- Its bends add to the tuning pack. With both on rast, E comes out a quarter tone too low.
- MIDI out stays equal-tempered.
- When a note gets no free voice, its first 5 to 20 ms are 12-tone equal, then the pitch glides to its place.
- In the unison play mode the unit's own spread between its six voices is gone while maqam is on.
- At flavour 64, the start value, direction is not heard: the ascending and descending forms differ only in the finer values.
- The finer values (flavour 127) are estimates, not measurements. Treat them as a start to adjust by ear.
- No jins switch: each maqam has one fixed set of keys. The other limits are in [the guide](docs/maqam.md#limits).

## Install

Tick them on open-field's install page once they are listed there, or copy `oud.pack` and `maqam.pack` (or one of them) into the unit's `packs` folder in disk mode and restart.

If the unit does not start with them, hold the **help** key while switching on: it then starts with no packs, and you can delete the files in disk mode.

oud's eight sounds need no copying: the pack carries them. They come into the unit's sound list in a folder `oud`, which shows after the next start. So after the first start with oud, switch the unit off and on once more to see the folder. The engine itself is picked with shift + T1.

Neither pack needs the other, and both need open-field's base, 0.12 (base 30) or newer.

## Files

| File | What |
| --- | --- |
| `oud.pack` | The pack oud, version 6 |
| `maqam.pack` | The pack maqam, version 3 |
| `docs/oud.md`, `docs/maqam.md` | The full guides |
| `oud/manual.md` | oud's manual: the steps card by card, shown on the install page |
| `oud/changes.json` | oud's notes of what changed in each version |
| `oud/picture.png` | The tile picture the install page shows for oud |
| `oud/pictures/` | The pictures of oud's manual |
| `maqam/manual.md` | maqam's manual: the steps card by card, shown on the install page |
| `maqam/changes.json` | maqam's notes of what changed in each version |
| `maqam/picture.png` | The tile picture the install page shows for maqam |
| `maqam/pictures/` | The pictures of maqam's manual |
| `source/oud/` | oud's source: `oud.cpp` (the engine's entry and the page), `oud_core.h` (strings, body and tables), `recipe.json`, the eight sounds as `.json` files, `oud-page.svg.make` (the page's picture), `oud_card.s` and `oud_pictures.s` (made by the build) |
| `source/maqam/` | maqam's source: `maqam.cpp` (keys, knobs and the page), `maqam_core.h` (the logic), `maqam_tables.h` (the cents), `recipe.json`, `maqam-page.svg.make` (the page's picture), `maqam_card.s` and `maqam_pictures.s` (made by the build) |
| `media/oud-double-course.jpg`, `media/oud-qanun-triple-course.jpg`, `media/maqam-rast.jpg` | Photos of the unit's screen, taken by a webcam |
| `media/oud-01-taqsim-in-rast.mp3`, `media/oud-02-the-eight-sounds.mp3`, `media/oud-03-three-parts-in-hijaz.mp3` | oud's recordings |
| `media/maqam-01-rast-ornament-off-slide-trill-both.mp3`, `media/maqam-02-rast-at-flavour-0-64-127.mp3`, `media/maqam-03-rast-bayati-saba-on-c.mp3` | maqam's recordings |
| `LICENSE` | The MIT licence |

## Build

Copy `source/oud/` into an open-field tree as `examples/oud/` and `source/maqam/` as `examples/maqam/`, then:

```bash
python -I tools/pack_build.py build3 --recipe examples/oud/recipe.json --profile profiles/op1f-1.7.3.json --out out/oud.pack
python -I tools/pack_build.py build3 --recipe examples/maqam/recipe.json --profile profiles/op1f-1.7.3.json --out out/maqam.pack
```

Built this way against open-field 0.21, they come out byte for byte as the files here.

## Sources and thanks

- Both packs run on [open-field](https://github.com/LaP0573/open-field): its base, its levels for engines and sequencers, and its build tools.
- oud's string is the Karplus-Strong plucked string. The oud's two lowest body resonances (150 and 220 Hz) come from a measurement in a student wiki of a physics course (UBC Phys341, 2020), read second-hand. Every other number of the instruments is an estimate from the literature or a judgement made while building.
- maqam's keys and 24-tone values come from maqamworld.com and Wikipedia. Its finer values are estimates: none comes from a measurement read in a source.

Unofficial; not made, endorsed or supported by Teenage Engineering. MIT licence.
