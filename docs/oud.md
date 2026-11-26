# oud: the guide

`oud` is a synth engine pack for the OP-1 Field on OS 1.7.3 with [open-field](https://github.com/LaP0573/open-field): plucked strings in courses. The oud comes first, then its relatives: saz, qanun, kora and harp, bouzouki, lute. This is the guide to **version 6 (2026-11-25)**. The short page is the [README](../README.md).

It is a pack of open-field's level 9: a synth engine in the unit's own list of engines. It needs open-field 0.12 (base 30) or newer; an older base leaves the pack out. It changes no place of the firmware.

![oud's page with a double course](../media/oud-double-course.jpg)

*A photo of the unit's screen: oud's page with the type `oud` and a double course.*

The numbers in the tables below were measured on a computer, on the same code the unit runs. What was measured on a unit is under [On the unit](#on-the-unit).

## How it makes its sound

Each voice plays one, two or three strings (a course). Each string is a delay-line (Karplus-Strong) string: a line one period of the note long, its length set every block from the pitch the unit hands the engine and moved smoothly across the block, so glide, bend and alternate tunings come through as they are, from the first frame of a note. A pluck feeds a plectrum or finger shape into the line over the note's first period: brighter for a hard pick or a hard key, combed by where along the string it is plucked. After that, each pass of the wave round the line darkens it a little, so the highs die first, as on a real string. The strings of a course are detuned a few cents apart and plucked a few ms apart (each starting in phase with the first), which gives a double course its chorus. A body of three resonances colours the sum. The strings can be spread left and right, and the engine is stereo.

## Picking it

On a synth sound, hold **shift** and press **T1**, then pick `oud`. The list is sorted by name, so it comes after `fm` (and after `gangsa` or `fold` if those packs are there).

Its eight sounds are in the sound list in a folder `oud`. The pack carries them; the folder shows after the next start, so after the first start with the pack, switch the unit off and on once more.

## The eight values

| Knob | Value | Range (start) | What it does to the sound |
| --- | --- | --- | --- |
| blue | `pluck` | 0-127 (30) | Where the string is plucked: 0 is at the bridge (0.04 of the string: thin and nasal), 127 the middle (0.5: round and hollow). On a bare single string the even harmonics at 127 sit at least 30.7 dB, and every 4th at 58 (a quarter) at least 26.6 dB, under their neighbours; in a whole sound the body and the course's slightly different pluck points fill the notches in part |
| second | `tone` | 0-127 (64) | How long the highs last. The time for the 6th harmonic to fall 20 dB against the fundamental, 0.12 s at 0 to 8 s at 127, divided by the type's darkness (the oud at 64: 0.62 s; measured 0.616-0.637 s). From 82 Hz to 988 Hz the time stays within x1.01, x1.03 and x1.03 at tone 32, 64 and 100 (chromatic neighbours within x1.024), x1.99 at tone 0. Lower notes at dark tones fall slower than asked (Limits) |
| third | `course` | 0-127 (40) | 0-15: one string. 16-71: a double course, detune rising from 0 to 12 cents. 72-127: a triple course (qanun-like), the same detune rising again. The second string is tuned up, the third down. The later strings start in phase with the first, so at 0 cents no harmonic is combed out (the fundamental +0.3 to +2.9 dB over a single string, 41 Hz-1 kHz) |
| red | `decay` | 0-127 (70) | The ring time while the key is held: the fundamental falls 60 dB in 0.15 s at 0, 1.68 s at 70 and 12 s at 127, the same in seconds at any pitch (within 2.2 %). At the darkest tones the loop's own loss can be the larger: then a long decay rings shorter, never longer (not measured in this version) |
| shift + blue | `body` | 0-127 (64) | How much of the body's three resonances is mixed in. 0 is the bare strings. At 127 a harmonic on the type's strongest mode rises +9.7 to +9.8 dB and the whole note +4.9 to +7.5 dB; the strings' direct share falls to a half as body rises |
| shift + second | `type` | 0-7 (0) | The instrument: 0 oud, 1 saz, 2 qanun, 3 kora or harp. 4-7 play as 3 for now, kept for later types so saved sounds keep their meaning |
| shift + third | `pick` | 0-127 (64) | Soft finger (0) to hard plectrum (127). Harder is brighter, with more of the risha's scratch. Pick and velocity together set the excitation's cut-off, scaled with the note's period, so the whole travel is heard at every pitch and velocity (pick 0 to 127: harmonics 5-10 +13.8 dB at 220 Hz; pick 64 to 127: harmonics 2-16 +4.1 dB or more, velocity 64-127). The fundamental moves about 0.5 dB |
| shift + red | `width` | 0-127 (64) | Stereo spread of the course's strings. 0 is mono (both channels the same). At 127 the side strings are only on their side, and the centre string of a triple course stays centred. Left + right is the same at any width (the speaker's mono sum does not change); in headphones the side strings get up to 3 dB louder at 127. The body and a single string are always centred, and a single string does not change with width |

`type`, `course` (with its detune), `pluck` and `pick` are taken when a note is plucked: turning them while a note rings changes the next pluck, not the ring. `tone`, `decay`, `body` and `width` act on ringing notes too.

`pick`, which players may reach for more often than `course`, is behind shift.

**Velocity** changes the timbre only: harder is brighter. From velocity 10 to 127 (pick 64), harmonics 5-10 rise by 9.8 dB and the fundamental by 0.5 dB. Loudness, the envelope and pan are the unit's own, as for every engine.

## The types

| # | Name | Body resonances | String | Strings of a course plucked |
| --- | --- | --- | --- | --- |
| 0 | `oud` | 150, 220, 400 Hz | the darkest (highs die 1.6 times faster than `tone` says), a little risha click | 2.9 ms apart |
| 1 | `saz` | 200, 330, 550 Hz, a light body | the brightest (0.35 times), a stiffer attack | 1.45 ms apart |
| 2 | `qanun` | 120, 250, 450 Hz, low Q | bright (0.6 times), crisp | 1.45 ms apart |
| 3 | `kora` / harp | 110, 220, 400 Hz | in between (0.9 times), a softer attack | 4.35 ms apart |

Only the oud's 150 and 220 Hz come from a measurement, and that is second-hand from a student wiki. The other numbers are estimates from the literature, or judgements made while building. Nothing was checked against an instrument or a recording of one.

## The sounds

All eight use the unit's envelope with an instant attack, full sustain and a short release (0.2 s), so that a held key rings for the engine's decay and letting go stops the note like a damped string. The engine's own decay ends every note anyway, so no voice can hang. No effect and no LFO are on. The sounds are the eight `.json` files in `source/oud/`; the sound `oud` holds the engine's start values.

| Sound | Values (pluck, tone, course, decay, body, type, pick, width) | Octave | What it is |
| --- | --- | --- | --- |
| `oud` | 30, 64, 40, 70, 64, 0, 64, 64 | -1 | the oud: a double course (5 cents), plucked near the bridge with a risha. Rings 1.7 s held |
| `oud dark` | 62, 40, 40, 70, 80, 0, 20, 50 | -1 | the same oud played softly with a finger towards the middle: round, dull, more body |
| `saz` | 24, 64, 87, 95, 75, 1, 80, 80 | 0 | bright steel triple course (3 cents), hard pick near the bridge. Rings 4 s |
| `qanun` | 25, 64, 100, 85, 60, 2, 90, 90 | 0 | triple course (6 cents), crisp and wide. Rings 2.8 s |
| `kora` | 50, 60, 0, 75, 60, 3, 40, 40 | 0 | a single soft-thumbed string, warm, a deep resonant body. Rings 2 s |
| `bouzouki` | 15, 80, 50, 100, 65, 1, 127, 90 | 0 | the brightest: steel double course (7 cents), hard pick right at the bridge. Rings 4.7 s |
| `harp` | 30, 70, 0, 95, 40, 3, 70, 30 | 0 | a single plucked string, long and clean, little body. Rings 4 s |
| `lute` | 45, 55, 30, 70, 50, 0, 40, 70 | -1 | a gentler double course (3 cents) on the oud's body, plucked further in. Rings 1.7 s |

"Rings" is the fundamental's fall of 60 dB while the key is held. The highs die sooner.

**The envelope numbers.** In the unit a larger release number is a shorter release, and the eighth envelope number is the sound's volume. Versions 1 to 3 carried a release that came to 3.8 s, not 0.2 s, so notes rang on after key-up, and a volume about 15 dB too low. Since version 4 the sounds carry a release of 0.2 s (15040) and the volume of open-field's `pluck` sounds (23909). On the unit every sound is gone within 0.13 s of key-up ([On the unit](#on-the-unit)).

**Levels.** The sounds are evened out over the first 100 ms (one voice, velocity 127): the mean over 98, 147, 220, 330 and 494 Hz is within 1.2 dB from sound to sound, and at three reference notes an octave apart in each sound's own register (G2, G3, G4 for `oud`, `oud dark` and `lute`, which sit an octave down; G3, G4, G5 for the others) every sound is within 3.0 dB of `oud` at its own (the most: `saz` at G3, +3.0 dB, its 200 Hz mode under the fundamental). They peak at -6.7 to -9.6 dBFS. All eight on one and the same note can be up to 6.8 dB apart (147 Hz, where `oud dark`'s body sits on the oud's 150 Hz mode): the body's modes lift the notes on them, as on the instruments, and flattening that would take the bodies' character away. They are measured apart, not assumed: their spectra over the first 100 ms at 220 Hz differ by at least 3.6 dB RMS over harmonics 2-12 (the closest pair: oud and harp). One voice of `oud` is about as loud as open-field's `pluck` example and about 4 dB under the pack `gangsa`'s saron.

These levels were measured before version 6. With it the triple-course sounds moved a little: within 0.5 dB over the first 100 ms, and `saz` at G3 from +3.0 to +3.3 dB against `oud`.

## With the tuning pack, and with maqam

The unit hands the engine its pitch already retuned. So if you choose **maqam / rast** or **maqam / bayati** on the [tuning pack](https://github.com/hooligan333/open-field-tuning)'s page (shift + metronome), oud's keys follow: rast with E and B half-flat on C, bayati with D half-flat. Nothing is set in oud. The tuning pack changes a note when it starts, so a note already ringing keeps its pitch. The recording [oud-01-taqsim-in-rast.mp3](../media/oud-01-taqsim-in-rast.mp3) was made this way, with the tuning pack on maqam / rast.

The pack [maqam](maqam.md) in this repository does it another way: it bends each note as it is played. A level-9 engine is handed its pitch with glide and bend in it, so oud should follow maqam's bends as a stock engine does. This has not been tried on a unit.

## Playing

- **Slides between notes**: with the unit's glide (portamento) on, the pitch slides from the first frame of the note, within about 1 cent for glides slower than 0.15 s; after a very fast swoop of 2-3 octaves (5-30 ms) the pitch can wobble by up to about 13 cents for some 10-30 ms before it settles (a delay line lags a fast-moving delay). The unit starts a glided note at the previous note's pitch; the string's length follows the step block by block (moved smoothly inside each block), during the pluck as after it, so the pluck's shape and the darkening both follow the slide. Whether a new key re-plucks (poly: most likely a new voice) or carries on the ringing string (mono or legato) is the unit's choice, and was not looked at on a unit.
- **Bends**: pitch bend moves a ringing note the same way, as far as the unit bends it; the highs keep dying as `tone` says at the new pitch (below about 2 kHz; above, see Limits), and the cost does not change with it.
- **Tremolo** (the risha's fast repeated plucks): play the same key quickly again and again. A pluck on a ringing string replaces its vibration without a click (beyond the pluck itself the junction steps at most 0.042 of a fresh pluck's largest step). A voice the unit steals for a note at another pitch fades its old vibration out over a block under the new pluck (at most 0.219 of that pluck's largest step, 4 kHz to 30 Hz). A smaller course after a larger one silences the strings it drops.
- **Velocity** for brightness: a light touch is duller, a hard one brighter, with the loudness following the unit's own velocity setting.

Glide and bend were measured on the computer only; they were not tried on a unit.

## The page (T1)

The pack's own picture stands in for the engine page. Each part is moved or written only when its value changes.

- **Top left, `pluck`**: a gauge with a needle, and the number.
- **Left, `tone`**: the number, large, and under it the highs' time for this type (`0.62 s`).
- **Top right, `course`**: `single`, `double` or `triple`, the detune (`5.67 cents`; none for a single string), `cost 1/3` to `3/3`, and one to three string marks.
- **Right, `decay`**: the number, large, and under it the ring time (`1.68 s`).
- **Bottom row**: `body`, a pictogram of the type (oud, saz, qanun or kora; types 4 to 7 show as kora), `pick` and `width`. `width` is dimmed on a single string, where it does nothing.
- **The middle**: an oud with its strings and the risha. The risha stands where the string is plucked, so it moves with `pluck`, and it tilts with `pick`. A double course shows a second string and a triple a third, drawn a little further apart as the detune rises. The rosettes on the body are drawn in three steps as `body` rises (from 16, 64 and 112).

The cost marks show 1, 2 and 3 of 3 for single, double and triple. Since version 6 that is the order of the costs, not their proportion: a triple course counts about 5 % more than a double.

When the base has switched the engine off, the drawing is dimmed and the page says `switched off` and `until next start`. When the base cannot give the engine its memory, the page says `no room`.

The values are shown as set, so an LFO moving a value does not move its number on the page.

If the picture cannot be made, the pack paints the values on the base's blank page instead: pluck, tone, course and decay in a top row; body, the type's name, pick and width in a second row; under them `ring 1.68 s`, `highs 0.62 s` and the course (`double 5.24 cents`); and a plain picture of the course, with the bridge on the left, the nut on the right, one line a string and a red mark where each string is plucked.

## On the unit

Tried on 2026-11-25 on a unit with OS 1.7.3 and open-field 0.19 (base 37); the pack also starts on open-field 0.21 (base 39). The tests were run by remote control over USB: keys and knobs sent as MIDI, the unit's log, its USB audio, and a webcam on the screen. Nothing was judged by ear.

### The sounds

The eight sounds were sent to the unit over MIDI (not picked from the unit's list) and played at C4, velocity 100. These are version 5's figures; version 6's are within 0.03 s, 0.01 s, 0.3 dB and 3 cents of them.

| Sound | Held: 60 dB down after | Let go after 1 s: 40 dB down after | Peak |
| --- | --- | --- | --- |
| `oud` | 1.54 s | 0.06 s | -19.8 dBFS |
| `oud dark` | 1.55 s | 0.07 s | -21.8 |
| `lute` | 1.54 s | 0.06 s | -20.3 |
| `kora` | 1.95 s | 0.09 s | -21.7 |
| `qanun` | 2.43 s | 0.13 s | -16.5 |
| `saz` | 3.28 s | 0.12 s | -18.5 |
| `harp` | 3.83 s | 0.13 s | -20.0 |
| `bouzouki` | 4.25 s | 0.12 s | -17.1 |

Pitch was within 3 cents and no sample clipped. For comparison, three stock sounds on the same unit peak at -17.5, -17.0 and -13.1 dBFS.

### The cost

The base times every render of an engine, interrupts included. It switches the engine off until the next start when eight renders in one second each take over 80,000 cycles, or one takes over 120,000. oud declares 40,000, the level's most.

**The large single renders come with the unit's USB audio.** With six voices ringing and the computer holding the unit's USB audio device closed, `harp` averaged 19,700 cycles a render with 33,200 to 35,100 at most, and `qanun` (version 6) 33,800 with 46,700 to 51,500 at most, twice 61,000. With the device open, `harp` averaged 20,800 with 52,800 to 57,400 at most, and `qanun` 35,500 with 75,400 to 78,000 at most. Every other figure here was taken with USB audio streaming.

**Version 5** averaged 46,100 cycles on a triple course, with single renders of 88,500 to 91,900, and the base switched it off twice in ordinary playing: on `qanun` with the page open (the most 90,382 cycles) and on `saz` with the page closed (the most 96,759). Both times the unit's USB audio was streaming. Its single- and double-course sounds were not switched off.

**Version 6**, six-note chords, USB audio streaming:

| Sound | Average | Most | Version 5: average / most |
| --- | --- | --- | --- |
| `harp` (single) | 20,800 | 56,900 | 20,400 / 56,700 |
| `oud` (double) | 33,600 | 73,200 | 33,200 / 73,800 |
| `qanun` (triple) | 35,400 | 77,600 | 46,100 / 88,500 to 91,900 |
| `saz` (triple) | 35,400 | 78,400 | (switched off) |

A voice sounding alone costs more than one of six: `harp` 26,000, `oud` 37,000, `qanun` and `saz` 38,000 to 40,000.

Version 6 was **not switched off** in about 6 minutes of triple-course playing on `qanun` and `saz`: one voice ringing, a note plucked again twice a second, lines of 6, 10 and 16 notes a second, six-note chords 2 and 4 times a second, and the phrase that switched version 5 off, played three times with the page shown. The largest renders were 74,000 to 79,800 in most periods. Three single renders went over the base's line of 80,000 in all that time (83,858, 92,340 and 92,526); eight in one second are needed.

So with USB audio streaming, a double and a triple course both stay only 1,000 to 6,000 cycles under the base's line in most periods.

### The page

Seen through the webcam: the page is drawn, and `SINGLE`, `DOUBLE`, `TRIPLE`, the cents (`5.67 CENTS`, `6.11 CENTS`) and `COST 1/3` to `3/3` are whole.

### Not tried

- The sounds picked from the unit's sound list.
- What each knob does to the sound.
- Glide and bend, on any course.
- `switched off` and `until next start` on version 6's page (it was never switched off).
- oud played through maqam.
- Anything by ear.

## Versions

- **1** (2026-11-22): on a unit a render took up to 99,550 cycles against the 40,000 declared, and the base switched oud off.
- **2** (2026-11-23): the same sound, bit for bit, from a quarter less memory and fewer stores.
- **4** (2026-11-24): the sounds' release and volume corrected (above).
- **2 to 5** were not switched off on single and double courses. **5** was switched off on triple courses while the unit's USB audio was streaming.
- **6** (2026-11-25): a triple course runs its three strings at half the unit's rate and costs about what a double does. Single and double courses run the code they ran in version 5 and sound as they did, bit for bit. Five texts of the page got more room: version 5 showed `DOUBL` for `double`.

## Limits

- It needs open-field 0.12 (base 30) or newer. An older base leaves the pack out.
- **With the unit's USB audio streaming, the largest renders of double and triple courses come close to the base's limit** (above). Version 6 was not switched off in the tests, but the margin is 1,000 to 6,000 cycles in most periods. If the base switches oud off, it is silent until the next start.
- Up to six voices, 128 frames a render. The cost hardly depends on pitch, glides, bends or jumps: the line moves one cell a frame whatever the note. Counted on the pack's own object, run instruction by instruction on a computer (with lists of glides, pitch jumps of 2.3-5 octaves on a ringing course and a random step every block): a ringing triple course 24,497-25,190 cycles a render since version 6 (its strings at half the rate; 33,892-34,734 before), at worst 28,857 (a glide up from 30 Hz while ringing); a single string about 14,500 (at worst 19,265), a double about 24,000 (at worst 26,408). 40,000 are declared, the level's most. **This is counted, not measured**: cache misses and interrupts are not in it, and they are large for this design. Version 1 counted about 37,000 at most but took up to 99,550 on a unit. Six voices at the counted worst take 173,142 cycles, about 30 % of an audio block.
- **A triple course (course 72 and up: `saz`, `qanun`) runs its strings at half the unit's rate** (44.1 kHz) since version 6, read by six points and spread over the block by a cubic. Against the full-rate strings its level, ring and harmonics are the same up to notes of about 1 kHz; from notes of 784 Hz up it has less above 9 kHz (the 12th harmonic 17 to 30 dB lower after half a second), nothing above 22 kHz, and its notes start 45 microseconds later. The spreading filter is 1.6 dB down at 15 kHz.
- A voice takes 75,860 bytes of the base's memory: 455,232 bytes, about 445 KiB, for six voices. It is asked once, at the first frame; when the base cannot give it, the page says `no room`.
- Pitches above about 8 kHz (beyond any key; reachable only by a pitch LFO or bend that far up) confuse the period tracking and a string can fall silent; nothing is read outside its memory.
- With glide on and a course sound, a glide of an octave or more can weaken the fundamental by a few dB (up to about 4 dB on 0-cent courses, more with detune, where it is partly the normal chorus beating), because the later strings are plucked at the glide's starting pitch. Single strings are not affected.
- During glides of 2 to 3 octaves the output carries a small sub-audio offset (about 36 dB under the note); with ordinary glides of up to an octave it is 60 dB under.
- The line holds 4,096 cells: notes under 22.9 Hz are held at 22.9 Hz.
- The top notes (above about 2 kHz, C7): the string is read between cells by a 4-point interpolation that loses some highs on every pass, most when the period's fraction is near a half. At these pitches that loss is more than `tone` asks, so the highs die faster than `tone` says and by an amount that changes from note to note: between neighbouring semitones from 2.3 to 4.5 kHz the 2nd and 3rd harmonics' fall differs by up to about 4-5 times, and their level against the fundamental at 0.5 s by up to about 20 dB. `tone` still acts there (tone 0 is duller), but weakly above about 3 kHz. Below 2 kHz neighbours stay within about 1.7 times (1,760 against 1,864 Hz). The difference is audible only at the top of the keyboard, C7 and up. A flatter read (6 points, or an allpass) would cost some 2,000 cycles a render or the pitch's accuracy at the top, and was not made.
- A sudden jump up of pitch on a ringing note (legato, a large bend, an LFO on pitch) that shortens the period by more than 64 frames in one render (at 110 Hz a jump of over about 1.3 semitones, at 440 Hz about 5; glides up to 16 octaves a second stay under it) leaves the cells beyond the nearest 4 a pass less darkened: a faint brightness for one period. This keeps the cost the same however far the pitch moves.
- Low notes at the darkest tone darken slower than `tone` asks: at tone 0 the 6th harmonic's fall is up to 2 times the time between 82 Hz and 988 Hz and up to 4 times at 41 Hz; at tone 32 up to 1.38 times at 41 Hz; from tone 64 up they are as asked. There the loop filter is at its strongest.
- At the darkest tones the loop's own loss at the fundamental can be more than `decay` asks: then a long decay rings shorter than its seconds, never longer.
- A re-pluck replaces the strings' vibration, but the body's ring carries on under the new pluck. On a course, the old note's side strings fade over a block at the re-pluck, before their own new plucks a few ms later.
- The body makes levels uneven from note to note: all eight sounds on one and the same note span up to 6.8 dB (147 Hz). Each sound is evened in its own register (within 3.3 dB of `oud` at three reference notes), not on every note.
- **Not in it**: the sitar-like bridge buzz (jawari) and sympathetic strings. Room is kept for them in the type table, so a later version can add them without changing what saved sounds mean.

## Files

| File | What |
| --- | --- |
| `oud.pack` | The pack, version 6 |
| `source/oud/oud_core.h` | The DSP: the strings, the pluck, the body and their tables. The same code on the unit and on a computer |
| `source/oud/oud.cpp` | The engine's render and reset, and the page |
| `source/oud/recipe.json` | The pack's name and version, the eight values and the eight sounds |
| `source/oud/oud.json`, `oud_dark.json`, `saz.json`, `qanun.json`, `kora.json`, `bouzouki.json`, `harp.json`, `lute.json` | The eight sounds |
| `source/oud/oud-page.svg.make` | The page's picture |
| `source/oud/oud_card.s`, `source/oud/oud_pictures.s` | Made by the build from the recipe: do not edit |

Comments in the source name other files of the tree it was written in (tests, table generators and notes). Those are not in this repository.

How to build the pack is in the [README](../README.md#build).

Unofficial; not made, endorsed or supported by Teenage Engineering. MIT licence.
