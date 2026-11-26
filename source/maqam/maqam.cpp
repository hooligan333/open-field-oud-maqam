// maqam: an intonation layer for the synth, a sequencer of level 5 (docs/level-5.md of open-field 0.12, base.pack 30)
// with its four values kept with the tape through level 7 (docs/level-7.md). Names no address of the firmware and
// changes no place of it. Compiled for the PC as it is, with OP1F_HOST (host/pack_sim). Nothing here has run on a unit.
//
// What it does: chosen as the synth's sequencer and switched on, it takes every key and every MIDI note (all_midi),
// plays each with op1f_note_on at the velocity played, and at once bends it with op1f_note_bend by the offset the
// core (core/maqam_core.h) gives it: a maqam's degree by its direction and the flavour, or a pure interval above the
// lowest held note. The tick moves the ornaments (slide, trill) of notes struck harder than velocity 96. An up ends its
// note. A stop (switched off, another sequencer, the unit leaving the synth): the base ends every note left sounding;
// the core forgets every key held. A bend moves the unit's own note, so the tuning pack's table lies under it.
//
// Version 3 (2026-11-24, FIX-NOTES-2026-11-24.md): the unit may begin a note up to 3 ms late from its unbent pitch
// (a voice taken over; mono, legato and unison play) and write that over the bend sent with the note-on. So the tick
// sends each note's bend again 5 and 15 ms of tick time on (mq_again), and whenever a note ends or an older held note
// is bent, the newest held note's bend goes last (mq_newest_last), which is what a mono-style voice sounds.
//
// Threads. `key` comes on the key thread, the audio thread or a MIDI handler's; `tick` on the sequencer thread; `run`
// on the key thread, a MIDI handler's or the start's; `input` (turns) on the key thread; `shown` and `changed` on the
// display thread outside the frame function. The core is read and changed only inside an op1f_mask section, which
// calls no helper: it decides the calls, they are made after the unmask, and what they answered goes back in another
// short masked section. The four values reach `key` and `tick` as one word the frame function writes.
//
// Nothing is divided, nothing of a runtime is called, no float, no 64-bit number, no struct copy.

#include "build_r6e_card.h"
#include "maqam_core.h"

typedef unsigned int u32;
typedef unsigned char u8;

extern "C" const Op1fCard op1f_card_maqam OP1F_NAMED("op1f_card_maqam");
#define CARD (&op1f_card_maqam)

enum { SYNTH = 0, PLACE_OF_KEY = 53, ASK = 0, KNOBS = 4, TICK_FRESH_MS = 100 };
enum { FRAME_LEVEL_4 = 40, INPUT_LEVEL_4 = 40, TICK_LEVEL_5 = 32, KEY_LEVEL_5 = 32 };
enum { VERSION = 1, TEXT_ROOM = 160, PERIOD_FRAMES = 512, SAID_MOST = 16 };
enum { MODE_FIRST = 0, TONIC_FIRST = 0, FLAVOUR_FIRST = MQ_FLAVOUR_STANDARD, ORNAMENT_FIRST = MQ_ORN_OFF };
enum { LEFT = 16, RIGHT = 464, TOP = 12, RULER_Y = 66, RULER_X = 16, RULER_W = 200, KEYS_Y = 118, KEY_PITCH = 38, KEY_X = 18, HELP_Y = 212 };

static const char LOG_FILE[] = "op1f/maqam.cpp";
static const char KEPT[] = "maqam_settings";
static const unsigned BLUE = OP1F_COLOUR(0x3c, 0x60, 0x87);         // the knobs' colours: blue, ochre, grey, red
static const unsigned OCHRE = OP1F_COLOUR(0x8a, 0x65, 0x3c);
static const unsigned GREY = OP1F_COLOUR(0xa2, 0xa4, 0xa6);
static const unsigned RED = OP1F_COLOUR(0xe5, 0x28, 0x17);
static const unsigned LIGHT_GREY = OP1F_COLOUR(0xcd, 0xd0, 0xc2);
static const unsigned DARK_GREY = OP1F_COLOUR(0x37, 0x3d, 0x42);
static const unsigned MID_GREY = OP1F_COLOUR(0x6a, 0x6e, 0x72);
static const char NOTE_NAMES[12][3] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
static const char ORN_NAMES[4][6] = { "off", "slide", "trill", "both" };

// ---- the core, inside op1f_mask sections only
static MqCore core;
static u32 core_stops = 0xffffffffu;                                // the stops the core has seen; at the start none, so
                                                                    // the first key or tick resets it (ref = MQ_NONE)
static volatile u32 stops;                                          // run's, counted inside a masked section
static volatile u32 settings = (u32)FLAVOUR_FIRST << 16;            // the frame function's: mq_word(mode, tonic, flavour, ornament)

// ---- counts and what the page shows: single words
static volatile u32 keys_taken, notes_on, notes_off, bends, refused, retried, late_ends, resent, restarts, runs_on, runs_stop;
static volatile u32 ticks, tick_ms, tempo, clock_from, agains;      // tick's alone; agains: bends sent again (mq_again)
static volatile u32 last_note_word;                                 // key's: 1 + desc | note << 8, 0 before any
static volatile u32 turned[KNOBS];                                  // input's alone (the key thread)
static volatile u32 shown_how;                                      // shown's alone
static volatile u32 told;                                           // changed's: one bit for each `how`

static void bump(volatile u32* count) {
    u32 was = op1f_mask();
    *count = *count + 1u;
    op1f_unmask(was);
}
static void catch_up() {                                            // inside a masked section: a stop since, forget
    if (core_stops != stops) { mq_reset(&core); core_stops = stops; }
}

// After an OFF: a newer down of the same note (another thread's) begun between this OFF's decision and its call was
// silenced by it. Begin it again at its velocity and bend; if it ended meanwhile, end what was begun.
static void restart(u32 note, u32 seq, u32 stop_at) {
    u32 was = op1f_mask();
    int again = stops == stop_at && mq_overtaken(&core, note, seq);
    const MqNote* n = &core.n[note & 127u];
    u32 gen = n->gen, vel = n->vel, bseq = n->seq;
    int want = n->want;
    op1f_unmask(was);
    if (!again || !vel) return;
    int ok = op1f_note_on(CARD, note, vel, 0);                      // refused: the newer down's own on came after the OFF
    int bent = ok && op1f_note_bend(CARD, note, want);
    was = op1f_mask();
    const volatile MqNote* v = &core.n[note & 127u];               // read again: another thread may have changed it
    int late = stops != stop_at || v->gen != gen || v->state != (u8)MQ_LIVE;
    if (!late && bent) mq_verify(&core, note, bseq);
    else if (!late && ok) core.n[note].resend = 1;
    if (ok) { restarts = restarts + 1u; notes_on = notes_on + 1u; }
    op1f_unmask(was);
    if (late && ok) { op1f_note_off(CARD, note, 0); bump(&late_ends); }
}

// the calls the core decided, made after its section; their answers handed back
static void make(const MqCalls* c, u32 stop_at) {
    for (u32 i = 0; i < c->n; ++i) {
        const MqCall* x = &c->c[i];
        if (x->what == (u8)MQ_ON) {
            int ok = op1f_note_on(CARD, x->note, (unsigned)x->value, 0);
            if (!ok) {                                              // still in the base's list (a sound load?): end, again
                op1f_note_off(CARD, x->note, 0);
                ok = op1f_note_on(CARD, x->note, (unsigned)x->value, 0);
                bump(&retried);
            }
            u32 was = op1f_mask();
            int late = stops != stop_at;                            // a stop came meanwhile: the core forgot this note
            if (!late) mq_started(&core, x->note, x->seq, ok);
            if (ok) notes_on = notes_on + 1u; else refused = refused + 1u;
            op1f_unmask(was);
            if (late && ok) { op1f_note_off(CARD, x->note, 0); bump(&late_ends); }
        } else if (x->what == (u8)MQ_OFF) {
            if (op1f_note_off(CARD, x->note, 0)) bump(&notes_off);
            else bump(&refused);
            restart(x->note, x->seq, stop_at);
        } else {
            int ok = op1f_note_bend(CARD, x->note, x->value);
            u32 was = op1f_mask();
            if (stops == stop_at) mq_verify(&core, x->note, x->seq);
            if (ok) bends = bends + 1u; else refused = refused + 1u;
            op1f_unmask(was);
        }
    }
}

extern "C" int maqam_key(const Op1fKey* e) OP1F_NAMED("maqam_key");
extern "C" int maqam_key(const Op1fKey* e) {
    if (e->bytes < (u32)KEY_LEVEL_5 || e->host != (u32)SYNTH || e->from >= (u32)MQ_SOURCES) return 0;
    u32 down = e->what == (u32)OP1F_DOWN;
    if (!down && e->what != (u32)OP1F_UP) return 0;
    int place = e->key + PLACE_OF_KEY;                              // a MIDI note may lie anywhere: the core checks bounds
    MqSettings s = mq_settings(settings);
    u32 ms = op1f_ms();
    int ticking = ticks != 0 && ms - tick_ms < (u32)TICK_FRESH_MS;  // ornaments only while ticks come to end them
    MqCalls c;
    c.n = 0;
    u32 was = op1f_mask();
    catch_up();
    u32 stop_at = core_stops;
    int taken = mq_key(&core, &s, (int)down, e->from, place, e->note, e->velocity, ms, ticking, &c);
    mq_newest_last(&core, &c);                                      // version 3: a mono-style voice sounds the newest held note
    if (down && taken) { last_note_word = (1u + core.last_desc) | e->note << 8; keys_taken = keys_taken + 1u; }
    op1f_unmask(was);
    make(&c, stop_at);
    return taken;
}

extern "C" void maqam_tick(const Op1fTick* now) OP1F_NAMED("maqam_tick");
extern "C" void maqam_tick(const Op1fTick* now) {
    if (now->bytes < (u32)TICK_LEVEL_5 || now->host != (u32)SYNTH) return;
    ticks = ticks + 1u;
    tick_ms = op1f_ms();
    tempo = now->tempo;
    clock_from = now->clock;
    MqCalls c;
    c.n = 0;
    u32 was = op1f_mask();
    catch_up();
    u32 stop_at = core_stops;
    resent = resent + mq_tick(&core, now->us, &c);
    agains = agains + mq_again(&core, now->us, &c);                 // version 3: each new note's bend again, 5 and 15 ms on
    mq_newest_last(&core, &c);
    op1f_unmask(was);
    make(&c, stop_at);
}

extern "C" void maqam_run(unsigned host, unsigned how) OP1F_NAMED("maqam_run");
extern "C" void maqam_run(unsigned host, unsigned how) {
    if (host != (u32)SYNTH) return;
    u32 was = op1f_mask();
    if (how == (u32)OP1F_RUN_STOP) { stops = stops + 1u; runs_stop = runs_stop + 1u; }
    else runs_on = runs_on + 1u;
    op1f_unmask(was);
}

extern "C" void maqam_shown(unsigned where, unsigned how) OP1F_NAMED("maqam_shown");
extern "C" void maqam_shown(unsigned where, unsigned how) {
    if (where == (unsigned)SYNTH) shown_how = how;
}

extern "C" void maqam_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("maqam_changed");
extern "C" void maqam_changed(unsigned where, unsigned which, unsigned how) {
    if (where != (unsigned)OP1F_KEEP_TAPE || which != 0 || how > 31u) return;
    told = told | (1u << how);
}

// the four knobs, while the page is up: blue the mode, second the tonic, third the flavour, red the ornament
extern "C" int maqam_input(const Op1fInput* e) OP1F_NAMED("maqam_input");
extern "C" int maqam_input(const Op1fInput* e) {
    if (e->bytes < (u32)INPUT_LEVEL_4 || !e->mine || e->what != (u32)OP1F_TURN || e->key >= (u32)KNOBS) return 0;
    turned[e->key] = turned[e->key] + (u32)(e->turn >> 10);         // 1024 a step; more than 0 up
    return 1;
}

// ---- the frame function's: texts, the values, the keep, the page
static char* put(char* p, char* stop, const char* text) {
    while (*text && p < stop) *p++ = *text++;
    return p;
}
static char* put_number(char* p, char* stop, u32 v) {               // no division: powers of ten taken off
    static const u32 TENS[10] = { 1000000000u, 100000000u, 10000000u, 1000000u, 100000u, 10000u, 1000u, 100u, 10u, 1u };
    u32 started = 0;
    for (u32 i = 0; i < 10u; ++i) {
        u32 digit = 0;
        while (v >= TENS[i]) { v -= TENS[i]; ++digit; }
        if (digit || started || i == 9u) {
            if (p < stop) *p++ = (char)('0' + digit);
            started = 1;
        }
    }
    return p;
}
static char* put_signed(char* p, char* stop, int v) {
    if (v < 0) { if (p < stop) *p++ = '-'; return put_number(p, stop, (u32)-v); }
    if (v > 0 && p < stop) *p++ = '+';
    return put_number(p, stop, (u32)v);
}
static int text_width(const char* text, int scale) {                // as op1f_paint_text answers it
    int n = 0;
    while (text[n]) ++n;
    return n ? (6 * n - 1) * scale : 0;
}
static int same(const char* a, const char* b, u32 n) {
    for (u32 i = 0; i < n; ++i) if (a[i] != b[i]) return 0;
    return 1;
}

// The member's text: {"mode":"rast","tonic":0,"flavour":64,"ornament":0,"version":1}, members in any order.
// 1 with the four set, 0 when it is not this form.
struct Kept { int mode, tonic, flavour, ornament, version; };
static int read_kept(const char* t, Kept* k) {
    k->mode = k->tonic = k->flavour = k->ornament = k->version = -1;
    for (const char* p = t; *p; ++p) {
        if (*p != '"') continue;
        const char* name = p + 1;
        const char* q = name;
        while (*q && *q != '"') ++q;
        if (!*q) return 0;
        u32 len = (u32)(q - name);
        int* into = 0;
        int is_mode = len == 4u && same(name, "mode", 4);
        if (len == 5u && same(name, "tonic", 5)) into = &k->tonic;
        else if (len == 7u && same(name, "flavour", 7)) into = &k->flavour;
        else if (len == 8u && same(name, "ornament", 8)) into = &k->ornament;
        else if (len == 7u && same(name, "version", 7)) into = &k->version;
        p = q;
        if (!into && !is_mode) continue;
        ++q;
        while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') ++q;
        if (*q != ':') return 0;
        ++q;
        while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') ++q;
        if (is_mode) {
            if (*q != '"') return 0;
            const char* v = q + 1;
            const char* w = v;
            while (*w && *w != '"') ++w;
            if (!*w) return 0;
            u32 vl = (u32)(w - v);
            for (u32 m = 0; m < (u32)MQ_MODES; ++m) {
                u32 nl = 0;
                while (MQ_NAMES[m][nl]) ++nl;
                if (nl == vl && same(v, MQ_NAMES[m], vl)) k->mode = (int)m;
            }
            if (k->mode < 0) return 0;
            p = w;
            continue;
        }
        int n = 0, digits = 0;
        while (*q >= '0' && *q <= '9' && digits < 6) { n = n * 10 + (*q - '0'); ++q; ++digits; }
        if (!digits) return 0;
        *into = n;
        p = q - 1;
    }
    return k->version == VERSION && k->mode >= 0 && k->tonic >= 0 && k->tonic <= 11 && k->flavour >= 0 &&
           k->flavour <= MQ_FLAVOUR_MOST && k->ornament >= 0 && k->ornament < MQ_ORNAMENTS;
}

static struct {
    u32 started, stood, frames, said, mode, tonic, flavour, ornament, seen[KNOBS];
    u32 tape, load_waits, held, held_word, keep_off, said_counts, probed;
    char text[TEXT_ROOM];
} st;

static u32 word_now() { return mq_word(st.mode, st.tonic, st.flavour, st.ornament); }
static void set_first() { st.mode = MODE_FIRST; st.tonic = TONIC_FIRST; st.flavour = FLAVOUR_FIRST; st.ornament = ORNAMENT_FIRST; }

static void tape_loaded() {
    int got = op1f_value_get(CARD, OP1F_KEEP_TAPE, 0, KEPT, st.text, sizeof st.text);
    if (got == OP1F_NOT_NOW) return;                                // asked again at the next frame, nothing said
    st.load_waits = 0;
    st.tape = 1;
    st.held = 0;
    Kept k;
    if (got >= 0 && read_kept(st.text, &k)) {
        st.mode = (u32)k.mode; st.tonic = (u32)k.tonic; st.flavour = (u32)k.flavour; st.ornament = (u32)k.ornament;
        st.held = 1;
        st.held_word = word_now();
    } else {
        set_first();                                                // a tape with none of ours (new, or from before)
        if (got != OP1F_NO_FILE && st.said < (u32)SAID_MOST) {
            ++st.said;
            op1f_log(2, LOG_FILE, 2, "maqam: the tape's %s is not this form (answer %d): the values start again", KEPT, got);
        }
    }
}

// The start: a tape's value read once without a load told (L7 tells OP1F_KEPT_START for the sounds' slots only).
// Taken only as a value of this form; anything else waits for a load to be told, so that no value is set over a
// tape's own before it has been read. Not now: asked again at the next frame.
static void tape_at_start() {
    int got = op1f_value_get(CARD, OP1F_KEEP_TAPE, 0, KEPT, st.text, sizeof st.text);
    if (got == OP1F_NOT_NOW) return;
    st.probed = 1;
    Kept k;
    if (got < 0 || !read_kept(st.text, &k)) return;
    st.mode = (u32)k.mode; st.tonic = (u32)k.tonic; st.flavour = (u32)k.flavour; st.ornament = (u32)k.ornament;
    st.tape = 1;
    st.held = 1;
    st.held_word = word_now();
}

static void tape_keep() {
    if (!st.tape || st.load_waits || st.keep_off) return;
    if (st.held && st.held_word == word_now()) return;
    char* stop = st.text + TEXT_ROOM - 1;
    char* p = put(st.text, stop, "{\"mode\":\"");
    p = put(p, stop, MQ_NAMES[st.mode]);
    p = put(p, stop, "\",\"tonic\":");     p = put_number(p, stop, st.tonic);
    p = put(p, stop, ",\"flavour\":");     p = put_number(p, stop, st.flavour);
    p = put(p, stop, ",\"ornament\":");    p = put_number(p, stop, st.ornament);
    p = put(p, stop, ",\"version\":1}");
    *p = 0;
    int answer = op1f_value_set(CARD, OP1F_KEEP_TAPE, 0, KEPT, st.text);
    if (answer == OP1F_NOT_NOW) return;                             // a load not yet told: set at the next frame
    if (answer != 0) {
        st.keep_off = 1;
        op1f_log(2, LOG_FILE, 3, "maqam: the base does not keep %s with the tape (answer %d): the values are the pack's alone", KEPT, answer);
        return;
    }
    st.held = 1;
    st.held_word = word_now();
}

static u32 moved(u32 value, int steps, u32 most) {                  // clamped, never wrapped
    int v = (int)value + steps;
    return v < 0 ? 0u : v > (int)most ? most : (u32)v;
}

static void paint_right(void* canvas, int x, int y, const char* text, unsigned colour, int scale) {
    op1f_paint_text(canvas, x - text_width(text, scale), y, text, colour, scale);
}
static void paint_centre(void* canvas, int x, int y, const char* text, unsigned colour, int scale) {
    int w = text_width(text, scale);
    op1f_paint_text(canvas, x - (w >> 1), y, text, colour, scale);
}

static void paint_arrow(void* canvas, int x, int y, u32 desc, unsigned colour) {   // 24 tall at (x, y): up or down
    op1f_paint_line(canvas, x, y, x, y + 24, 3, colour);
    int tip = desc ? y + 24 : y, back = desc ? y + 14 : y + 10;
    op1f_paint_line(canvas, x, tip, x - 8, back, 3, colour);
    op1f_paint_line(canvas, x, tip, x + 8, back, 3, colour);
}

static void paint(void* canvas) {
    char* stop = st.text + TEXT_ROOM - 1;
    char* p;
    MqSettings s = mq_settings(word_now());
    int pure = mq_is_pure(s.mode);
    // the mode, large; the tonic; the direction of the last note
    op1f_paint_text(canvas, LEFT, TOP, MQ_NAMES[s.mode], BLUE, 5);
    if (!pure) {
        p = put(st.text, stop, "on ");
        p = put(p, stop, NOTE_NAMES[s.tonic]);
        if (MQ_CENTS[s.mode][0][0] != 0) p = put(p, stop, " half-flat");
        *p = 0;
        paint_right(canvas, 400, TOP + 4, st.text, OCHRE, 3);
    } else {
        paint_right(canvas, 400, TOP + 4, "above the lowest", OCHRE, 2);
    }
    u32 w = last_note_word;
    const volatile MqCore* c = &core;                               // single words, read as they stand
    int stale = core_stops != stops;                                // a stop the core has not taken yet: nothing is held
    int fresh = w && ((!stale && c->holding) || op1f_ms() - c->quiet_ms < (u32)MQ_MEMORY_MS);
    if (fresh) paint_arrow(canvas, 440, TOP + 2, (w & 0xffu) == 2u, BLUE);
    // the flavour: a small ruler from equal to fine, its standard (64) marked
    op1f_paint_text(canvas, RULER_X, RULER_Y - 14, "equal", GREY, 1);
    paint_right(canvas, RULER_X + RULER_W, RULER_Y - 14, pure ? "pure" : "fine", GREY, 1);
    if (!pure) paint_centre(canvas, RULER_X + (RULER_W >> 1), RULER_Y - 14, "24-tone", GREY, 1);
    op1f_paint_box(canvas, RULER_X, RULER_Y, RULER_W, 2, DARK_GREY);
    op1f_paint_box(canvas, RULER_X + (RULER_W >> 1), RULER_Y - 4, 1, 10, MID_GREY);
    int at = RULER_X + (int)((s.flavour * (u32)(RULER_W - 4) * 516u) >> 16);     // 516/65536 ~ 1/127
    op1f_paint_box(canvas, at, RULER_Y - 6, 4, 14, GREY);
    p = put(st.text, stop, "flavour "); p = put_number(p, stop, s.flavour); *p = 0;
    op1f_paint_text(canvas, RULER_X, RULER_Y + 12, st.text, GREY, 1);
    // the ornament
    p = put(st.text, stop, "ornament "); p = put(p, stop, ORN_NAMES[s.ornament]); *p = 0;
    paint_right(canvas, RIGHT, RULER_Y - 14, st.text, RED, 2);
    paint_right(canvas, RIGHT, RULER_Y + 6, pure ? "none in pure modes" : "on notes struck harder than 96", MID_GREY, 1);
    // twelve keys from C: degrees, offsets above (ascending); the descending form's differences below
    op1f_paint_box(canvas, LEFT, KEYS_Y - 30, RIGHT - LEFT, 1, DARK_GREY);
    for (u32 k = 0; k < 12u; ++k) {
        int x = KEY_X + (int)k * KEY_PITCH + (KEY_PITCH >> 1);
        u32 rel = mq_mod12((int)k - (int)s.tonic);
        int in_up, in_down, up = 0, dn = 0;
        if (pure) {
            in_up = 1; in_down = 1;
            up = dn = mq_pure_cents(s.mode, (int)k, s.flavour);     // the class k above the lowest note
        } else {
            in_up = (int)((mq_form(s.mode, 0) >> rel) & 1u);
            in_down = (int)((mq_form(s.mode, 1) >> rel) & 1u);
            up = mq_key_cents(s.mode, rel, 0, s.flavour);
            dn = mq_key_cents(s.mode, rel, 1, s.flavour);
        }
        if (in_up) {
            p = put_signed(st.text, stop, up); *p = 0;
            paint_centre(canvas, x, KEYS_Y - 20, st.text, up ? LIGHT_GREY : MID_GREY, 1);
            op1f_paint_box(canvas, x - 6, KEYS_Y - 6, 12, 12, !pure && rel == 0 ? OCHRE : BLUE);
        } else {
            op1f_paint_box(canvas, x - 2, KEYS_Y - 2, 4, 4, MID_GREY);
        }
        paint_centre(canvas, x, KEYS_Y + 12, pure ? "" : NOTE_NAMES[k], GREY, 1);
        if (!pure && (in_up != in_down || (in_down && dn != up))) {
            if (in_down) { p = put_signed(st.text, stop, dn); *p = 0; } else { p = put(st.text, stop, "x"); *p = 0; }
            paint_centre(canvas, x, KEYS_Y + 26, st.text, in_down ? BLUE : MID_GREY, 1);
        }
    }
    if (pure) {
        static const char CLASSES[12][3] = { "1", "m2", "M2", "m3", "M3", "4", "tt", "5", "m6", "M6", "m7", "M7" };
        for (u32 k = 0; k < 12u; ++k) paint_centre(canvas, KEY_X + (int)k * KEY_PITCH + (KEY_PITCH >> 1), KEYS_Y + 12, CLASSES[k], GREY, 1);
        op1f_paint_text(canvas, LEFT, KEYS_Y + 40, "held notes retune only when the lowest one changes", MID_GREY, 1);
    } else {
        op1f_paint_text(canvas, LEFT, KEYS_Y + 40, "above: up. below: down, where it differs (x: not in the way down)", MID_GREY, 1);
    }
    if (shown_how & (u32)OP1F_SHOWN_OFF) op1f_paint_text(canvas, LEFT, HELP_Y - 22, "switched off", BLUE, 2);
    op1f_paint_text(canvas, LEFT, HELP_Y, "bends add to the tuning pack: set it to 12 equal. midi out stays equal", MID_GREY, 1);
}

// ---- the page drawn: the pack's own picture maqam-page.svg (a qanun with mandal levers), dressed by its parts
// (analysis/screens/designs/maqam/final/DESIGN.md). Asked for once; its parts found once and the alternatives hidden
// before the page stands in. Without the picture or any part, the painted page above, unchanged.
static const char PAGE_PICTURE[] = "maqam-page.svg";
enum { P_MODE = 0, P_TONIC = 13, P_SHARP = 20, P_FLAT, P_HALF, P_FINE, P_PURE, P_MARK, P_ORN_ON, P_ORN_OFF, P_ORN_NONE,
       P_UP, P_DOWN, P_BEND, P_DEG = P_BEND + 12, P_TDOT = P_DEG + 12, P_NAMES_KEYS, P_NAMES_PURE, P_HELP_KEYS,
       P_HELP_PURE, P_ORN_NOTE, P_OFF, PARTS };
static_assert(PARTS == 62, "62 parts found by id");
enum { T_FLAVOUR = 0, T_ORN = 1, T_UP = 2, T_DN = 14, TEXTS = 26, TEXT_MOST = 8, LEVER_CLAMP = 75, TEXT_RETRIES = 8 };
static const char SINGLES[18][16] = { "mq_acc_sharp", "mq_acc_flat", "mq_acc_halfflat", "mq_flav_fine", "mq_flav_pure",
    "mq_flav_mark", "mq_orn_on", "mq_orn_off", "mq_orn_none", "mq_dir_up", "mq_dir_down",
    "mq_tonic_dot", "mq_names_keys", "mq_names_pure", "mq_help_keys", "mq_help_pure", "mq_orn_note", "mq_off" };
static const char LETTERS[8] = "CDEFGAB";

static struct {
    void* doc;                                                      // 0: the painted page
    void* part[PARTS];
    u8 on[PARTS];                                                   // as last shown (the drawing: every part shown)
    int at_e[PARTS], at_f[PARTS];                                   // as last moved, in 1024ths (0: the drawn place)
    u32 dressed, word, text_fails, said_text, retries, again;
    int rest_up[12], rest_dn[12];
    char text[TEXTS][TEXT_MOST];
    char name[24];
} pg;

static const char* part_name(u32 i) {                               // the id of part i, in pg.name
    char* stop = pg.name + sizeof pg.name - 1;
    char* p = pg.name;
    if (i < (u32)P_TONIC) { p = put(p, stop, "mq_mode_"); p = put_number(p, stop, i); }
    else if (i < (u32)P_SHARP) { p = put(p, stop, "mq_tonic_"); *p++ = LETTERS[i - P_TONIC]; }
    else if (i < (u32)P_BEND) p = put(p, stop, SINGLES[i - P_SHARP]);
    else if (i < (u32)P_DEG) { p = put(p, stop, "mq_bend_k"); p = put_number(p, stop, i - P_BEND); }
    else if (i < (u32)P_TDOT) { p = put(p, stop, "mq_deg_k"); p = put_number(p, stop, i - P_DEG); }
    else p = put(p, stop, SINGLES[11 + i - P_TDOT]);
    *p = 0;
    return pg.name;
}
static int start_shown(u32 i) {
    return i == (u32)P_FINE || i == (u32)P_MARK || (i >= (u32)P_BEND && i < (u32)P_DEG) || i == (u32)P_NAMES_KEYS ||
           i == (u32)P_HELP_KEYS || i == (u32)P_ORN_NOTE;
}

// once, at the first frame, before the page stands in: the document, its parts, the 45 alternatives hidden
static void picture_once() {
    void* d = op1f_picture(CARD, PAGE_PICTURE);                     // asked once; the answer kept, also 0
    if (!d) { op1f_log(2, LOG_FILE, 5, "maqam: no picture %s: the painted page", PAGE_PICTURE); return; }
    for (u32 i = 0; i < (u32)PARTS; ++i) {
        pg.part[i] = op1f_node(d, part_name(i));
        if (!pg.part[i]) { op1f_log(2, LOG_FILE, 5, "maqam: %s has no part %s: the painted page", PAGE_PICTURE, pg.name); return; }
    }
    for (u32 i = 0; i < (u32)PARTS; ++i) {
        pg.on[i] = (u8)start_shown(i);
        if (!pg.on[i]) op1f_show(pg.part[i], 0);
    }
    pg.doc = d;
}

static void show(u32 i, int on) {                                   // only when it changes
    u8 v = on ? 1u : 0u;
    if (pg.on[i] == v) return;
    pg.on[i] = v;
    op1f_show(pg.part[i], v);
}
static void move_to(u32 i, int e, int f) {                          // a translate, only when it changes
    if (pg.at_e[i] == e && pg.at_f[i] == f) return;
    pg.at_e[i] = e; pg.at_f[i] = f;
    int m[9] = { 1024, 0, 0, 0, 1024, 0, e, f, 1024 };
    op1f_move(pg.part[i], m);
}
static void text_to(u32 slot, const char* part, const char* text, int width) {   // only when it changes; first dress: all
    char* had = pg.text[slot];
    u32 n = 0;
    while (n < (u32)TEXT_MOST - 1u && text[n]) ++n;
    if (pg.dressed && same(had, text, n) && had[n] == 0) return;
    for (u32 i = 0; i < n; ++i) had[i] = text[i];
    had[n] = 0;
    if (!op1f_text_set(pg.doc, part, had, width, OP1F_CENTRE)) {      // refused: a byte no text has, so it is sent again
        pg.text_fails = pg.text_fails + 1u;
        had[0] = 1; had[1] = 0;
    }
}
static void text_col(u32 slot, const char* stem, u32 k, const char* text) {
    char* stop = pg.name + sizeof pg.name - 1;
    char* p = put(pg.name, stop, stem);
    p = put_number(p, stop, k); *p = 0;
    text_to(slot, pg.name, text, 36);
}

// the flavour mark's move: flavour x 122 px / 127, in 1024ths (124928/127 = 983 + 44893/65536, rounded); no division
static int mark_e(u32 flavour) { return (int)(flavour * 983u + ((flavour * 44893u + 32768u) >> 16)); }
// a lever's move: -cents / 6.25 px, clamped to 12 px (75 cents), in 1024ths (4096/25 = 167772/1024, rounded)
static int lever_f(int cents) {
    int v = cents < 0 ? -cents : cents;
    if (v > (int)LEVER_CLAMP) v = LEVER_CLAMP;
    int f = (v * 167772 + 512) >> 10;
    return cents < 0 ? f : -f;
}

static void dress_values(MqSettings s) {                            // on a change of the four values (first: all)
    int pure = mq_is_pure(s.mode);
    const char* nm = NOTE_NAMES[s.tonic];
    char* stop = st.text + TEXT_ROOM - 1;
    char* p;
    for (u32 m = 0; m < (u32)MQ_MODES; ++m) show(P_MODE + m, m == s.mode);
    for (u32 i = 0; i < 7u; ++i) show(P_TONIC + i, !pure && LETTERS[i] == nm[0]);
    show(P_SHARP, !pure && nm[1] == '#');
    show(P_FLAT, !pure && nm[1] == 'b');
    show(P_HALF, !pure && MQ_CENTS[pure ? 0 : s.mode][0][0] != 0);
    if (!pure) move_to(P_HALF, nm[1] == '#' ? 15360 : nm[1] == 'b' ? 11264 : 0, 0);
    show(P_FINE, !pure);
    show(P_PURE, pure);
    move_to(P_MARK, mark_e(s.flavour), 0);
    show(P_ORN_ON, !pure && s.ornament != 0u);
    show(P_ORN_OFF, !pure && s.ornament == 0u);
    show(P_ORN_NONE, pure);
    show(P_NAMES_KEYS, !pure); show(P_NAMES_PURE, pure);
    show(P_HELP_KEYS, !pure);  show(P_HELP_PURE, pure);
    show(P_ORN_NOTE, !pure);
    if (!pure) { show(P_TDOT, 1); move_to(P_TDOT, 38912 * (int)s.tonic, 0); }
    else move_to(P_TDOT, 0, 0);                                     // shown while a lowest note leads (every frame)
    p = put_number(st.text, stop, s.flavour); *p = 0;
    text_to(T_FLAVOUR, "mq_flavour", st.text, 40);
    text_to(T_ORN, "mq_orn", !pure && s.ornament ? ORN_NAMES[s.ornament] : "", 56);
    for (u32 k = 0; k < 12u; ++k) {
        u32 rel = mq_mod12((int)k - (int)s.tonic);
        int in_up, in_down, up, dn;
        if (pure) {
            in_up = 1; in_down = 1;
            up = dn = mq_pure_cents(s.mode, (int)k, s.flavour);
        } else {
            in_up = (int)((mq_form(s.mode, 0) >> rel) & 1u);
            in_down = (int)((mq_form(s.mode, 1) >> rel) & 1u);
            up = mq_key_cents(s.mode, rel, 0, s.flavour);
            dn = mq_key_cents(s.mode, rel, 1, s.flavour);
        }
        pg.rest_up[k] = up; pg.rest_dn[k] = dn;
        show(P_DEG + k, pure ? k != 0u : in_up && k != s.tonic);
        if (in_up) { p = put_signed(st.text, stop, up); *p = 0; } else st.text[0] = 0;
        text_col(T_UP + k, "mq_up_k", k, st.text);
        st.text[0] = 0;
        if (!pure && (in_up != in_down || (in_down && dn != up))) {
            if (in_down) { p = put_signed(st.text, stop, dn); *p = 0; } else { st.text[0] = 'x'; st.text[1] = 0; }
        }
        text_col(T_DN + k, "mq_dn_k", k, st.text);
    }
}

static void dress() {                                               // every frame while the picture is the page
    u32 word = word_now();
    MqSettings s = mq_settings(word);
    int pure = mq_is_pure(s.mode);
    if (!pg.dressed || word != pg.word || pg.again) {               // again: a text refused last pass is sent once more
        u32 fails = pg.text_fails;
        dress_values(s);
        pg.word = word;
        pg.dressed = 1;
        pg.again = 0;
        if (pg.text_fails != fails) {
            if (pg.retries < (u32)TEXT_RETRIES) { pg.retries = pg.retries + 1u; pg.again = 1; }
            else if (!pg.said_text) { pg.said_text = 1; op1f_log(2, LOG_FILE, 6, "maqam: %u text(s) of %s not set, %u retries", pg.text_fails, PAGE_PICTURE, pg.retries); }
        }
    }
    u32 w = last_note_word;
    const volatile MqCore* c = &core;                               // single words, read as they stand (as paint)
    int stale = core_stops != stops;                                // a stop the core has not taken yet (or the start,
                                                                    // before any key): nothing is held, no lowest note
    int fresh = w && ((!stale && c->holding) || op1f_ms() - c->quiet_ms < (u32)MQ_MEMORY_MS);
    int down = fresh && (w & 0xffu) == 2u;
    show(P_UP, fresh && (w & 0xffu) == 1u);
    show(P_DOWN, down);
    show(P_OFF, (shown_how & (u32)OP1F_SHOWN_OFF) != 0u);
    u32 ref = stale ? (u32)MQ_NONE : c->ref;
    if (pure) show(P_TDOT, ref < (u32)MQ_NONE);
    int cents[12];
    u8 held[12];
    for (u32 k = 0; k < 12u; ++k) { cents[k] = !pure && down ? pg.rest_dn[k] : pg.rest_up[k]; held[k] = 0; }
    u32 n = stale ? 0u : c->count, last = (w >> 8) & 127u;
    if (n > (u32)MQ_NOTES) n = MQ_NOTES;
    for (u32 i = 0; i < n; ++i) {                                   // a held note's bend now, in its column
        u32 note = c->list[i] & 127u;
        if (pure && ref >= (u32)MQ_NONE) break;                     // no lowest note: no lever follows a note
        u32 col = pure ? mq_mod12((int)note - (int)ref) : mq_mod12((int)note);
        if (held[col] == 2u) continue;                              // the last note played keeps its column
        cents[col] = c->n[note].want;
        held[col] = note == last ? 2u : 1u;
    }
    for (u32 k = 0; k < 12u; ++k) move_to(P_BEND + k, 0, lever_f(cents[k]));
}

extern "C" void maqam_frame(const Op1fFrame* now) OP1F_NAMED("maqam_frame");
extern "C" void maqam_frame(const Op1fFrame* now) {
    if (now->bytes < (u32)FRAME_LEVEL_4) return;
    if (!st.started) {
        st.started = 1;
        set_first();
        for (u32 k = 0; k < (u32)KNOBS; ++k) st.seen[k] = turned[k];
    }
    if (!st.stood) {                                                // once: the picture, or the base's blank page painted below
        picture_once();
        st.stood = op1f_page_stand_in(CARD, ASK, pg.doc) ? 1u : 0u;
        op1f_log(3, LOG_FILE, 1, st.stood ? "maqam: its page stands in for the sequencer's screen" : "maqam: the base did not take its page");
        if (!st.stood) st.stood = 2;                                // asked once only
    }
    u32 t = told;                                                   // changed runs on this thread, never inside this call
    told = 0;
    if (t & ((1u << OP1F_KEPT_LOADED) | (1u << OP1F_KEPT_MADE))) st.load_waits = 1;
    if (st.load_waits && !st.keep_off) tape_loaded();
    else if (!st.tape && !st.probed && !st.keep_off) tape_at_start();
    int steps[KNOBS];
    for (u32 k = 0; k < (u32)KNOBS; ++k) { u32 n = turned[k]; steps[k] = (int)(n - st.seen[k]); st.seen[k] = n; }
    st.mode = moved(st.mode, steps[0], MQ_MODES - 1);
    st.tonic = moved(st.tonic, steps[1], 11u);
    st.flavour = moved(st.flavour, steps[2], MQ_FLAVOUR_MOST);
    st.ornament = moved(st.ornament, steps[3], MQ_ORNAMENTS - 1);
    settings = word_now();                                          // one word: key and tick read the four at once
    tape_keep();
    if (pg.doc && st.stood == 1) dress();                           // the document is the pack's: dressed shown or not
    else if (now->page == CARD && now->canvas) paint(now->canvas);
    if (++st.frames >= (u32)PERIOD_FRAMES) {
        st.frames = 0;
        u32 sum = keys_taken + notes_on + notes_off + bends + refused + runs_on + runs_stop + retried + late_ends + restarts;
        if (sum != st.said_counts && st.said < (u32)SAID_MOST) {
            st.said_counts = sum;
            ++st.said;
            op1f_log(3, LOG_FILE, 4, "maqam: %u key(s) taken, notes %u on %u off, %u bend(s), %u refused, %u retried, %u restarted, %u ended late, %u resent, %u sent again; runs %u on %u stop; %u ticks; %s on %s, flavour %u, ornament %s",
                     keys_taken, notes_on, notes_off, bends, refused, retried, restarts, late_ends, resent, agains, runs_on, runs_stop, ticks,
                     MQ_NAMES[st.mode], NOTE_NAMES[st.tonic], st.flavour, ORN_NAMES[st.ornament]);
        }
    }
}
