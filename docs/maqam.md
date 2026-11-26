# maqam: the guide

`maqam` is a sequencer pack for the OP-1 Field on OS 1.7.3 with [open-field](https://github.com/LaP0573/open-field) that tunes as you play. This is the guide to **version 3 (2026-11-24)**. The short page is the [README](../README.md).

It does not make patterns. While it is the synth's chosen sequencer and switched on, it takes every key and every MIDI note. It plays each one through the base's `op1f_note_on` at the velocity you played, then at once bends that note by a number of cents with `op1f_note_bend`. The same keys then play a maqam's own pitches. That pitch can depend on direction, so a note reached from above takes the descending form. In the pure modes the keys play chords in just intonation instead.

It is a sequencer of open-field's level 5, with its four values kept with the tape through level 7. It needs open-field 0.12 (base 30) or newer, and it changes no place of the firmware.

![maqam's page with rast on C](../media/maqam-rast.jpg)

*A photo of the unit's screen: maqam's page with rast on C at flavour 64, ornament `both`.*

It was tried on a unit on 2026-11-25: see [On the unit](#on-the-unit).

## How it differs from the tuning pack, and how the two combine

| | tuning pack | maqam |
| --- | --- | --- |
| What it changes | The unit's note table: one fixed pitch for each key, for the whole unit (synth, drum, sampler, MIDI in) | Each note it plays, as it plays it: a bend on top of the note table |
| Depends on what is played | No | Yes: direction, held chord (pure modes), ornaments on hard notes |
| Where | Everywhere | The synth, while `maqam` is its chosen sequencer and switched on |

A bend is counted from the unit's own pitch for the note, so **the two add**. With the [tuning pack](https://github.com/hooligan333/open-field-tuning) on `12 equal`, maqam's cents are exactly what you hear. With the tuning pack on `rast` and maqam on rast, the E half-flat comes out a quarter tone too low (-50 from the tuning pack plus -50 from maqam). The page's help line says this. Two ways to use them together:

- Set the tuning pack to `12 equal` whenever you use maqam. This is the normal case.
- Use the tuning pack on purpose for a fine tune of the whole unit, for example to move the tonic a few cents. maqam's offsets then sit on top of it.

## The page and the four knobs

The page appears while maqam is the synth's sequencer and the sequencer screen is up. The four knobs only work while the page shows. The values are clamped at their ends and never wrap round.

| Knob | Value |
| --- | --- |
| Blue | Mode: `rast`, `bayati`, `saba`, `hijaz`, `nahawand`, `kurd`, `ajam`, `sikah`, `huzam`, `suznak`, `hijazkar`, `pure 5`, `pure 7` |
| Second (ochre) | Tonic, C to B. Not used in the pure modes |
| Third (grey) | Flavour, 0-127. Starts at 64 (where direction changes nothing: see Direction) |
| Red | Ornament: off, slide, trill, both |

The page is the pack's own picture: a qanun with twelve strings, one for each key from C to B. It shows:

- the mode's name;
- the tonic's letter, with a sharp or flat sign where it has one, and a half-flat sign for sikah and huzam;
- an arrow up or down for the last note's direction, shown while a key is held and for 2 s after the last key goes up;
- the flavour as a small ruler running from `equal` through `24-tone` to `fine` (in the pure modes from `equal` to `pure`), with its number;
- the ornament, with `on notes harder than 96`;
- on each string a lever, as a qanun's mandal, that moves with the key's cents: down for a key played low. At rest it shows the form in use. While a key is held it shows that note's bend as it is now, so a slide or a trill is seen moving. The lever stops at 75 cents;
- a dot for each key that is a degree of the maqam, the tonic's in ochre, and the keys' names under the strings;
- above each degree its cents in the ascending form at the current flavour. Below are the descending form's differences: other cents, or `x` where the key is not used on the way down;
- a help line: bends add to the tuning pack, and MIDI out stays equal;
- a notice when the sequencer is switched off.

In the pure modes the twelve strings stand for the interval classes above the lowest held note, with their cents.

If the picture cannot be made, the pack paints the same values on the base's blank page instead.

## The maqam modes

Each maqam is written on C and moved to the tonic knob's key. Keys outside the maqam play their equal-tempered pitch (0). Where the two forms use different keys, both keys keep their pitch in both directions. Rast is the example: you press B half-flat going up and B flat going down.

Cents are relative to 12-tone equal temperament, in three columns: 24-tone standard (flavour 64), then the finer value ascending / descending (flavour 127). Flavour 0 plays every key equal-tempered. The numbers are the tables in `source/maqam/maqam_tables.h`.

| Mode | Keys on C (up; down where different) | Bent keys: standard (finer up / down) | Slide |
| --- | --- | --- | --- |
| rast | C D E F G A B; down Bb for B | E -50 (-45 / -57), B -50 (-42 / -42) | 50 |
| bayati | C D Eb F G Ab Bb | D -50 (-55 / -65) | 50 |
| saba | C D Eb E G Ab Bb | D -50 (-55), E 0 (-12) | 50 |
| hijaz | C Db E F G Ab Bb | Db 0 (-5), E 0 (-10) | 100 |
| nahawand | C D Eb F G Ab B; down Bb for B | Eb 0 (+16) | 100 |
| kurd | C Db Eb F G Ab Bb | Db 0 (-7) | 100 |
| ajam | C D E F G A B; down Bb for B | E 0 (-14) | 100 |
| sikah | on E: E F G A B C D | E -50 (-53), B -50 (-42) | 50 |
| huzam | on E: E F G Ab B C D | E -50 (-53), B 0 (-10) | 50 |
| suznak | C D E F G Ab B | E -50 (-45 / -57), B 0 (-10) | 50 |
| hijazkar | C Db E F G Ab B | Db 0 (-5), E 0 (-10), B 0 (-10) | 100 |

**Sikah and huzam** start on a half-flat note. The tonic knob names the key *above* that note, and that key itself plays a quarter tone low. So `sikah on E` plays E half-flat, F, G, A, B half-flat, C, D. These are the same pitches as rast on C.

**The numbers.** The 24-tone standard values come from maqamworld and Wikipedia. Every finer value is an **estimate**: either a reading of reported practice, or a theoretical ratio (27/22, 11/9, 6/5, 5/4). No finer value comes from a measurement read in a source. The best leads were not read: Marcus 1993 and Al-Derbi and Al Matani 2026. Treat flavour 127 as a starting point to adjust by ear, not as an authority. To change a number, edit `source/maqam/maqam_tables.h` and build again. That file was generated from a data file by a script; neither is in this repository, so the edit is by hand.

## Direction

A note lower than the note played before it takes the descending form. A higher note takes the ascending form. The same note again keeps the direction it had. The memory is shared by the keyboard and MIDI. It forgets after 2 s with no key held, and the next note then counts as ascending. The direction only matters where the two forms differ: rast's E at fine flavour, bayati's D, suznak's E. Everywhere else the two forms are the same.

**At flavour 64, the start value, direction is not heard in any maqam.** Both directions then play the 24-tone standard, which is the same up and down. The ascending and descending forms differ only in their finer values, so direction is heard only with flavour above 64: try 100 or 127. (Where the two forms use different keys, as rast's B half-flat up and Bb down, you press the other key yourself, at any flavour.)

## Flavour

Flavour 0 is 12-tone equal temperament, the same as no maqam at all. Flavour 64 is the 24-tone standard, with half-flats at exactly -50. Flavour 127 is the finer values. Values in between are a straight blend, rounded to the cent. In the pure modes, 0 is equal temperament and 127 is pure, as `offset x flavour >> 7`.

## Ornaments (red knob)

Ornaments are played only on notes **struck harder than velocity 96**. Softer playing stays plain. They run only in the maqam modes, never in the pure modes.

**The unit's keyboard velocity must be on** for this (and for velocity at all). It is a system setting: shift + COM opens the settings (OS 1.7.x), then sys (T1), keyboard, velocity: set it to soft or hard. With velocity off every key comes at one fixed velocity, so either every note gets the ornament or none does. An external MIDI keyboard with velocity works too.

- **slide**: the note starts below its pitch and rises to it in a straight line over 131 ms. It starts 50 cents below in maqamat with half-flats and 100 cents below in the others.
- **trill**: the note **starts on the next key of the maqam above it** (as a bend), then drops to its own pitch, then up once more, at 65.5 ms each, and rests on the note: above, note, above, note. The size is the maqam's real step at the current flavour: 150 cents from rast's E half-flat to F, 300 from hijaz's Db to E. It is a bend of the same note, not a second note.
- **both**: the slide, then the trill (328 ms in all). The slide goes straight into the upper note.

The tick moves the ornaments. Their timing follows the clock's microseconds a pulse, so it is the same at every tempo. Every ornament ends on the note's own pitch. If no tick has come in the last 100 ms, a hard note plays plain instead. If the ticks stop while an ornament is under way (a sound load, for example), the ornament stops where it is and the next key you press or let go puts the note on its own pitch. Only the tick or a key can send a bend, so a note can stay bent until one of them comes.

## Pure modes

In `pure 5` and `pure 7` every held note is tuned against the **lowest held note**, by its interval class above it:

| | 1 | m2 | M2 | m3 | M3 | 4 | tt | 5 | m6 | M6 | m7 | M7 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| pure 5 | 0 | +12 | +4 | +16 | -14 | -2 | -10 | +2 | +14 | -16 | -4 | -12 |
| pure 7 | 0 | +12 | +4 | +16 | -14 | -2 | **-18** (7/5) | +2 | +14 | -16 | **-31** (7/4) | -12 |

The lowest note stays equal-tempered and a single note is not bent. Held notes are retuned only when the lowest held note changes, either because a lower note is added or because the lowest note is let go. At that moment the held notes move, typically by 10-16 cents and at most 32 (pure 5) or 47 (pure 7, a 7/4 becoming a minor third): that is the price of a pure chord. The minor seventh in pure 5 is 16/9 (-4), not 9/5 (+18). The third knob blends from equal (0) to pure (127).

## What happens to notes

- Each key's down plays one note at the velocity played, and its up ends that note. The up ends the note its own down began, even if the octave moved in between.
- The same note from a key and from MIDI: the second down ends the note and starts it again. The note ends when the last of the two comes up. If one source's up and the other's down of that note come within microseconds of each other on two threads, and the up's note-off lands after the down's note-on, maqam starts the note once more.
- A key held across a change of mode, tonic or flavour keeps its pitch until you let it go. The exception is the pure modes, as described above.
- If you switch the sequencer off, pick another one, or leave the synth, the base ends every note maqam left sounding, and maqam forgets the keys held. Their later ups end nothing.
- If the base refuses a note-on, for example because a sound load left that note in its list, maqam ends the note and starts it once more.
- maqam adds no notes of its own. Six voices stay six. A trill is a bend.
- **Since version 3 (2026-11-24)** each note's bend is sent again 5 and 15 ms after its down, and the newest held note's bend goes last whenever a note ends or an older held note is bent. Versions 1 and 2 sent one bend, and the unit undid it for every note that got no free voice (a seventh note; any sound with a long release once six notes had been played; every note but the first in the mono and unison play modes), so those notes played 12-tone equal. In mono, legato and unison they also bent the wrong note.
- The drum is not affected: maqam is synth only, because the base's bend answers 0 on the drum.

## On the unit

Tried on 2026-11-25 on a unit with OS 1.7.3 and open-field 0.19 (base 37); the pack also starts on open-field 0.21 (base 39). The tests were run by remote control over USB: keys and knobs sent as MIDI, the unit's log, its USB audio, and a webcam on the screen. Nothing was judged by ear. The notes played a stock sound, with the tuning pack on 12 equal.

| Check | Result |
| --- | --- |
| The page | It stands in for the sequencer's screen and is drawn. The sequencer key switches maqam on and off |
| The knobs | Taken: ornament both, trill, slide, off; flavour; saba, bayati, rast |
| Rast on C, flavour 64, ornament off: E in poly | -50 cents each time: alone; ten in a row with a 3.6 s release; as a seventh note; on a stolen voice |
| The same in mono | -50 cents: after C; after tapping F; 60 ms staccato |
| The same in unison and in legato | -50 cents |
| One run of 88 notes, by the pack's own count | 1,163 bends, 192 of them sent again, 0 refused, 0 notes ended late |

So the fix of version 3 holds in every play mode.

Three recordings were made the same day, in [media/](../media): the four ornaments, flavour 0, 64 and 127, and rast, bayati and saba on C. They were checked by level, length and pitch, not by ear.

Not measured: the pitches of the other modes, the finer values, direction, the shape of the slide and the trill, and the pure modes. Not checked: maqam playing a pack's engine such as [oud](oud.md), and whether the four values come back with the tape after a restart.

## Limits

- **No jins switch.** The first design said "the lowest keys switch jins mid-taqsim". It is not built: each maqam has one fixed set of keys, and a modulation to another jins (rast's upper nahawand, for example) is played by pressing its keys (Bb) or by turning the blue knob. Taking the lowest keys for it would silence them as notes, and the data holds no sourced upper-jins sets.
- **MIDI out stays equal-tempered.** The base's bend moves only the unit's own voice. A MIDI instrument played from the unit hears plain 12-tone notes.
- **A bend is heard from the note's first instant when the note gets a free voice**: in the unit the note-on and the bend both only set the voice's pitch word, which is read once a block. **When it gets none, the first 5 to 20 ms are 12-tone equal** (at 240 to 60 beats a minute; the bend is sent again at the ticks), and then the pitch glides to its place at the sound's own portamento. A note let go sooner than that stays unbent while it fades. Only the base could close this gap.
- **The play mode matters** (the unit's envelope page: poly, mono, legato, unison). maqam is right in all four since version 3, with one loss: in unison the unit's own spread between its six voices is gone while maqam is on (a bend sets all six to one pitch).
- The bend reaches a pack's engine (gangsa, oud) as it does the stock engines: a level-9 engine is handed its pitch with glide and bend in it. This has not been tried on a unit: the tests played a stock sound.
- It is a sequencer, so it replaces the synth's own sequencers while chosen. You cannot run the arpeggio and maqam at once.
- The values are kept with the tape (`maqam_settings`), not with each synth sound.
- At the start maqam reads the tape's value once. If the tape holds one, it is used and kept from then on. If it holds none, the values live only in RAM until a tape is loaded or made, so that nothing is set over a tape's own value before it has been read.
- The sequencer list: pack sequencers come after the unit's seven in file-name order (kotekan 8, maqam 9 when both are installed). On the test unit kotekan and maqam were installed together, and both ran.
- The finer values are estimates (see The numbers).

## Files

| File | What |
| --- | --- |
| `maqam.pack` | The pack, version 3 |
| `source/maqam/maqam_core.h` | The portable logic: offsets, direction, blend, ornaments, pure modes, keys held, the calls to make |
| `source/maqam/maqam_tables.h` | The intonation tables: each maqam's keys and cents, the slides, the pure intervals |
| `source/maqam/maqam.cpp` | The pack: keys and ticks, the four knobs, the values kept with the tape, the page |
| `source/maqam/recipe.json` | The pack's name and version, and what it asks of the base |
| `source/maqam/maqam-page.svg.make` | The page's picture |
| `source/maqam/maqam_card.s`, `source/maqam/maqam_pictures.s` | Made by the build from the recipe: do not edit |

Comments in the source name other files of the tree it was written in (tests, the table generator and notes). Those are not in this repository. The comment at the top of `maqam.cpp` that nothing has run on a unit is older than the tests above.

How to build the pack is in the [README](../README.md#build).

Unofficial; not made, endorsed or supported by Teenage Engineering. MIT licence.
