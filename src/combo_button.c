#include "hippodrome/combo_button.h"

#include <math.h>
#include <string.h>

void hu_combo_reset(hu_combo* s) {
    memset(s, 0, sizeof *s);
}

void hu_combo_set_context(hu_combo* s, hu_combo_context context) {
    if (s->context_reads == HU_COMBO_CONTEXT_READS && (int)context < (int)s->context) {
        return; /* a higher context was already set for this read */
    }
    s->context = (uint8_t)context;
    s->context_reads = HU_COMBO_CONTEXT_READS;
}

hu_combo_context hu_combo_context_now(const hu_combo* s) {
    return s->context_reads != 0 ? (hu_combo_context)s->context : HU_COMBO_CTX_NONE;
}

static bool is_pick(hu_combo_context c) {
    return c >= HU_COMBO_CTX_PICK && c <= HU_COMBO_CTX_QUEUE_PICK_WIDE;
}

static bool is_wide(hu_combo_context c) {
    return c == HU_COMBO_CTX_PICK_WIDE || c == HU_COMBO_CTX_QUEUE_PICK_WIDE;
}

static bool is_queue(hu_combo_context c) {
    return c == HU_COMBO_CTX_QUEUE_PICK || c == HU_COMBO_CTX_QUEUE_PICK_WIDE;
}

bool hu_combo_claims_lz(hu_combo_mode mode, hu_combo_context context) {
    return mode != HU_COMBO_OFF && context != HU_COMBO_CTX_NONE;
}

/* What hu_combo_steady evens out: held rather than tapped. (LZ is kept in the A bit, which is not one of them.) */
#define STEADY_BUTTONS (HU_N64_R | HU_N64_Z)
#define STEADY_LZ HU_N64_A

uint16_t hu_combo_steady(hu_combo* s, hu_combo_mode mode, uint16_t buttons, bool* lz) {
    const uint16_t held = (uint16_t)((buttons & STEADY_BUTTONS) | (*lz ? STEADY_LZ : 0));
    uint16_t out = held;
    int i;

    if (mode == HU_COMBO_OFF || hu_combo_context_now(s) == HU_COMBO_CTX_NONE) {
        memset(s->held_before, 0, sizeof s->held_before);
        return buttons;
    }
    for (i = HU_COMBO_DROPOUT_READS - 1; i >= 0; i--) {
        out |= s->held_before[i];
        s->held_before[i] = i > 0 ? s->held_before[i - 1] : held;
    }
    *lz = (out & STEADY_LZ) != 0;
    return (uint16_t)(buttons | (out & STEADY_BUTTONS));
}

/* The buttons the combo moves ("sources"): the four face buttons, then N64 buttons. Each keeps the role it had when
 * it went down until it is let go. */
enum { SRC_FACE = 4, SRC_COUNT = 10 };
static const uint16_t kSourceN64[SRC_COUNT] = { 0, 0, 0, 0, HU_N64_A, HU_N64_B, HU_N64_L, HU_N64_R, HU_N64_START, HU_N64_Z };

/* What source `i` presses in the combo's role, in context `ctx` (a pick menu). */
static uint16_t combo_output(int i, hu_combo_context ctx) {
    static const uint16_t kFace[SRC_FACE] = { HU_N64_CUP, HU_N64_CRIGHT, HU_N64_CDOWN, HU_N64_CLEFT };
    if (i < SRC_FACE) return kFace[i];                       /* the face buttons are the C buttons */
    switch (kSourceN64[i]) {
        case HU_N64_A:
        case HU_N64_B: return 0;                             /* (the face buttons' own: they are C buttons now) */
        case HU_N64_L: return is_wide(ctx) ? HU_N64_B : HU_N64_L; /* B on L, A on R for more than three */
        case HU_N64_R: return is_wide(ctx) ? HU_N64_A : HU_N64_R;
        case HU_N64_START: return is_wide(ctx) ? HU_N64_L : HU_N64_START; /* L on Start, where L is B */
        case HU_N64_Z: return is_queue(ctx) ? HU_N64_Z : HU_N64_R; /* R on Z, but Z cancels in the order queue */
        default: return 0;
    }
}

uint16_t hu_combo_update(hu_combo* s, hu_combo_mode mode, uint16_t buttons, unsigned face, bool lz) {
    const hu_combo_context ctx = hu_combo_context_now(s);
    const bool map_on = mode == HU_COMBO_MAP && is_pick(ctx) && lz;
    uint16_t held = 0, remove = 0, add = 0;
    uint16_t out = buttons;
    int i;

    if (s->context_reads != 0) {
        s->context_reads--;
    }
    if (mode != HU_COMBO_MAP) {
        s->combo_held = 0;
    }
    for (i = 0; i < SRC_COUNT; i++) {
        const uint16_t bit = (uint16_t)(1u << i);
        const bool down = i < SRC_FACE ? (face & (1u << i)) != 0 : (buttons & kSourceN64[i]) != 0;
        if (!down) {
            s->combo_held &= (uint16_t)~bit;
            continue;
        }
        held |= bit;
        if (!(s->held_last & bit)) { /* it went down: its role from now until it is let go */
            if (map_on) {
                s->combo_held |= bit;
                s->combo_out[i] = combo_output(i, ctx);
            } else {
                s->combo_held &= (uint16_t)~bit;
            }
        }
        if (s->combo_held & bit) {
            remove |= kSourceN64[i];
            if (i < SRC_FACE) { /* a player can also have bound it to a C button: not pressed beside the combo's */
                remove |= HU_N64_C_ALL;
            }
            add |= s->combo_out[i];
        }
    }
    s->held_last = held;
    out = (uint16_t)((out & ~remove) | add);
    if (mode == HU_COMBO_GUARD && ctx != HU_COMBO_CTX_NONE && !lz) {
        out &= (uint16_t)~HU_N64_C_ALL;
    }
    s->active = map_on;
    s->wide = map_on && is_wide(ctx);
    return out;
}

bool hu_combo_lz_claimed(hu_combo* s, hu_combo_mode mode, bool lz) {
    if (!lz) {
        s->lz_combo = 0;
    } else if (hu_combo_claims_lz(mode, hu_combo_context_now(s))) {
        s->lz_combo = 1;
    }
    return s->lz_combo != 0;
}

bool hu_combo_active(const hu_combo* s) {
    return s->active != 0;
}

/* ---- Glyphs ---------------------------------------------------------------------------------------------------- */

hu_glyph hu_combo_glyph_for(hu_glyph_style style, uint16_t n64, bool wide) {
    /* by position: the C button's face button, or (wide) the shoulder that presses A / B */
    static const hu_glyph face[HU_GLYPH_STYLE_COUNT][4] = {
        /* north, east, south, west */
        { HU_GLYPH_NONE, HU_GLYPH_NONE, HU_GLYPH_NONE, HU_GLYPH_NONE },
        { HU_GLYPH_NINTENDO_X, HU_GLYPH_NINTENDO_A, HU_GLYPH_NINTENDO_B, HU_GLYPH_NINTENDO_Y },
        { HU_GLYPH_XBOX_Y, HU_GLYPH_XBOX_B, HU_GLYPH_XBOX_A, HU_GLYPH_XBOX_X },
        { HU_GLYPH_PS_TRIANGLE, HU_GLYPH_PS_CIRCLE, HU_GLYPH_PS_CROSS, HU_GLYPH_PS_SQUARE },
    };
    static const hu_glyph shoulder[HU_GLYPH_STYLE_COUNT][2] = {
        /* L, R */
        { HU_GLYPH_N64_L, HU_GLYPH_N64_R },
        { HU_GLYPH_NINTENDO_L, HU_GLYPH_NINTENDO_R },
        { HU_GLYPH_XBOX_LB, HU_GLYPH_XBOX_RB },
        { HU_GLYPH_PS_L1, HU_GLYPH_PS_R1 },
    };
    if ((unsigned)style >= HU_GLYPH_STYLE_COUNT) {
        return HU_GLYPH_NONE;
    }
    switch (n64) {
        case HU_N64_CUP: return face[style][0];
        case HU_N64_CRIGHT: return face[style][1];
        case HU_N64_CDOWN: return face[style][2];
        case HU_N64_CLEFT: return face[style][3];
        case HU_N64_B: return wide ? shoulder[style][0] : HU_GLYPH_NONE;
        case HU_N64_A: return wide ? shoulder[style][1] : HU_GLYPH_NONE;
        default: return HU_GLYPH_NONE;
    }
}

bool hu_glyph_is_shoulder(hu_glyph g) {
    switch (g) {
        case HU_GLYPH_N64_L:
        case HU_GLYPH_N64_R:
        case HU_GLYPH_NINTENDO_L:
        case HU_GLYPH_NINTENDO_R:
        case HU_GLYPH_XBOX_LB:
        case HU_GLYPH_XBOX_RB:
        case HU_GLYPH_PS_L1:
        case HU_GLYPH_PS_R1: return true;
        default: return false;
    }
}

/* The labels are strokes (polylines) in a unit box, x right and y down, 0..1, ended by END; BREAK starts another. */
typedef struct pt {
    float x, y;
} pt;
#define END { -1.0f, -1.0f }
#define BREAK { -2.0f, -2.0f } /* starts a new polyline */

static const pt kLetterA[] = { { 0.14f, 1 }, { 0.5f, 0 }, { 0.86f, 1 }, BREAK, { 0.3f, 0.66f }, { 0.7f, 0.66f }, END };
static const pt kLetterB[] = { { 0.2f, 0.5f }, { 0.58f, 0.5f }, { 0.74f, 0.43f }, { 0.78f, 0.25f }, { 0.74f, 0.07f },
                               { 0.58f, 0 },   { 0.2f, 0 },     { 0.2f, 1 },      { 0.62f, 1 },     { 0.8f, 0.92f },
                               { 0.84f, 0.74f }, { 0.8f, 0.57f }, { 0.62f, 0.5f }, END };
static const pt kLetterX[] = { { 0.18f, 0 }, { 0.82f, 1 }, BREAK, { 0.82f, 0 }, { 0.18f, 1 }, END };
static const pt kLetterY[] = { { 0.16f, 0 }, { 0.5f, 0.5f }, { 0.84f, 0 }, BREAK, { 0.5f, 0.5f }, { 0.5f, 1 }, END };
static const pt kLetterL[] = { { 0.24f, 0 }, { 0.24f, 1 }, { 0.8f, 1 }, END };
static const pt kLetterR[] = { { 0.2f, 1 },  { 0.2f, 0 },     { 0.6f, 0 },     { 0.76f, 0.07f }, { 0.8f, 0.25f },
                               { 0.76f, 0.43f }, { 0.6f, 0.5f }, { 0.2f, 0.5f }, BREAK, { 0.52f, 0.5f }, { 0.82f, 1 }, END };
static const pt kDigit1[] = { { 0.28f, 0.2f }, { 0.55f, 0 }, { 0.55f, 1 }, END };
/* the PlayStation symbols, in their own box */
static const pt kTriangle[] = { { 0.5f, 0.06f }, { 0.94f, 0.84f }, { 0.06f, 0.84f }, { 0.5f, 0.06f }, END };
static const pt kCross[] = { { 0.12f, 0.12f }, { 0.88f, 0.88f }, BREAK, { 0.88f, 0.12f }, { 0.12f, 0.88f }, END };
static const pt kSquare[] = { { 0.1f, 0.1f }, { 0.9f, 0.1f }, { 0.9f, 0.9f }, { 0.1f, 0.9f }, { 0.1f, 0.1f }, END };

typedef struct rgb {
    uint8_t r, g, b;
} rgb;

typedef struct glyph_look {
    bool shoulder;
    rgb body;
    rgb label;
    const pt* chars[2]; /* the label's letters (one or two), or a PlayStation symbol */
    bool symbol;         /* chars[0] is a symbol (a thinner stroke, bigger), 'circle' when NULL */
} glyph_look;

static glyph_look look_of(hu_glyph g) {
    static const rgb kWhite = { 0xFF, 0xFF, 0xFF };
    static const rgb kDark = { 0x2A, 0x2A, 0x2E };
    static const rgb kN64Grey = { 0x9A, 0x9A, 0xA2 };
    glyph_look l;
    memset(&l, 0, sizeof l);
    l.body = kDark;
    l.label = kWhite;
    switch (g) {
        case HU_GLYPH_N64_L: l.shoulder = true; l.body = kN64Grey; l.chars[0] = kLetterL; break;
        case HU_GLYPH_N64_R: l.shoulder = true; l.body = kN64Grey; l.chars[0] = kLetterR; break;
        case HU_GLYPH_NINTENDO_A: l.chars[0] = kLetterA; break;
        case HU_GLYPH_NINTENDO_B: l.chars[0] = kLetterB; break;
        case HU_GLYPH_NINTENDO_X: l.chars[0] = kLetterX; break;
        case HU_GLYPH_NINTENDO_Y: l.chars[0] = kLetterY; break;
        case HU_GLYPH_NINTENDO_L: l.shoulder = true; l.chars[0] = kLetterL; break;
        case HU_GLYPH_NINTENDO_R: l.shoulder = true; l.chars[0] = kLetterR; break;
        case HU_GLYPH_XBOX_A: l.body = (rgb){ 0x4C, 0xA8, 0x32 }; l.chars[0] = kLetterA; break;
        case HU_GLYPH_XBOX_B: l.body = (rgb){ 0xD0, 0x30, 0x2C }; l.chars[0] = kLetterB; break;
        case HU_GLYPH_XBOX_X: l.body = (rgb){ 0x2A, 0x66, 0xD0 }; l.chars[0] = kLetterX; break;
        case HU_GLYPH_XBOX_Y: l.body = (rgb){ 0xE8, 0xA8, 0x18 }; l.chars[0] = kLetterY; break;
        case HU_GLYPH_XBOX_LB: l.shoulder = true; l.chars[0] = kLetterL; l.chars[1] = kLetterB; break;
        case HU_GLYPH_XBOX_RB: l.shoulder = true; l.chars[0] = kLetterR; l.chars[1] = kLetterB; break;
        case HU_GLYPH_PS_CROSS: l.label = (rgb){ 0x7C, 0xA0, 0xF0 }; l.chars[0] = kCross; l.symbol = true; break;
        case HU_GLYPH_PS_CIRCLE: l.label = (rgb){ 0xF0, 0x5C, 0x60 }; l.symbol = true; break;
        case HU_GLYPH_PS_SQUARE: l.label = (rgb){ 0xE8, 0x90, 0xD0 }; l.chars[0] = kSquare; l.symbol = true; break;
        case HU_GLYPH_PS_TRIANGLE: l.label = (rgb){ 0x40, 0xD0, 0xA8 }; l.chars[0] = kTriangle; l.symbol = true; break;
        case HU_GLYPH_PS_L1: l.shoulder = true; l.chars[0] = kLetterL; l.chars[1] = kDigit1; break;
        case HU_GLYPH_PS_R1: l.shoulder = true; l.chars[0] = kLetterR; l.chars[1] = kDigit1; break;
        default: break;
    }
    return l;
}

static float seg_dist(float px, float py, pt a, pt b) {
    float dx = b.x - a.x, dy = b.y - a.y;
    float len2 = dx * dx + dy * dy;
    float t = len2 > 0.0f ? ((px - a.x) * dx + (py - a.y) * dy) / len2 : 0.0f;
    float qx, qy;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    qx = a.x + t * dx - px;
    qy = a.y + t * dy - py;
    return sqrtf(qx * qx + qy * qy);
}

/* distance from (px, py) to strokes `s` drawn in the box (bx, by, bw, bh) */
static float strokes_dist(const pt* s, float bx, float by, float bw, float bh, float px, float py) {
    float best = 1e9f;
    int i;
    for (i = 0; s[i].x != -1.0f; i++) {
        pt a, b;
        float d;
        if (s[i].x == -2.0f || s[i + 1].x < 0.0f) {
            continue;
        }
        a.x = bx + s[i].x * bw;
        a.y = by + s[i].y * bh;
        b.x = bx + s[i + 1].x * bw;
        b.y = by + s[i + 1].y * bh;
        d = seg_dist(px, py, a, b);
        if (d < best) best = d;
    }
    return best;
}

/* how much of a pixel is inside the body (0..1) at sample (x, y) of a w x h picture: a disc or a rounded bar */
static bool in_body(bool shoulder, float w, float h, float x, float y, float inset) {
    if (shoulder) { /* a bar as wide as the picture, 3/4 of its height */
        float r = h * 0.375f - inset;
        float cx = x < r + inset ? r + inset : (x > w - r - inset ? w - r - inset : x);
        float dx = x - cx, dy = y - h * 0.5f;
        return r > 0.0f && dx * dx + dy * dy <= r * r;
    } else {
        float r = (w < h ? w : h) * 0.5f - inset;
        float dx = x - w * 0.5f, dy = y - h * 0.5f;
        return r > 0.0f && dx * dx + dy * dy <= r * r;
    }
}

void hu_combo_glyph_render(hu_glyph g, int w, int h, uint8_t* rgba) {
    enum { SS = 4 }; /* samples per pixel along each axis */
    const glyph_look l = look_of(g);
    const float fw = (float)w, fh = (float)h;
    const float size = l.shoulder ? fh * 0.75f : (fw < fh ? fw : fh); /* the body's height */
    const float edge = size * 0.07f;                         /* the darker rim */
    /* the label's box */
    const int nchars = l.chars[1] != NULL ? 2 : 1;
    const float lh = size * (l.symbol ? 0.5f : 0.56f);
    const float lw = l.symbol ? lh : lh * 0.72f;
    const float gap = lh * 0.12f;
    const float total = lw * nchars + gap * (nchars - 1);
    const float lx = (fw - total) * 0.5f, ly = (fh - lh) * 0.5f;
    const float stroke = size * (l.symbol ? 0.065f : 0.062f); /* half width */
    const rgb rim = { (uint8_t)(l.body.r * 0.55f), (uint8_t)(l.body.g * 0.55f), (uint8_t)(l.body.b * 0.55f) };
    int px, py;

    memset(rgba, 0, (size_t)w * (size_t)h * 4);
    if (g == HU_GLYPH_NONE || (unsigned)g >= HU_GLYPH_COUNT) {
        return;
    }
    for (py = 0; py < h; py++) {
        for (px = 0; px < w; px++) {
            float r = 0, gg = 0, b = 0, a = 0;
            int sx, sy;
            uint8_t* o = rgba + ((size_t)py * (size_t)w + (size_t)px) * 4;
            for (sy = 0; sy < SS; sy++) {
                for (sx = 0; sx < SS; sx++) {
                    const float x = px + (sx + 0.5f) / SS, y = py + (sy + 0.5f) / SS;
                    rgb c;
                    float d;
                    int i;
                    if (!in_body(l.shoulder, fw, fh, x, y, 0.0f)) {
                        continue;
                    }
                    c = in_body(l.shoulder, fw, fh, x, y, edge) ? l.body : rim;
                    if (l.symbol && l.chars[0] == NULL) { /* the circle */
                        const float cr = lh * 0.5f, dx = x - fw * 0.5f, dy = y - fh * 0.5f;
                        d = fabsf(sqrtf(dx * dx + dy * dy) - cr);
                    } else {
                        d = 1e9f;
                        for (i = 0; i < nchars; i++) {
                            float di = strokes_dist(l.chars[i], lx + i * (lw + gap), ly, lw, lh, x, y);
                            if (di < d) d = di;
                        }
                    }
                    if (d <= stroke) {
                        c = l.label;
                    }
                    r += c.r;
                    gg += c.g;
                    b += c.b;
                    a += 1.0f;
                }
            }
            if (a > 0.0f) {
                o[0] = (uint8_t)(r / a + 0.5f);
                o[1] = (uint8_t)(gg / a + 0.5f);
                o[2] = (uint8_t)(b / a + 0.5f);
                o[3] = (uint8_t)(a * 255.0f / (SS * SS) + 0.5f);
            }
        }
    }
}
