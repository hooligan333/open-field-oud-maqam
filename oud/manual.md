# oud

A synth engine of plucked strings in courses: the oud and its relatives saz, qanun, kora, harp, bouzouki and lute. Each voice plays one, two or three strings. A held key rings for the time the **decay** value sets, and letting go stops the note like a damped string. It comes with eight sounds.

![oud's page with a double course: pluck 42, tone 64, decay 70, body 64, pick 64, width 64](pictures/oud-double-course.png)

A photo of the unit's screen: oud's page with a double course, its two strings 5.67 cents apart.

## Pick the engine

`shift` + `T1`

1. On a synth sound, hold `shift` and press `T1`.
2. Pick **oud**. The list is sorted by name, so it comes after **fm** (and after **gangsa** or **fold** if those packs are there).

The engine starts with its own values. It is a pack of open-field's level 9: it needs open-field 0.12 (base 30) or newer.

## Load one of the eight sounds

The pack carries eight sounds. They are in the sound list, in a folder **oud**.

1. After the first start with the pack, switch the unit off and on once more. The folder shows after the next start.
2. Open the folder and pick a sound.

The sounds are **oud**, **oud dark**, **saz**, **qanun**, **kora**, **bouzouki**, **harp** and **lute**. The table further down says what each is.

## Play

1. Play the keys. A held key rings for the time **decay** sets.
2. Let go: the note stops like a damped string. The engine's own decay ends every note anyway, so no note hangs.
3. A harder key is brighter. Loudness follows the unit's own velocity setting.

Up to six voices play at once.

> Pluck the same key again and again for the tremolo of the oud's pick.

## The page

`T1`

Press `T1` to show the page. The middle is an oud with its strings; the strings' number follows **course**.

![The same page with the sound qanun: a triple course, pluck 26, decay 85, body 60, pick 90, width 90](pictures/oud-qanun-triple-course.png)

A photo of the unit's screen: the page with the sound **qanun**, a triple course.

- Top left: **PLUCK**, a gauge with a needle, and its number.
- Left: **TONE**, its number large, and under it the time the highs last (**0.62 S**).
- Top right: **COURSE**, then **SINGLE**, **DOUBLE** or **TRIPLE**, the detune in cents, **COST 1/3** to **3/3** and one to three string marks.
- Right: **DECAY**, its number large, and under it the ring time (**1.68 S**).
- Bottom row: **BODY**, a drawing of the type, **PICK** and **WIDTH**.
- The red mark on the oud stands where the string is plucked: it moves with **PLUCK** and tilts with **PICK**.

The page shows the values as set. An LFO that moves a value does not move its number.

## The four knobs

- `blue`: **PLUCK**, where the string is plucked: at the bridge (thin, nasal) to the middle (round, hollow)
- `ochre`: **TONE**, how long the highs last
- `grey`: **COURSE**, how many strings a voice plays
- `orange`: **DECAY**, the ring time while the key is held, 0.15 s to 12 s

All run from 0 to 127. They start at 30, 64, 40 and 70.

## Choose the course

`grey`

1. Turn `grey`. Values 0 to 15 give one string, 16 to 71 a double course, 72 to 127 a triple course.
2. Inside each range the detune rises from 0 to 12 cents. The page shows it.

A double course has a chorus: its strings are detuned a few cents and plucked a few ms apart. A triple course is qanun-like.

> **PLUCK** and **COURSE** are taken when a note is plucked. Turn them while a note rings and the next pluck changes, not the ring. **TONE** and **DECAY** act on ringing notes too.

## With shift

hold `shift`, turn a knob

- `blue`: **BODY**, how much of the body's three resonances is mixed in. 0 is the bare strings.
- `ochre`: **TYPE**, the instrument: 0 oud, 1 saz, 2 qanun, 3 kora or harp
- `grey`: **PICK**, from a soft finger (0) to a hard plectrum (127). Harder is brighter.
- `orange`: **WIDTH**, the stereo spread of the course's strings. 0 is mono.

Start values: 64, 0, 64 and 64. **BODY**, **PICK** and **WIDTH** run from 0 to 127, **TYPE** from 0 to 7. **TYPE** and **PICK** are taken when a note is plucked; **BODY** and **WIDTH** act on ringing notes too.

> **WIDTH** does nothing on a single string, and the page dims it there. Types 4 to 7 play as kora.

## The eight sounds

| Sound | What it is |
| --- | --- |
| **oud** | The oud: a double course, plucked near the bridge. The engine's start values |
| **oud dark** | The same oud played softly with a finger towards the middle: round, dull, more body |
| **saz** | A bright steel triple course, hard pick near the bridge |
| **qanun** | A triple course, crisp and wide |
| **kora** | A single soft-thumbed string, warm, with a deep body |
| **bouzouki** | The brightest: a steel double course, hard pick right at the bridge |
| **harp** | A single plucked string, long and clean, little body |
| **lute** | A gentler double course on the oud's body, plucked further in |

**oud**, **oud dark** and **lute** are set an octave down.

## Slides and bends

With the unit's glide on, the pitch slides from the first frame of a note. Pitch bend moves a ringing note. The unit hands the engine its pitch already retuned, so glide, bend and other tunings come through.

> After a very fast swoop of two or three octaves the pitch can wobble for some 10 to 30 ms before it settles.

## With the tuning pack and maqam

The tuning pack's **maqam / rast** and **maqam / bayati** tunings change oud's keys too. Nothing is set in oud. A tuning is taken when a note starts, so a note already ringing keeps its pitch.

The pack maqam in the same repository bends each note as it is played. Both packs work alone. They have not been tried together on a unit.

## Limits

- If the base finds oud's renders too slow it switches the engine off, and oud is silent until the next start. With the unit's USB audio streaming, double and triple courses come close to that limit. The page then says **switched off**.
- A triple course (**saz**, **qanun**, **COURSE** 72 and up) runs its strings at half the unit's rate. From notes of about 784 Hz up it has less above 9 kHz.
- When the base cannot give the engine its memory, the page says **no room**.
- Up to six voices. No bridge buzz (jawari) and no sympathetic strings.
- At the top of the keyboard (C7 and up) the highs die faster than **TONE** says, unevenly from note to note. Notes under 22.9 Hz are held at 22.9 Hz.
- The body lifts the notes that sit on its resonances, so levels are uneven from note to note.
- The numbers of the instruments are estimates, not measurements of instruments.
