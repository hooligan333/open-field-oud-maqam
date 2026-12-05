# maqam

A sequencer for the synth that tunes as you play. It makes no patterns: while it is switched on, it takes every key and every MIDI note, plays it at the velocity you played, and bends it by a number of cents. The same keys then play a maqam's own pitches, quarter tones included. Notes struck hard can get a slide or a trill.

![maqam's page: rast on C, flavour 64, ornament both, with a qanun of twelve strings](pictures/maqam-rast.png)

A photo of the unit's screen: maqam's page with rast on C at flavour 64, ornament **BOTH**. E and B stand 50 cents low; on the way down B flat is played and B is not (**X**).

## Switch it on

1. If the tuning pack is installed, set it to **12 equal** first: maqam's bends add to it.
2. On the synth, open the list of sequencers and pick **maqam**. It stands at the end, after the unit's own.
3. Press the sequencer key. maqam's page stands in for the sequencer's screen, and maqam is switched on.
4. Play. Press the sequencer key again on the page to switch it off.

> maqam is for the synth only. The drum is not affected. While maqam is chosen it takes the place of the synth's own sequencers, so no arpeggio and maqam at once.

## The page

The page is a qanun with twelve strings, one for each key from C to B.

- Top left: the mode's name. Next to it, the tonic's letter, with a sharp or flat sign where it has one.
- Top: the flavour as a small ruler from **EQUAL** through **24-TONE** to **FINE**, with its number, and the ornament.
- On each string a lever that moves with the key's cents: down for a key played low. While a key is held it shows that note's bend as it is now, so a slide or a trill is seen moving. The lever stops at 75 cents.
- A dot on each key that is a degree of the maqam, the tonic's in ochre, and the keys' names under the strings.
- Above each degree, its cents in the ascending form. Below, the descending form's differences: other cents, or **X** where the key is not used on the way down.
- An arrow up or down for the last note's direction, shown while a key is held and for 2 s after the last key goes up.
- A help line: bends add to the tuning pack, and MIDI out stays equal.

The four knobs work only while the page shows. Their values stop at the ends and never wrap round.

## The four knobs

- `blue`: mode, the eleven maqam modes, then **pure 5** and **pure 7**
- `ochre`: tonic, C to B. Not used in the pure modes
- `grey`: flavour, 0 to 127. It starts at 64
- `orange`: ornament: off, slide, trill, both

The four values are kept with the tape, not with each sound.

## Choose a mode

`blue`

1. Turn `blue`. The page shows the mode's name and its keys.
2. Turn `ochre` to move the maqam to another tonic.

The modes are **rast**, **bayati**, **saba**, **hijaz**, **nahawand**, **kurd**, **ajam**, **sikah**, **huzam**, **suznak** and **hijazkar**. Each is written on C and moved to the tonic's key. Keys outside the maqam play their equal-tempered pitch.

**sikah** and **huzam** start on a half-flat note. The tonic knob names the key above that note: **sikah on E** plays E half-flat, F, G, A, B half-flat, C, D.

## The modes on C

| Mode | Keys on C | Bent keys at flavour 64 | Slide |
| --- | --- | --- | --- |
| **rast** | C D E F G A B; down Bb for B | E -50, B -50 | 50 |
| **bayati** | C D Eb F G Ab Bb | D -50 | 50 |
| **saba** | C D Eb E G Ab Bb | D -50 | 50 |
| **hijaz** | C Db E F G Ab Bb | none | 100 |
| **nahawand** | C D Eb F G Ab B; down Bb for B | none | 100 |
| **kurd** | C Db Eb F G Ab Bb | none | 100 |
| **ajam** | C D E F G A B; down Bb for B | none | 100 |
| **sikah** | on E: E F G A B C D | E -50, B -50 | 50 |
| **huzam** | on E: E F G Ab B C D | E -50 | 50 |
| **suznak** | C D E F G Ab B | E -50 | 50 |
| **hijazkar** | C Db E F G Ab B | none | 100 |

Cents are against 12-tone equal temperament. Where the two forms use different keys, as in rast, you press the other key yourself: B half-flat going up, B flat going down.

## Flavour

`grey`

1. Turn `grey`. At 0 every key is 12-tone equal, the same as no maqam at all.
2. At 64 (the start value) the 24-tone standard plays: half-flats at exactly -50 cents.
3. At 127 the finer values play. Values between are a straight blend.

> The finer values are estimates, not measurements. Treat flavour 127 as a start to adjust by ear.

## Direction

A note lower than the one before it takes the descending form, a higher note the ascending form. The same note again keeps its direction. It forgets after 2 s with no key held, and the next note then counts as ascending.

The two forms differ only in their finer values, so at flavour 64 direction is not heard in any maqam. Try 100 or 127.

## Ornaments

`orange`

1. Turn `orange` to **slide**, **trill** or **both**. The page shows it.
2. Strike a key harder than velocity 96. Softer notes stay plain.

- **slide**: the note starts below its pitch and rises to it in a straight line over 131 ms. It starts 50 cents below in maqamat with half-flats and 100 cents below in the others.
- **trill**: the note starts on the next key of the maqam above, drops to its own pitch, goes up once more, and rests on the note: 65.5 ms each step.
- **both**: the slide, then the trill, 328 ms in all.

Every ornament ends on the note's own pitch. Ornaments do not run in the pure modes.

> The unit's keyboard velocity must be on: press `shift` + `COM`, then `T1` for **sys**, then **keyboard**, **velocity**, and set it to **soft** or **hard**. With velocity off every key comes at one velocity, so every note gets the ornament or none does. An external MIDI keyboard with velocity works too.

## Pure modes

`blue`

1. Turn `blue` past the last maqam to **pure 5** or **pure 7**.
2. Hold a chord. Every held note is tuned in just intonation against the lowest held note.
3. Turn `grey` to blend from equal (0) to pure (127).

The lowest note stays equal-tempered, and a single note is not bent. When the lowest held note changes, the held notes are retuned, typically by 10 to 16 cents. In the pure modes the page's twelve strings stand for the intervals above the lowest held note, and the flavour ruler runs from **EQUAL** to **PURE**. **pure 7** has a pure 7/5 and 7/4. The tonic knob is not used.

## With the tuning pack

A bend is counted from the unit's own pitch, so maqam and the tuning pack add.

- Set the tuning pack to **12 equal** whenever you use maqam. Then maqam's cents are exactly what you hear.
- With the tuning pack on rast and maqam on rast, E comes out a quarter tone too low.

## What happens to notes

- A key's down plays one note, and its up ends that note.
- A key held across a change of mode, tonic or flavour keeps its pitch until you let it go. The pure modes are the exception.
- Switch the sequencer off, pick another one or leave the synth, and every note maqam left sounding ends.
- maqam adds no notes of its own: six voices stay six. A trill is a bend of the same note.
- The four play modes (poly, mono, legato, unison) all work.

## Limits

- No jins switch: each maqam has one fixed set of keys. Press its keys, or turn `blue`, to move to another jins.
- MIDI out stays equal-tempered.
- When a note gets no free voice, its first 5 to 20 ms are 12-tone equal, then the pitch glides to its place.
- In the unison play mode the unit's own spread between its six voices is gone while maqam is on.
- Not tried on a unit: maqam playing a pack's engine such as oud.
