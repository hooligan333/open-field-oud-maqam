// oud: a synth engine of level 9 (docs/level-9.md of open-field 0.12, base.pack 30): plucked strings in courses (oud,
// saz, qanun, kora), each voice one to three Karplus-Strong strings with a body (core/oud_core.h), stereo. Names no
// address of the firmware and changes no place of it. Compiled for the PC as it is, with OP1F_HOST (host/pack_sim).

#include "build_r6e_card.h"
#include "oud_core.h"

typedef unsigned int u32;

extern "C" const Op1fCard op1f_card_oud OP1F_NAMED("op1f_card_oud");

enum { VALUES = 8, ASK = 0, FRAME_LEVEL_4 = 40, BLOCK_LEVEL_9 = 52, VOICE_BYTES = 75860 };
// the values in the recipe's order (build.sh checks the recipe against OudValues; pack_sim checks this mapping)
enum { PLUCK = 0, TONE = 1, COURSE = 2, DECAY = 3, BODY = 4, TYPE = 5, PICK = 6, WIDTH = 7 };
static_assert((int)OUD_BEGINS == (int)OP1F_VOICE_BEGINS && (int)OUD_ENDS == (int)OP1F_VOICE_ENDS && (int)OUD_FRESH == (int)OP1F_VOICE_FRESH,
              "the core's events are the base's");
static_assert(sizeof(OudVoice) == (unsigned)VOICE_BYTES, "voice_bytes in recipe.json is sizeof(OudVoice)");
static_assert(sizeof(OudValues) == 4u * VALUES, "eight values");

// Audio thread: no call out, no division, no float; all 256 words of out written (by the core).
extern "C" void oud_engine_render(const Op1fVoiceBlock* now) OP1F_NAMED("oud_engine_render");
extern "C" OUD_RENDER_OPT void oud_engine_render(const Op1fVoiceBlock* now) {
    int* out = now->out;
    OudVoice* v = (OudVoice*)now->state;
    if (now->bytes < (u32)BLOCK_LEVEL_9 || v == 0) {
        for (u32 k = 0; k < 2u * (u32)OUD_FRAMES; ++k) out[k] = 0;
        return;
    }
    const int* x = now->values;
    OudValues p = { x[PLUCK], x[TONE], x[COURSE], x[DECAY], x[BODY], x[TYPE], x[PICK], x[WIDTH] };
    if (v->seed == 0) oud_seed(v, now->voice + 1u);   // memory cleared by the base with no reset yet: the voice's own noise
    oud_render(v, &p, now->step, (u32)now->velocity, now->events, out);
}

// Display thread, the frame after a voice was handed over, before its next render.
extern "C" void oud_engine_reset(unsigned slot, unsigned voice, void* state) OP1F_NAMED("oud_engine_reset");
extern "C" void oud_engine_reset(unsigned slot, unsigned voice, void* state) {
    (void)slot;
    if (state == 0) return;
    oud_reset((OudVoice*)state);
    oud_seed((OudVoice*)state, voice + 1u);
}

// ---------------------------------------------------------------- the page
// Values as set (level 8's op1f_param_get). It reads the core's tables, never a voice.

static const unsigned COLOURS[4] = {OP1F_COLOUR(0x3c, 0x60, 0x87), OP1F_COLOUR(0x8a, 0x65, 0x3c), OP1F_COLOUR(0xa2, 0xa4, 0xa6), OP1F_COLOUR(0xe5, 0x28, 0x17)};
static const unsigned NAME_GREY = OP1F_COLOUR(0xa2, 0xa4, 0xa6);
static const unsigned DARK_GREY = OP1F_COLOUR(0x37, 0x3d, 0x42);
static const unsigned MAIN_LINE = OP1F_COLOUR(0xe0, 0xe0, 0xe0);
static const int MIDDLES[4] = {60, 180, 300, 420};
static const char NAMES[VALUES][7] = {"pluck", "tone", "course", "decay", "body", "type", "pick", "width"};
static const char COURSES[3][7] = {"single", "double", "triple"};
enum { TOP_Y = 18, TOP_SCALE = 3, TOP_NAME_Y = 46, RULE1_Y = 62, LOW_Y = 72, LOW_SCALE = 2, LOW_NAME_Y = 90, RULE2_Y = 104,
       RULE_X = 16, RULE_WIDE = 448, CAPTION_Y = 112, OFF_Y = 124,
       BRIDGE_X = 40, NUT_X = 436, POST_W = 4, POST_Y = 136, POST_H = 60, STRING_X = 44, STRING_W = 392, STRING_Y = 166,
       STRING_GAP = 14, MARK_W = 3, MARK_H = 9, TICK_Y = 200, LABEL_Y = 206 };

static volatile u32 shown_where, shown_how;           // single words, written by shown, read by the frame function
static struct { u32 stood, refusal_said; } page;

extern "C" void oud_shown(unsigned where, unsigned how) OP1F_NAMED("oud_shown");
extern "C" void oud_shown(unsigned where, unsigned how) {
    shown_where = where;
    shown_how = how;
}

static u32 put_number(char* out, u32 u) {             // by subtraction: nothing is divided
    char digits[12];
    u32 d = 0, at = 0;
    do {
        u32 tens = 0;
        while (u >= 10u) { u -= 10u; ++tens; }
        digits[d++] = (char)('0' + u);
        u = tens;
    } while (u && d < 11u);
    while (d) out[at++] = digits[--d];
    out[at] = 0;
    return at;
}

static u32 put_text(char* out, const char* t) {
    u32 at = 0;
    while (t[at]) { out[at] = t[at]; ++at; }
    out[at] = 0;
    return at;
}

static u32 put_hundredths(char* out, u32 c) {         // c / 100 with two decimals
    u32 whole = 0;
    while (c >= 100u) { c -= 100u; ++whole; }
    u32 at = put_number(out, whole);
    out[at++] = '.';
    u32 tens = 0;
    while (c >= 10u) { c -= 10u; ++tens; }
    out[at++] = (char)('0' + tens);
    out[at++] = (char)('0' + c);
    out[at] = 0;
    return at;
}

static u32 quotient(u32 n, u32 d) {                   // n / d, bit by bit (the module links no runtime)
    u32 q = 0, r = 0;
    for (int b = 31; b >= 0; --b) {
        r = (r << 1) | ((n >> b) & 1u);
        if (r >= d) { r -= d; q |= 1u << b; }
    }
    return q;
}

static void centred(void* canvas, int middle, int y, const char* text, unsigned colour, int scale) {
    int n = 0;
    while (text[n]) ++n;
    op1f_paint_text(canvas, middle - (((6 * n - 1) * scale) >> 1), y, text, colour, scale);
}

// the course: bridge (left) and nut (right), one line a string, the pluck point marked on each (the core's own
// offsets: the second string 1/32 further from the bridge, the third 1/32 nearer), the string's middle ticked
static void course_picture(void* canvas, int course, int pluck) {
    int n = oud_course_strings(course);
    int b = oud_pluck_q15(pluck);
    op1f_paint_box(canvas, BRIDGE_X, POST_Y, POST_W, POST_H, NAME_GREY);
    op1f_paint_box(canvas, NUT_X, POST_Y, POST_W, POST_H, NAME_GREY);
    op1f_paint_box(canvas, STRING_X + (STRING_W >> 1), TICK_Y - 6, 1, 5, DARK_GREY);
    for (int k = 0; k < n; ++k) {
        int y = STRING_Y + (n == 1 ? 0 : n == 2 ? (k == 0 ? -STRING_GAP / 2 : STRING_GAP / 2) : (k - 1) * STRING_GAP);
        int bk = k == 1 ? b + (b >> 5) : k == 2 ? b - (b >> 5) : b;
        op1f_paint_box(canvas, STRING_X, y, STRING_W, 1, MAIN_LINE);
        op1f_paint_box(canvas, STRING_X + ((bk * STRING_W) >> 15) - 1, y - (MARK_H >> 1), MARK_W, MARK_H, COLOURS[3]);
    }
    op1f_paint_text(canvas, BRIDGE_X - 12, LABEL_Y, "bridge", DARK_GREY, 1);
    centred(canvas, STRING_X + (STRING_W >> 1), LABEL_Y, "middle", DARK_GREY, 1);
    op1f_paint_text(canvas, NUT_X - 8, LABEL_Y, "nut", DARK_GREY, 1);
}

static void paint(void* canvas, u32 where, u32 how) {
    char text[28];
    int value[VALUES], got = 0;
    for (u32 i = 0; i < (u32)VALUES; ++i) {
        value[i] = 0;
        int ok = op1f_param_get(&op1f_card_oud, ASK, where, i, &value[i]) == 0;
        got += ok;
        u32 top = i < 4u;
        int middle = MIDDLES[i & 3u];
        if (!ok) put_text(text, "-");
        else if (i == (u32)TYPE) put_text(text, oud_type_name(value[i]));
        else put_number(text, value[i] < 0 ? 0u : (u32)value[i]);
        centred(canvas, middle, top ? TOP_Y : LOW_Y, text, COLOURS[i & 3u], top ? TOP_SCALE : LOW_SCALE);
        centred(canvas, middle, top ? TOP_NAME_Y : LOW_NAME_Y, NAMES[i], NAME_GREY, 1);
    }
    op1f_paint_box(canvas, RULE_X, RULE1_Y, RULE_WIDE, 1, DARK_GREY);
    op1f_paint_box(canvas, RULE_X, RULE2_Y, RULE_WIDE, 1, DARK_GREY);
    if (got == VALUES) {
        u32 at = put_text(text, "ring ");             // the fundamental's T60; ms / 10, rounded
        at += put_hundredths(text + at, ((u32)oud_decay_ms(value[DECAY]) * 6554u + 32768u) >> 16);
        put_text(text + at, " s");
        op1f_paint_text(canvas, RULE_X, CAPTION_Y, text, NAME_GREY, 1);
        at = put_text(text, "highs ");                // the 6th harmonic 20 dB down: the tone's time over the type's darkness
        u32 ms = quotient((u32)oud_tone_ms(value[TONE]) * 4096u, (u32)oud_type_dark_q12(value[TYPE]));
        at += put_hundredths(text + at, (ms * 6554u + 32768u) >> 16);
        put_text(text + at, " s");
        op1f_paint_text(canvas, 176, CAPTION_Y, text, NAME_GREY, 1);
        int n = oud_course_strings(value[COURSE]);
        at = put_text(text, COURSES[n - 1]);
        if (n > 1) {
            at += put_text(text + at, " ");
            at += put_hundredths(text + at, (u32)oud_course_cents_x100(value[COURSE]));
            put_text(text + at, " cents");
        }
        op1f_paint_text(canvas, 336, CAPTION_Y, text, NAME_GREY, 1);
        course_picture(canvas, value[COURSE], value[PLUCK]);
    }
    if (how & (u32)OP1F_SHOWN_OFF) centred(canvas, 240, OFF_Y, "switched off", COLOURS[3], 1);
}

// ---------------------------------------------------------------- the picture page (oud-page.svg)
// The design: analysis/screens/designs/oud/final/DESIGN.md. Made once; every part found once; the parts that start
// hidden hidden before the page shows. Each value's parts are shown, moved and written only when that value changed;
// nothing timed, nothing every frame. Without the picture or any of its parts: the painted page above, unchanged.
static const char PAGE_PICTURE[] = "oud-page.svg";
// the parts, in this order: 0-3 shown from the start, 4-63 hidden at the start, 64-75 the text placeholders
enum { P_NEEDLE = 0, P_TSLOT = 1, P_PICK = 2, P_ART = 3, P_DARK = 4, P_S1 = 5, P_S2 = 6, P_LW = 7, P_LWDIM = 8, P_TYPE_X = 9,
       P_TYPE = 10, P_BODY = 14, P_COST = 17, P_T_DASH = 20, P_D_DASH = 21, P_T0_1 = 22, P_D0_1 = 23, P_T1 = 24, P_T2 = 34,
       P_D1 = 44, P_D2 = 54, P_TEXT = 64, PARTS = 76, HIDDEN_FROM = 4, HIDDEN_TO = 64, MOVERS = 5, UNSEEN = -2, UNREAD = -1 };
enum { X_V0, X_HIGHS, X_RING, X_COURSE, X_CENTS, X_COST, X_V4, X_V6, X_V7, X_V7DIM, X_STATE, X_STATE2, TEXTS };
static const char PART_NAMES[][11] = {
    "oud_needle", "oud_tslot", "oud_pick", "oud_art", "oud_dark", "oud_s1", "oud_s2", "oud_lw", "oud_lwdim", "oud_type_o" };
static const char DASH_NAMES[4][11] = { "oud_t_dash", "oud_d_dash", "oud_t0_1", "oud_d0_1" };
static const char TEXT_NAMES[TEXTS][11] = { "oud_v0", "oud_highs", "oud_ring", "oud_course", "oud_cents", "oud_cost", "oud_v4",
                                            "oud_v6", "oud_v7", "oud_v7dim", "oud_state", "oud_state2" };
// the room each text is cut to. The unit's letters are as tall as the placeholder (10 px here: `double` 62 px, `until
// next start` 164, `cost 2/3` 80, `12.00 cents` 102; analysis/screens/tools/unit_text.py) and the unit cuts without a
// mark: version 5's 60 showed DOUBL. Every text the page can write fits its room with 10 px or more to spare.
static const short TEXT_WIDTHS[TEXTS] = { 40, 90, 70, 76, 116, 90, 30, 30, 30, 30, 190, 190 };
static const unsigned char TEXT_ALIGNS[TEXTS] = { OP1F_CENTRE, OP1F_LEFT, OP1F_RIGHT, OP1F_RIGHT, OP1F_RIGHT, OP1F_RIGHT,
                                                  OP1F_LEFT, OP1F_LEFT, OP1F_LEFT, OP1F_LEFT, OP1F_CENTRE, OP1F_CENTRE };
// cos and sin in 1024ths: the needle turned 10 x i degrees, the risha 15 - 2 x j degrees (DESIGN.md's tables)
static const short NEEDLE_COS[16] = {1024, 1008, 962, 887, 784, 658, 512, 350, 178, 0, -178, -350, -512, -658, -784, -887};
static const short NEEDLE_SIN[16] = {0, 178, 350, 512, 658, 784, 887, 962, 1008, 1024, 1008, 962, 887, 784, 658, 512};
static const short PICK_COS[16] = {989, 998, 1005, 1011, 1016, 1020, 1023, 1024, 1024, 1023, 1020, 1016, 1011, 1005, 998, 989};
static const short PICK_SIN[16] = {265, 230, 195, 160, 125, 89, 54, 18, -18, -54, -89, -125, -160, -195, -230, -265};
enum { NEEDLE_X = 43, NEEDLE_Y = 68, TIP_X = 142, TIP_Y = 93, BRIDGE_AT = 134, SLOT_ONE = -35226, SLOT_TWO = -70451 };

static struct {
    void* doc;                                        // the picture standing in, or 0: the blank page, painted
    void* node[PARTS];
    u32 made;
    int seen[VALUES], off;                            // the values last drawn (UNSEEN: none yet), SHOWN_OFF last drawn
    signed char on[PARTS];                            // each part as last shown (1) or hidden (0)
    int at[MOVERS][6];                                // the moving parts' matrices as last set (at rest: identity)
    char said[TEXTS][20];                             // the texts last written
} pic;

static int say(int i, const char* text);

static void make_page() {
    pic.made = 1;
    void* d = op1f_picture(&op1f_card_oud, PAGE_PICTURE);   // asked once: the answer is kept, also 0
    const char* missing = d ? 0 : PAGE_PICTURE;
    char name[12];
    for (int k = 0; k < PARTS && d; ++k) {
        const char* n = name;
        if (k < P_TYPE) n = PART_NAMES[k];
        else if (k >= P_T_DASH && k < P_T1) n = DASH_NAMES[k - P_T_DASH];
        else if (k >= P_TEXT) n = TEXT_NAMES[k - P_TEXT];
        else {                                        // a numbered part: oud_type0, oud_body1, oud_cost1, oud_t1_0 ...
            const char* stem; int i;
            if (k < P_BODY) { stem = "oud_type"; i = k - P_TYPE; }
            else if (k < P_COST) { stem = "oud_body"; i = k - P_BODY + 1; }
            else if (k < P_T_DASH) { stem = "oud_cost"; i = k - P_COST + 1; }
            else if (k < P_T2) { stem = "oud_t1_"; i = k - P_T1; }
            else if (k < P_D1) { stem = "oud_t2_"; i = k - P_T2; }
            else if (k < P_D2) { stem = "oud_d1_"; i = k - P_D1; }
            else { stem = "oud_d2_"; i = k - P_D2; }
            u32 at = put_text(name, stem);
            put_number(name + at, (u32)i);
        }
        pic.node[k] = op1f_node(d, n);
        if (pic.node[k] == 0 && !missing) missing = n;
    }
    if (missing) {
        d = 0;
        if (missing == PAGE_PICTURE)
            op1f_log(2, "../src/main/oud.cpp", 2, "oud: %s could not be made; T1 shows the painted page", missing);
        else op1f_log(2, "../src/main/oud.cpp", 2, "oud: %s not found in its picture; T1 shows the painted page", missing);
    } else {
        for (int k = 0; k < PARTS; ++k) pic.on[k] = 1;
        for (int k = HIDDEN_FROM; k < HIDDEN_TO; ++k) { op1f_show(pic.node[k], 0); pic.on[k] = 0; }
        for (int m = 0; m < MOVERS; ++m) for (int j = 0; j < 6; ++j) pic.at[m][j] = (j == 0 || j == 3) ? 1024 : 0;
        for (int i = 0; i < TEXTS; ++i) pic.said[i][0] = 1;   // nothing written yet: the first text, even "", is written
        for (int i = 0; i < VALUES; ++i) pic.seen[i] = UNSEEN;
        pic.off = UNSEEN;
    }
    pic.doc = d;
    // every placeholder emptied now, so the page never shows a bare stroke (the base draws before the frame
    // functions); a text not taken keeps its "not written" mark and is written by update
    if (d) for (int i = 0; i < TEXTS; ++i) say(i, "");
}

static void show(int k, int on) {
    if (pic.on[k] == on) return;
    op1f_show(pic.node[k], on);
    pic.on[k] = (signed char)on;
}

// mover m: 0 needle, 1 tone slot, 2 risha, 3 and 4 the side strings (parts 0, 1, 2, 5, 6)
static void move(int m, int a, int b, int c, int dd, int e, int f) {
    static const unsigned char PART[MOVERS] = { P_NEEDLE, P_TSLOT, P_PICK, P_S1, P_S2 };
    int* at = pic.at[m];
    if (at[0] == a && at[1] == b && at[2] == c && at[3] == dd && at[4] == e && at[5] == f) return;
    const int matrix[9] = { a, b, 0, c, dd, 0, e, f, 1024 };
    op1f_move(pic.node[PART[m]], matrix);
    at[0] = a; at[1] = b; at[2] = c; at[3] = dd; at[4] = e; at[5] = f;
}

static int say(int i, const char* text) {             // 1: in place; 0: not taken, tried again at the next frame
    u32 n = 0;
    while (text[n] && pic.said[i][n] == text[n]) ++n;
    if (text[n] == 0 && pic.said[i][n] == 0) return 1;
    const char* part = TEXT_NAMES[i];
    int ok = TEXT_ALIGNS[i] == OP1F_LEFT ? op1f_text(pic.doc, part, text, TEXT_WIDTHS[i])
                                         : op1f_text_set(pic.doc, part, text, TEXT_WIDTHS[i], TEXT_ALIGNS[i]);
    if (!ok) return 0;
    n = 0;
    while (text[n] && n + 1u < sizeof pic.said[i]) { pic.said[i][n] = text[n]; ++n; }
    pic.said[i][n] = 0;
    return 1;
}

static int say_number(int i, int v) {
    char t[12];
    if (v < 0) put_text(t, "-"); else put_number(t, (u32)v);
    return say(i, t);
}

static int say_seconds(int i, u32 ms) {               // ms / 10, rounded, as seconds with two decimals
    char t[16];
    u32 at = put_hundredths(t, (ms * 6554u + 32768u) >> 16);
    put_text(t + at, " s");
    return say(i, t);
}

// the big numerals: hundreds (only 1), tens and ones, or the dash; digits by subtraction (as put_number)
static void show_digits(int dash, int hundreds, int tens, int ones, int v) {
    int t = -1, o = -1;
    if (v >= 0) {
        u32 u = (u32)v, n = 0;
        while (u >= 100u) u -= 100u;
        while (u >= 10u) { u -= 10u; ++n; }
        t = v >= 10 ? (int)n : -1;
        o = (int)u;
    }
    show(dash, v < 0);
    show(hundreds, v >= 100);
    for (int k = 0; k < 10; ++k) { show(tens + k, k == t); show(ones + k, k == o); }
}

static void update(u32 where, u32 how) {
    int v[VALUES], changed[VALUES], keep[VALUES];
    for (u32 i = 0; i < (u32)VALUES; ++i) {
        int x = 0;
        if (op1f_param_get(&op1f_card_oud, ASK, where, i, &x) != 0) x = UNREAD;
        else if (x < 0) x = 0;
        else if (x > OUD_TOP) x = OUD_TOP;
        v[i] = x;
        changed[i] = x != pic.seen[i];
        keep[i] = 1;
    }
    char t[24];
    const int pluck = v[PLUCK] < 0 ? 0 : v[PLUCK], pick = v[PICK] < 0 ? 0 : v[PICK];
    if (changed[PLUCK]) {
        keep[PLUCK] &= say_number(X_V0, v[PLUCK]);
        const int i = pluck >> 3, c = NEEDLE_COS[i], s = NEEDLE_SIN[i];
        move(0, c, s, -s, c, NEEDLE_X * 1024 - NEEDLE_X * c + NEEDLE_Y * s, NEEDLE_Y * 1024 - NEEDLE_X * s - NEEDLE_Y * c);
    }
    if (changed[PLUCK] || changed[PICK]) {
        const int j = pick >> 3, c = PICK_COS[j], s = PICK_SIN[j];
        const int dx = ((oud_pluck_q15(pluck) * 25) >> 2) - 8192;
        move(2, c, s, -s, c, TIP_X * 1024 - TIP_X * c + TIP_Y * s + dx, TIP_Y * 1024 - TIP_X * s - TIP_Y * c);
    }
    if (changed[TONE]) {
        show_digits(P_T_DASH, P_T0_1, P_T1, P_T2, v[TONE]);
        move(1, 1024, 0, 0, 1024, v[TONE] >= 100 ? 0 : v[TONE] >= 10 ? SLOT_ONE : SLOT_TWO, 0);
    }
    if (changed[TONE] || changed[TYPE]) {             // the highs: the tone's time over the type's darkness
        int ok;
        if (v[TONE] < 0 || v[TYPE] < 0) ok = say(X_HIGHS, "-");
        else ok = say_seconds(X_HIGHS, quotient((u32)oud_tone_ms(v[TONE]) * 4096u, (u32)oud_type_dark_q12(v[TYPE])));
        keep[TONE] &= ok; keep[TYPE] &= ok;
    }
    const int n = v[COURSE] < 0 ? 0 : oud_course_strings(v[COURSE]);
    if (changed[COURSE]) {
        for (int k = 0; k < 3; ++k) show(P_COST + k, k < n);
        show(P_S1, n >= 2);
        show(P_S2, n == 3);
        if (n >= 2) {
            const int cx = oud_course_cents_x100(v[COURSE]), b = (cx * 21) >> 11;
            move(3, 1024, -b, 0, 1024, 0, BRIDGE_AT * b);
            if (n == 3) move(4, 1024, b, 0, 1024, 0, -BRIDGE_AT * b);
        }
        show(P_LWDIM, n == 1);
        show(P_LW, n != 1);
        int ok = say(X_COURSE, n == 0 ? "-" : COURSES[n - 1]);
        if (n >= 2) { u32 at = put_hundredths(t, (u32)oud_course_cents_x100(v[COURSE])); put_text(t + at, " cents"); }
        else t[0] = 0;
        ok &= say(X_CENTS, t);
        if (n) { u32 at = put_text(t, "cost "); t[at++] = (char)('0' + n); put_text(t + at, "/3"); }
        else t[0] = 0;
        ok &= say(X_COST, t);
        keep[COURSE] &= ok;
    }
    if (changed[COURSE] || changed[WIDTH]) {          // width: dimmed on a single string
        int ok = n == 1 ? say(X_V7, "") & say_number(X_V7DIM, v[WIDTH]) : say_number(X_V7, v[WIDTH]) & say(X_V7DIM, "");
        keep[COURSE] &= ok; keep[WIDTH] &= ok;
    }
    if (changed[DECAY]) {
        show_digits(P_D_DASH, P_D0_1, P_D1, P_D2, v[DECAY]);
        keep[DECAY] &= v[DECAY] < 0 ? say(X_RING, "-") : say_seconds(X_RING, (u32)oud_decay_ms(v[DECAY]));
    }
    if (changed[BODY]) {
        const int b = v[BODY], level = b < 16 ? 0 : b < 64 ? 1 : b < 112 ? 2 : 3;   // unreadable: bare
        for (int k = 0; k < 3; ++k) show(P_BODY + k, k < level);
        keep[BODY] &= say_number(X_V4, v[BODY]);
    }
    if (changed[TYPE]) {                              // 4-7 play as kora and show as kora
        const int ty = v[TYPE] < 0 ? -1 : oud_type_of(v[TYPE]);
        for (int k = 0; k < 4; ++k) show(P_TYPE + k, k == ty);
        show(P_TYPE_X, ty < 0);
    }
    if (changed[PICK]) keep[PICK] &= say_number(X_V6, v[PICK]);
    for (int i = 0; i < VALUES; ++i) if (changed[i] && keep[i]) pic.seen[i] = v[i];
    const int off = (how & (u32)OP1F_SHOWN_OFF) ? 1 : 0;
    if (off != pic.off) {
        show(P_ART, !off);
        show(P_DARK, off);
        if (say(X_STATE, off ? "switched off" : "") & say(X_STATE2, off ? "until next start" : "")) pic.off = off;
    }
}

extern "C" void oud_frame(const Op1fFrame* now) OP1F_NAMED("oud_frame");
extern "C" void oud_frame(const Op1fFrame* now) {
    if (now->bytes < (u32)FRAME_LEVEL_4) return;
    if (!pic.made) make_page();
    if (!page.stood) {                                // the picture, or the base's blank page to paint on
        if (op1f_page_stand_in(&op1f_card_oud, ASK, pic.doc)) page.stood = 1;
        else if (!page.refusal_said) {
            page.refusal_said = 1;
            op1f_log(2, "../src/main/oud.cpp", 1, "oud: the base did not take its page; T1 shows the base's blank page with its name");
        }
    }
    u32 how = shown_how, where = shown_where;
    if (now->page == &op1f_card_oud && now->canvas != 0 && (how & (u32)OP1F_SHOWN_UP)) {
        if (pic.doc && page.stood) update(where, how);   // the picture is what shows
        else paint(now->canvas, where, how);             // no picture, or the base's blank page stood in
    }
}
