// maqam core: the portable logic of the pack `maqam`, an intonation layer of level 5 (open-field 0.12, base.pack 30).
// It holds what is played and decides the calls the pack makes to the base's note helpers; it calls nothing itself.
// No division, no float, no 64-bit number, no library, no struct copy. Host tests: core/test/test.cpp.
//
// The calls a key or a tick decides go into an MqCalls list; the pack makes them after its masked section, then hands
// back what each answered (mq_started for an ON, mq_verify for a BEND). Every bend decided bumps the note's `seq`, so a
// bend made late by another thread (its decision older than the newest) is found and sent again at the next tick.
//
// Version 3 (2026-11-24, FIX-NOTES-2026-11-24.md). Two things the unit does, read in OS 1.7.3, that the first versions
// did not know:
//  - When a note gets no free voice (a seventh note, or six release tails; every note but the first in mono and unison
//    play; a detached note in legato) the unit begins it one or two blocks late (up to 3 ms) from the unbent pitch, and
//    writes that over the bend sent right after the note-on. So every note's bend is sent again twice, at the first
//    tick MQ_AGAIN_US and at the first MQ_AGAIN_DONE_US of tick time after the first tick that follows its down
//    (mq_again). Tick time, not op1f_ms: that clock moves once a frame (17 ms), too coarse to tell 3 ms.
//  - In mono, legato and unison play one voice sounds the note begun last among those held; a bend of ANY held note
//    moves that voice, and letting the sounding note go falls back to the one begun before it at its unbent pitch.
//    So whenever a list of calls holds an OFF, or a bend of a note that is not the newest held, the newest held
//    note's bend is sent last (mq_newest_last). In poly play that bend changes nothing.
#pragma once
#include "maqam_tables.h"

typedef unsigned int mq_u32;
typedef unsigned char mq_u8;
typedef signed short mq_s16;

enum { MQ_PURE5 = MQ_MAQAMAT, MQ_PURE7 = MQ_MAQAMAT + 1, MQ_MODES = MQ_MAQAMAT + 2 };
enum { MQ_ORN_OFF = 0, MQ_ORN_SLIDE = 1, MQ_ORN_TRILL = 2, MQ_ORN_BOTH = 3, MQ_ORNAMENTS = 4 };
enum { MQ_FLAVOUR_MOST = 127, MQ_FLAVOUR_STANDARD = 64, MQ_HARD = 96, MQ_MEMORY_MS = 2000, MQ_BEND_MOST = 4800 };
enum { MQ_SLIDE_SHIFT = 17, MQ_TRILL_SHIFT = 16, MQ_TRILL_PHASES = 3, MQ_US_MOST = 65536 };
enum { MQ_SOURCES = 2, MQ_PLACES = 128, MQ_NOTES = 128, MQ_NONE = 128, MQ_CALLS_MOST = 20, MQ_CALLS_OWN = 8 };
enum { MQ_AGAIN_US = 5000, MQ_AGAIN_DONE_US = 15000 };             // a note's bend again: once at, and the last at (tick time)
enum { MQ_AGAIN_ARMED = 1, MQ_AGAIN_COUNTING = 2, MQ_AGAIN_ONCE = 3 };   // MqNote.again: waits for a tick; counts; sent once
enum { MQ_ON = 1, MQ_OFF = 2, MQ_BEND = 3 };
enum { MQ_SILENT = 0, MQ_PENDING = 1, MQ_LIVE = 2, MQ_DEAD = 3 };     // a note: no key / note_on decided / answered 1 / 0

struct MqSettings { mq_u32 mode, tonic, flavour, ornament; };

// one word, so that a thread reads the four at once: mode | tonic << 8 | flavour << 16 | ornament << 24
static inline mq_u32 mq_word(mq_u32 mode, mq_u32 tonic, mq_u32 flavour, mq_u32 ornament) {
    return (mode & 0xffu) | (tonic & 0xffu) << 8 | (flavour & 0xffu) << 16 | (ornament & 0xffu) << 24;
}
static inline MqSettings mq_settings(mq_u32 w) {                    // clamped: a word out of range plays as near as can be
    MqSettings s;
    s.mode = w & 0xffu;            if (s.mode >= (mq_u32)MQ_MODES) s.mode = MQ_MODES - 1;
    s.tonic = (w >> 8) & 0xffu;    if (s.tonic > 11u) s.tonic = 11u;
    s.flavour = (w >> 16) & 0xffu; if (s.flavour > (mq_u32)MQ_FLAVOUR_MOST) s.flavour = MQ_FLAVOUR_MOST;
    s.ornament = (w >> 24) & 0xffu; if (s.ornament >= (mq_u32)MQ_ORNAMENTS) s.ornament = MQ_ORNAMENTS - 1;
    return s;
}
static inline int mq_is_pure(mq_u32 mode) { return mode >= (mq_u32)MQ_PURE5; }

static inline mq_u32 mq_mod12(int x) {                              // |x| < 400 here: a few steps, no division
    while (x < 0) x += 12;
    while (x >= 12) x -= 12;
    return (mq_u32)x;
}
static inline int mq_clamp_bend(int c) { return c < -MQ_BEND_MOST ? -MQ_BEND_MOST : c > MQ_BEND_MOST ? MQ_BEND_MOST : c; }

// flavour 0: 12-tone equal; 64: the 24-tone standard; 127: the finer value; a straight line between, rounded
static inline int mq_blend(int standard, int fine, mq_u32 flavour) {
    if (flavour > (mq_u32)MQ_FLAVOUR_MOST) flavour = MQ_FLAVOUR_MOST;
    if (flavour <= (mq_u32)MQ_FLAVOUR_STANDARD) return (standard * (int)flavour + 32) >> 6;
    return standard + (((fine - standard) * ((int)flavour - MQ_FLAVOUR_STANDARD) * 1040 + 32768) >> 16);   // 1040/65536 ~ 1/63
}

// the keys of a maqam's form (bit k: k keys above the tonic key); desc 0 ascending, 1 descending
static inline mq_u32 mq_form(mq_u32 mode, mq_u32 desc) { return mode < (mq_u32)MQ_MAQAMAT ? MQ_FORM[mode][desc ? 1 : 0] : 0u; }
static inline int mq_key_cents(mq_u32 mode, mq_u32 rel, mq_u32 desc, mq_u32 flavour) {
    if (mode >= (mq_u32)MQ_MAQAMAT || rel > 11u) return 0;
    return mq_blend(MQ_CENTS[mode][0][rel], MQ_CENTS[mode][desc ? 2 : 1][rel], flavour);
}
// a note's offset in a maqam mode (a key outside both forms: 0, as the tables hold it)
static inline int mq_offset(const MqSettings* s, mq_u32 note, mq_u32 desc) {
    return mq_key_cents(s->mode, mq_mod12((int)note - (int)s->tonic), desc, s->flavour);
}
// cents from a note (with its offset) up to the next key of the form (with its offset): the trill's neighbour
static inline int mq_neighbour(const MqSettings* s, mq_u32 note, mq_u32 desc) {
    mq_u32 rel = mq_mod12((int)note - (int)s->tonic), form = mq_form(s->mode, desc);
    for (mq_u32 k = 1; k <= 12u; ++k) {
        mq_u32 r = rel + k;
        if (r >= 12u) r -= 12u;
        if (form & (1u << r)) return (int)k * 100 + mq_key_cents(s->mode, r, desc, s->flavour) - mq_key_cents(s->mode, rel, desc, s->flavour);
    }
    return 100;
}
// a pure mode: the note `interval` semitones above the lowest held note; blended offset x flavour >> 7 (rounded)
static inline int mq_pure_cents(mq_u32 mode, int interval, mq_u32 flavour) {
    if (!mq_is_pure(mode)) return 0;
    if (flavour > (mq_u32)MQ_FLAVOUR_MOST) flavour = MQ_FLAVOUR_MOST;
    return (MQ_PURE[mode - MQ_PURE5][mq_mod12(interval)] * (int)flavour + 64) >> 7;
}
// an ornament's bend away from the note's own offset, `t` microseconds after its start; *done once it is over (0 then)
static inline int mq_orn_delta(mq_u32 kind, int slide, int neighbour, mq_u32 t, int* done) {
    *done = 0;
    if (kind & (mq_u32)MQ_ORN_SLIDE) {
        if (t < (1u << MQ_SLIDE_SHIFT)) return -slide + ((slide * (int)t) >> MQ_SLIDE_SHIFT);   // from -slide up to the note
        t -= 1u << MQ_SLIDE_SHIFT;
    }
    if (kind & (mq_u32)MQ_ORN_TRILL) {
        mq_u32 phase = t >> MQ_TRILL_SHIFT;                                 // up, back, up, then rests on the note
        if (phase < (mq_u32)MQ_TRILL_PHASES) return (phase & 1u) ? 0 : neighbour;
    }
    *done = 1;
    return 0;
}

// ---- what is played
struct MqNote {
    mq_u8 holders, state, resend, orn;     // keys holding it; MQ_SILENT.. ; send `want` again at the next tick; ornament
    mq_u8 vel, at, again, spare1;          // the velocity of its last down; its place in MqCore.list while held; its
                                           // bend is still to be sent again (mq_again): MQ_AGAIN_.., 0 not
    mq_s16 target, want, slide, neigh;     // its own offset; the bend it should have now; the ornament's two sizes
    mq_u32 t, seq, gen;                    // ornament time (us); bends decided; downs and ends of it
    mq_u32 age, order;                     // tick time (us) `again` has counted; its down's number
};
struct MqCore {
    MqNote n[MQ_NOTES];
    mq_u8 held[MQ_SOURCES][MQ_PLACES];     // for each key held, by where it came from and its place: its note + 1
    mq_u8 list[MQ_NOTES];                  // the notes some key holds (holders > 0), in no order: the loops walk only these
    mq_u32 count;                          // how many are in `list`
    mq_u32 holding, have_prev, prev, last_desc, quiet_ms, ref, ornamenting;
    mq_u32 orders;                         // downs counted: the newest held note is the one with the latest
};
struct MqCall { mq_u8 what, note; mq_s16 value; mq_u32 seq; };     // ON: value = velocity, seq = gen; BEND: seq = the note's seq
struct MqCalls { mq_u32 n; MqCall c[MQ_CALLS_MOST]; };

static inline void mq_reset(MqCore* m) {                            // no struct copy, no memset
    for (mq_u32 i = 0; i < (mq_u32)MQ_NOTES; ++i) {
        MqNote* x = &m->n[i];
        x->holders = 0; x->state = MQ_SILENT; x->resend = 0; x->orn = 0; x->vel = 0; x->at = 0; x->again = x->spare1 = 0;
        m->list[i] = 0;
        x->target = 0; x->want = 0; x->slide = 0; x->neigh = 0; x->t = 0; x->age = 0; x->order = 0;
        x->gen = x->gen + 1u;                                       // seq and gen keep counting: a late answer stays stale
    }
    for (mq_u32 s = 0; s < (mq_u32)MQ_SOURCES; ++s)
        for (mq_u32 p = 0; p < (mq_u32)MQ_PLACES; ++p) m->held[s][p] = 0;
    m->count = 0;
    m->holding = 0; m->have_prev = 0; m->prev = 0; m->last_desc = 0; m->quiet_ms = 0; m->ref = MQ_NONE; m->ornamenting = 0;
    m->orders = 0;
}
static inline void mq_calls_clear(MqCalls* c) { c->n = 0; }
static inline int mq_call(MqCalls* c, mq_u32 what, mq_u32 note, int value, mq_u32 seq, mq_u32 room) {
    if (c->n >= room) return 0;
    MqCall* x = &c->c[c->n++];
    x->what = (mq_u8)what; x->note = (mq_u8)note; x->value = (mq_s16)value; x->seq = seq;
    return 1;
}
static inline void mq_orn_end(MqCore* m, MqNote* x) {
    if (x->orn) { x->orn = 0; if (m->ornamenting) --m->ornamenting; }
}
// a bend decided: for a live note a call (or, with no room, a resend at the next tick); for a pending one the key that
// starts it sends `want` and its verify sees the newer seq
static inline void mq_decide(MqCore* m, MqCalls* c, mq_u32 note, int value, mq_u32 room) {
    MqNote* x = &m->n[note];
    x->want = (mq_s16)mq_clamp_bend(value);
    ++x->seq;
    if (x->state != MQ_LIVE) return;
    if (mq_call(c, MQ_BEND, note, x->want, x->seq, room)) x->resend = 0;
    else x->resend = 1;
}
// the list of held notes: a note joins when its first key goes down and leaves when its last goes up
static inline void mq_list_add(MqCore* m, mq_u32 note) {
    if (m->count >= (mq_u32)MQ_NOTES) return;
    m->n[note].at = (mq_u8)m->count;
    m->list[m->count++] = (mq_u8)note;
}
static inline void mq_list_remove(MqCore* m, mq_u32 note) {
    mq_u32 at = m->n[note].at;
    if (!m->count || at >= m->count || m->list[at] != (mq_u8)note) return;
    mq_u32 last = m->list[--m->count];
    m->list[at] = (mq_u8)last;
    m->n[last].at = (mq_u8)at;
}
static inline mq_u32 mq_lowest(const MqCore* m) {
    mq_u32 low = MQ_NONE;
    for (mq_u32 k = 0; k < m->count; ++k) {
        mq_u32 i = m->list[k];
        if (i < low && m->n[i].holders && (m->n[i].state == MQ_PENDING || m->n[i].state == MQ_LIVE)) low = i;
    }
    return low;
}
// the note begun last among those held (pending or live): the one a mono, legato or unison voice sounds. MQ_NONE: none
static inline mq_u32 mq_newest(const MqCore* m) {
    mq_u32 best = MQ_NONE, at = 0;
    for (mq_u32 k = 0; k < m->count; ++k) {
        mq_u32 i = m->list[k];
        const MqNote* x = &m->n[i];
        if (!x->holders || (x->state != MQ_PENDING && x->state != MQ_LIVE)) continue;
        if (best == (mq_u32)MQ_NONE || (int)(x->order - at) > 0) { best = i; at = x->order; }
    }
    return best;
}
// a pure mode: every held note against the reference, except `skip`
static inline void mq_retune(MqCore* m, const MqSettings* s, MqCalls* c, mq_u32 skip) {
    if (m->ref >= (mq_u32)MQ_NONE) return;
    for (mq_u32 k = 0; k < m->count; ++k) {
        mq_u32 i = m->list[k];
        MqNote* x = &m->n[i];
        if (i == skip || !x->holders || (x->state != MQ_PENDING && x->state != MQ_LIVE)) continue;
        int t = mq_clamp_bend(mq_pure_cents(s->mode, (int)i - (int)m->ref, s->flavour));
        mq_orn_end(m, x);
        if (t == x->target && t == x->want) continue;
        x->target = (mq_s16)t;
        mq_decide(m, c, i, t, MQ_CALLS_MOST - MQ_CALLS_OWN);
    }
}
static inline void mq_release(MqCore* m, const MqSettings* s, mq_u32 from, mq_u32 place, mq_u32 now_ms, MqCalls* c) {
    mq_u32 note = (mq_u32)m->held[from][place] - 1u;
    m->held[from][place] = 0;
    if (m->holding && !--m->holding) m->quiet_ms = now_ms;
    MqNote* x = &m->n[note];
    if (!x->holders || --x->holders) return;                        // another key still holds it
    mq_list_remove(m, note);
    if (x->state == MQ_PENDING || x->state == MQ_LIVE) mq_call(c, MQ_OFF, note, 0, x->gen, MQ_CALLS_MOST);
    x->state = MQ_SILENT; x->resend = 0;
    ++x->gen;
    mq_orn_end(m, x);
    if (mq_is_pure(s->mode) && note == m->ref) {                    // the lowest note went: the next lowest leads
        m->ref = mq_lowest(m);
        mq_retune(m, s, c, MQ_NONE);
    }
    mq_u32 nw = mq_newest(m);                                       // a mono-style voice may fall back to it now, unbent:
    if (nw < (mq_u32)MQ_NONE) m->n[nw].again = MQ_AGAIN_ARMED;      // its bend again (mq_newest_last at once, mq_again after)
}

// a key's down (keyboard: from 0, place = key + 53; MIDI: from 1). Answers 1 when taken (calls decided), 0 when it is
// not one to take (out of bounds).
static inline int mq_down(MqCore* m, const MqSettings* s, mq_u32 from, int place, mq_u32 note, mq_u32 velocity,
                          mq_u32 now_ms, int ticking, MqCalls* c) {
    if (from >= (mq_u32)MQ_SOURCES || place < 0 || place >= MQ_PLACES || note >= (mq_u32)MQ_NOTES || !velocity || velocity > 127u) return 0;
    if (m->held[from][place]) mq_release(m, s, from, (mq_u32)place, now_ms, c);   // a down with no up between
    if (!m->holding && m->have_prev && now_ms - m->quiet_ms >= (mq_u32)MQ_MEMORY_MS) m->have_prev = 0;
    mq_u32 desc = m->have_prev ? (note < m->prev ? 1u : note > m->prev ? 0u : m->last_desc) : 0u;
    m->have_prev = 1; m->prev = note; m->last_desc = desc;
    MqNote* x = &m->n[note];
    if (x->holders && (x->state == MQ_PENDING || x->state == MQ_LIVE)) mq_call(c, MQ_OFF, note, 0, x->gen, MQ_CALLS_MOST);
    if (!x->holders) mq_list_add(m, note);
    if (x->holders < 255u) ++x->holders;
    x->vel = (mq_u8)velocity;
    m->held[from][place] = (mq_u8)(note + 1u);
    ++m->holding;
    ++x->gen;
    x->state = MQ_PENDING; x->resend = 0;
    x->order = ++m->orders; x->again = MQ_AGAIN_ARMED;              // the newest held note; its bend is sent again (mq_again)
    mq_orn_end(m, x);
    int target;
    if (mq_is_pure(s->mode)) {
        mq_u32 low = mq_lowest(m);
        if (low != m->ref) { m->ref = low; mq_retune(m, s, c, note); }
        target = mq_pure_cents(s->mode, (int)note - (int)m->ref, s->flavour);
    } else {
        m->ref = MQ_NONE;                                           // a pure mode chosen later starts from its own reference
        target = mq_offset(s, note, desc);
    }
    x->target = (mq_s16)mq_clamp_bend(target);
    int want = x->target;
    if (!mq_is_pure(s->mode) && s->ornament && velocity > (mq_u32)MQ_HARD && ticking) {
        x->orn = (mq_u8)s->ornament; x->t = 0;
        x->slide = MQ_SLIDE[s->mode];
        x->neigh = (mq_s16)mq_neighbour(s, note, desc);
        ++m->ornamenting;
        int done;
        want = x->target + mq_orn_delta(x->orn, x->slide, x->neigh, 0, &done);
    }
    x->want = (mq_s16)mq_clamp_bend(want);
    ++x->seq;
    mq_call(c, MQ_ON, note, (int)velocity, x->gen, MQ_CALLS_MOST);
    mq_call(c, MQ_BEND, note, x->want, x->seq, MQ_CALLS_MOST);
    return 1;
}
// a key's up: 1 (an up comes only for a taken down; one with no down held is answered and ignored)
static inline int mq_up(MqCore* m, const MqSettings* s, mq_u32 from, int place, mq_u32 now_ms, MqCalls* c) {
    if (from >= (mq_u32)MQ_SOURCES || place < 0 || place >= MQ_PLACES) return 0;
    if (m->held[from][place]) mq_release(m, s, from, (mq_u32)place, now_ms, c);
    return 1;
}
// a pulse, `us` microseconds after the one before: the ornaments move, and bends to send again are sent. Answers how
// many notes had a bend to send again.
static inline mq_u32 mq_tick(MqCore* m, mq_u32 us, MqCalls* c) {
    if (us > (mq_u32)MQ_US_MOST) us = MQ_US_MOST;
    mq_u32 resends = 0;
    for (mq_u32 k = 0; k < m->count; ++k) {
        mq_u32 i = m->list[k];
        MqNote* x = &m->n[i];
        if (x->state != MQ_LIVE) continue;
        resends += x->resend;
        if (x->orn) {
            x->t += us;
            int done, v = x->target + mq_orn_delta(x->orn, x->slide, x->neigh, x->t, &done);
            if (done) { mq_orn_end(m, x); v = x->target; }
            v = mq_clamp_bend(v);
            if (v != x->want || x->resend) mq_decide(m, c, i, v, MQ_CALLS_MOST);
        } else if (x->resend) {
            mq_decide(m, c, i, x->want, MQ_CALLS_MOST);
        }
    }
    return resends;
}
// no ticks coming (a sound loads, or they stopped): every ornament ends at once on its note's own offset, and bends to
// send again are sent, so that no note stays bent away from its pitch while a key is played
static inline void mq_settle(MqCore* m, MqCalls* c, mq_u32 room) {
    for (mq_u32 k = 0; k < m->count; ++k) {
        mq_u32 i = m->list[k];
        MqNote* x = &m->n[i];
        if (x->orn) { mq_orn_end(m, x); mq_decide(m, c, i, x->target, room); }
        else if (x->resend && x->state == MQ_LIVE) mq_decide(m, c, i, x->want, room);
    }
}
// a key event as the pack hands it: with no ticks coming, what is ornamenting settles first
static inline int mq_key(MqCore* m, const MqSettings* s, int down, mq_u32 from, int place, mq_u32 note, mq_u32 velocity,
                         mq_u32 now_ms, int ticking, MqCalls* c) {
    if (!ticking) mq_settle(m, c, MQ_CALLS_MOST - MQ_CALLS_OWN);
    return down ? mq_down(m, s, from, place, note, velocity, now_ms, ticking, c) : mq_up(m, s, from, place, now_ms, c);
}
// after an OFF was made: 1 when a newer down of that note, on another thread, was begun and answered between this OFF's
// decision and its call, so that the OFF silenced it; the pack then begins it again (velocity `vel`, bend `want`)
static inline int mq_overtaken(const MqCore* m, mq_u32 note, mq_u32 seq) {
    if (note >= (mq_u32)MQ_NOTES) return 0;
    const MqNote* x = &m->n[note];
    return x->holders && x->state == MQ_LIVE && x->gen != seq + 1u;
}
// what an ON answered: a pending note becomes live, or dead when refused (its up then ends nothing)
static inline void mq_started(MqCore* m, mq_u32 note, mq_u32 gen, int ok) {
    if (note >= (mq_u32)MQ_NOTES) return;
    MqNote* x = &m->n[note];
    if (x->gen == gen && x->state == MQ_PENDING) x->state = ok ? MQ_LIVE : MQ_DEAD;
}
// after a BEND was made: a newer decision since, made before or after this one's call, may have been overtaken
static inline void mq_verify(MqCore* m, mq_u32 note, mq_u32 seq) {
    if (note >= (mq_u32)MQ_NOTES) return;
    MqNote* x = &m->n[note];
    if (x->seq != seq && (x->state == MQ_PENDING || x->state == MQ_LIVE)) x->resend = 1;
}

// ---- version 3: the bend again, and the newest held note's bend last (the header says why)
static inline int mq_calls_bend(const MqCalls* c, mq_u32 note) {     // a bend of this note is already in the list
    for (mq_u32 i = 0; i < c->n; ++i) if (c->c[i].what == (mq_u8)MQ_BEND && c->c[i].note == (mq_u8)note) return 1;
    return 0;
}
// At a tick of `us` microseconds, after mq_tick (so an ornament's value of this tick is the one sent): every held,
// live note whose bend is still to be sent again. The first tick after its down (or after a fall back to it) only
// starts its count, since that tick may come at once; from then the ticks' time adds up, and `want` is sent once more
// at MQ_AGAIN_US and a last time at MQ_AGAIN_DONE_US. Answers how many bends it decided.
static inline mq_u32 mq_again(MqCore* m, mq_u32 us, MqCalls* c) {
    if (us > (mq_u32)MQ_US_MOST) us = MQ_US_MOST;
    mq_u32 sent = 0;
    for (mq_u32 k = 0; k < m->count; ++k) {
        mq_u32 i = m->list[k];
        MqNote* x = &m->n[i];
        if (!x->again || x->state != MQ_LIVE) continue;
        if (x->again == (mq_u8)MQ_AGAIN_ARMED) { x->again = MQ_AGAIN_COUNTING; x->age = 0; continue; }
        x->age += us;
        if (x->age < (mq_u32)MQ_AGAIN_US) continue;
        if (x->again == (mq_u8)MQ_AGAIN_ONCE && x->age < (mq_u32)MQ_AGAIN_DONE_US) continue;
        x->again = x->age >= (mq_u32)MQ_AGAIN_DONE_US ? 0 : MQ_AGAIN_ONCE;
        if (!mq_calls_bend(c, i)) mq_decide(m, c, i, x->want, MQ_CALLS_MOST);   // no room: `resend`, at the next tick
        ++sent;
    }
    return sent;
}
// After the calls of a key or a tick were decided: when the list holds an OFF, or its last word on pitch is a bend of
// a note that is not the newest held one, the newest held note's bend goes last. A pending newest note needs none: the
// key that begins it sends its bend behind its note-on. Answers 1 when a bend was decided.
static inline int mq_newest_last(MqCore* m, MqCalls* c) {
    mq_u32 nw = mq_newest(m);
    if (nw >= (mq_u32)MQ_NONE) return 0;
    int need = 0;
    for (mq_u32 i = 0; i < c->n; ++i) {
        const MqCall* x = &c->c[i];
        if (x->what == (mq_u8)MQ_OFF) need = 1;
        else need = x->note != (mq_u8)nw;                           // a BEND, or the ON its BEND follows
    }
    if (!need) return 0;
    mq_decide(m, c, nw, m->n[nw].want, MQ_CALLS_MOST);
    return 1;
}
