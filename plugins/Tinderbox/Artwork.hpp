/*
 * Tinderbox - pedal artwork, drawn with cairo.
 *
 * Shared by the scalable plugin UI (UITinderbox.cpp) and by the modgui
 * renderer (tools/render_modgui.cpp), so the desktop GUI and the modgui
 * look the same.  Everything is drawn in a fixed design space of W x H
 * units; callers scale the cairo context.
 *
 * Our own trade dress: a blackened-steel enclosure with a warm charcoal
 * faceplate, copper print and a bronze knob set.  The two footswitches and
 * their ember LEDs are the pedal's two effects; the secondary controls
 * (the pedal's Live Edit functions) sit in a narrow strip at the top.
 * Not the original pedal's artwork.
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <cairo.h>
#include <cmath>
#include <cstring>

#include "BrandPath.hpp"

namespace tb_art {

constexpr double W = 320.0;
constexpr double H = 620.0;

// ---- palette ---------------------------------------------------------
struct RGB { double r, g, b; };
constexpr RGB kBodyTop     { 0.145, 0.137, 0.125 };   // blackened steel, lit
constexpr RGB kBodyBottom  { 0.035, 0.033, 0.030 };
constexpr RGB kPanelTop    { 0.165, 0.150, 0.130 };   // warm charcoal plate
constexpr RGB kPanelBottom { 0.075, 0.068, 0.058 };
constexpr RGB kInk         { 0.075, 0.060, 0.045 };   // deep brown print
constexpr RGB kSoft        { 0.420, 0.340, 0.245 };
constexpr RGB kCopper      { 0.780, 0.480, 0.230 };   // copper foil
constexpr RGB kCopperLight { 0.930, 0.670, 0.390 };
constexpr RGB kCopperDark  { 0.360, 0.190, 0.090 };
constexpr RGB kCream       { 0.955, 0.910, 0.815 };   // silkscreen
constexpr RGB kEmber       { 0.980, 0.470, 0.130 };

// ---- control layout --------------------------------------------------
enum Kind { kKnob, kSelector, kFootswitch, kButton, kTap };

struct Control {
    int    param;      // DPF parameter index
    Kind   kind;
    double x, y;       // centre
    double r;          // hit radius
    double min, max;
    const char* label; // faceplate legend
    const char* symbol; // LV2 port symbol (modgui)
};

// parameter indices (mirrors DistrhoPluginInfo.h)
enum {
    P_TREM_TYPE, P_REV_TYPE, P_INTENSITY, P_SPEED, P_MIX, P_COLOR, P_DECAY,
    P_PREDELAY, P_TREM_BOOST, P_REV_BOOST, P_ORDER, P_TREM_ON, P_REV_ON,
    P_TAP_DIV, P_CLOCK_SYNC, P_CLOCK_DIV, P_TEMPO, P_TRAILS, P_TAP,
    P_BYPASS, P_COUNT
};

constexpr double Y_LARGE[3] = { 265.0, 365.0, 445.0 };
constexpr double X_LARGE[3] = { 70.0, 160.0, 250.0 };
constexpr double R_LARGE = 29.0, BOX_LARGE = 75.0;
constexpr double Y_SMALL = 160.0, R_SMALL = 14.0, BOX_SMALL = 45.0;
constexpr double X_SMALL[4] = { 45.0, 120.0, 195.0, 270.0 };
constexpr double Y_SEL = 350.0, R_SEL = 20.0, BOX_SEL = 55.0;
constexpr double LED_TREM_X = 85.0, LED_REV_X = 235.0, Y_LED = 515.0;
constexpr double LED_BYP_X = 160.0, Y_LED_BYP = 552.5;
constexpr double FOOT_X[2] = { 85.0, 235.0 }, Y_FOOT = 555.0, R_FOOT = 26.0;
constexpr double TAP_X = 160.0, TAP_Y = 505.0, R_TAP = 14.0;
constexpr double BYP_X = 160.0, BYP_Y = 570.0, R_BYP = 11.0;

constexpr Control kControls[] = {
    { P_INTENSITY,  kKnob,       X_LARGE[0], Y_LARGE[0], R_LARGE, 0, 10, "INTENSITY", "intensity" },
    { P_MIX,        kKnob,       X_LARGE[2], Y_LARGE[0], R_LARGE, 0, 10, "MIX", "mix" },
    { P_TREM_TYPE,  kSelector,   85.0,       Y_SEL,      R_SEL,   0, 2,  "TREMOLO", "trem_type" },
    { P_REV_TYPE,   kSelector,   235.0,      Y_SEL,      R_SEL,   0, 2,  "REVERB", "rev_type" },
    { P_DECAY,      kKnob,       X_LARGE[1], Y_LARGE[1], R_LARGE, 0, 10, "DECAY", "decay" },
    { P_SPEED,      kKnob,       X_LARGE[0], Y_LARGE[2], R_LARGE, 0, 10, "SPEED", "speed" },
    { P_COLOR,      kKnob,       X_LARGE[2], Y_LARGE[2], R_LARGE, 0, 10, "COLOR", "color" },
    { P_TREM_BOOST, kKnob,       X_SMALL[0], Y_SMALL,    R_SMALL, 0, 10, "TREM BOOST", "trem_boost" },
    { P_PREDELAY,   kKnob,       X_SMALL[1], Y_SMALL,    R_SMALL, 0, 10, "PRE-DELAY", "predelay" },
    { P_REV_BOOST,  kKnob,       X_SMALL[2], Y_SMALL,    R_SMALL, 0, 10, "REV BOOST", "rev_boost" },
    { P_ORDER,      kSelector,   X_SMALL[3], Y_SMALL,    R_SMALL, 0, 1,  "ORDER", "order" },
    { P_TREM_ON,    kFootswitch, FOOT_X[0],  Y_FOOT,     R_FOOT,  0, 1,  "TREMOLO ON", "trem_on" },
    { P_REV_ON,     kFootswitch, FOOT_X[1],  Y_FOOT,     R_FOOT,  0, 1,  "REVERB ON", "rev_on" },
    { -1,           kTap,        TAP_X,      TAP_Y,      R_TAP,   0, 1,  "TAP", "tap" },
    { P_BYPASS,     kButton,     BYP_X,      BYP_Y,      R_BYP,   0, 1,  "BYPASS", "bypass" },
};
constexpr int kNumControls = sizeof(kControls) / sizeof(kControls[0]);

struct State {
    float value[P_COUNT] = {
        0.0f, 0.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 0.0f, 5.0f, 5.0f,
        0.0f, 1.0f, 1.0f, 3.0f, 0.0f, 3.0f, 120.0f, 0.0f, 0.0f, 0.0f
    };
};

// ---- helpers ---------------------------------------------------------
inline void set(cairo_t* cr, const RGB& c, double a = 1.0)
{
    cairo_set_source_rgba(cr, c.r, c.g, c.b, a);
}

inline void rounded_rect(cairo_t* cr, double x, double y, double w, double h,
                         double rtl, double rtr, double rbr, double rbl)
{
    cairo_new_sub_path(cr);
    cairo_arc(cr, x + w - rtr, y + rtr, rtr, -M_PI / 2, 0);
    cairo_arc(cr, x + w - rbr, y + h - rbr, rbr, 0, M_PI / 2);
    cairo_arc(cr, x + rbl, y + h - rbl, rbl, M_PI / 2, M_PI);
    cairo_arc(cr, x + rtl, y + rtl, rtl, M_PI, 3 * M_PI / 2);
    cairo_close_path(cr);
}

enum Align { kLeft, kCenter, kRight };

inline void text(cairo_t* cr, const char* s, double x, double y, double size,
                 const RGB& c, Align align = kCenter, bool bold = true,
                 const char* family = "DejaVu Sans Condensed",
                 double maxw = 0.0, double fitw = 0.0)
{
    cairo_save(cr);
    cairo_select_font_face(cr, family, CAIRO_FONT_SLANT_NORMAL,
                           bold ? CAIRO_FONT_WEIGHT_BOLD : CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, size);
    cairo_text_extents_t e;
    cairo_text_extents(cr, s, &e);
    double sx = 1.0;
    if (fitw > 0.0 && e.x_advance > 0.0)
        sx = fitw / e.x_advance;
    else if (maxw > 0.0 && e.x_advance > maxw)
        sx = maxw / e.x_advance;
    const double w = e.x_advance * sx;
    double x0 = x;
    if (align == kCenter) x0 = x - w / 2;
    else if (align == kRight) x0 = x - w;
    cairo_translate(cr, x0, y);
    cairo_scale(cr, sx, 1.0);
    cairo_move_to(cr, 0, 0);
    set(cr, c);
    cairo_show_text(cr, s);
    cairo_restore(cr);
    cairo_new_path(cr);
}

inline double knob_angle(double norm)
{
    const double deg = -150.0 + 300.0 * norm;
    return (deg - 90.0) * M_PI / 180.0;
}

inline cairo_pattern_t* body_gradient()
{
    cairo_pattern_t* g = cairo_pattern_create_linear(0, 0, 0, H);
    cairo_pattern_add_color_stop_rgb(g, 0, kBodyTop.r, kBodyTop.g, kBodyTop.b);
    cairo_pattern_add_color_stop_rgb(g, 1, kBodyBottom.r, kBodyBottom.g, kBodyBottom.b);
    return g;
}

inline cairo_pattern_t* panel_gradient()
{
    cairo_pattern_t* g = cairo_pattern_create_linear(0, 14, 0, 600);
    cairo_pattern_add_color_stop_rgb(g, 0, kPanelTop.r, kPanelTop.g, kPanelTop.b);
    cairo_pattern_add_color_stop_rgb(g, 1, kPanelBottom.r, kPanelBottom.g, kPanelBottom.b);
    return g;
}

// ---- parts -----------------------------------------------------------
inline void screw(cairo_t* cr, double x, double y, double r)
{
    cairo_new_path(cr);
    cairo_pattern_t* g = cairo_pattern_create_radial(x - r * 0.4, y - r * 0.4, r * 0.1, x, y, r);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.55, 0.50, 0.42);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.16, 0.13, 0.10);
    cairo_arc(cr, x, y, r, 0, 2 * M_PI);
    cairo_set_source(cr, g);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(g);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.65);
    cairo_set_line_width(cr, 0.6);
    cairo_stroke(cr);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.7);
    cairo_set_line_width(cr, r * 0.26);
    cairo_move_to(cr, x - r * 0.6, y - r * 0.15);
    cairo_line_to(cr, x + r * 0.6, y + r * 0.15);
    cairo_stroke(cr);
}

// Bronze knob with a conical skirt and a cream pointer.
inline void knob(cairo_t* cr, double cx, double cy, double r, double norm)
{
    const double a = knob_angle(norm);

    cairo_new_path(cr);
    cairo_pattern_t* sh = cairo_pattern_create_radial(cx + r * 0.14, cy + r * 0.20, r * 0.75,
                                                      cx + r * 0.14, cy + r * 0.20, r * 1.3);
    cairo_pattern_add_color_stop_rgba(sh, 0, 0, 0, 0, 0.50);
    cairo_pattern_add_color_stop_rgba(sh, 1, 0, 0, 0, 0.0);
    cairo_arc(cr, cx + r * 0.14, cy + r * 0.20, r * 1.3, 0, 2 * M_PI);
    cairo_set_source(cr, sh);
    cairo_fill(cr);
    cairo_pattern_destroy(sh);

    cairo_new_path(cr);
    cairo_arc(cr, cx, cy, r, 0, 2 * M_PI);
    cairo_pattern_t* sk = cairo_pattern_create_linear(cx - r * 0.8, cy - r, cx + r, cy + r);
    cairo_pattern_add_color_stop_rgb(sk, 0, 0.62, 0.36, 0.18);
    cairo_pattern_add_color_stop_rgb(sk, 0.45, 0.34, 0.18, 0.08);
    cairo_pattern_add_color_stop_rgb(sk, 1, 0.14, 0.07, 0.03);
    cairo_set_source(cr, sk);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(sk);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.85);
    cairo_set_line_width(cr, r * 0.05);
    cairo_stroke(cr);

    cairo_new_path(cr);
    cairo_arc(cr, cx, cy, r * 0.84, 0, 2 * M_PI);
    cairo_pattern_t* f = cairo_pattern_create_radial(cx - r * 0.32, cy - r * 0.38, r * 0.05,
                                                     cx, cy, r * 0.85);
    cairo_pattern_add_color_stop_rgb(f, 0, 0.72, 0.44, 0.22);
    cairo_pattern_add_color_stop_rgb(f, 0.55, 0.38, 0.20, 0.09);
    cairo_pattern_add_color_stop_rgb(f, 1, 0.18, 0.09, 0.04);
    cairo_set_source(cr, f);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(f);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.7);
    cairo_set_line_width(cr, r * 0.03);
    cairo_stroke(cr);

    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_width(cr, r * 0.11);
    set(cr, kCream);
    cairo_move_to(cr, cx + r * 0.18 * cos(a), cy + r * 0.18 * sin(a));
    cairo_line_to(cr, cx + r * 0.97 * cos(a), cy + r * 0.97 * sin(a));
    cairo_stroke(cr);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
}

// Three-position lever switch.
inline void lever3(cairo_t* cr, double cx, double cy, int pos)
{
    const double w = 18.0, h = 50.0;
    cairo_new_path(cr);
    rounded_rect(cr, cx - w / 2, cy - h / 2, w, h, w / 2, w / 2, w / 2, w / 2);
    cairo_set_source_rgb(cr, 0.055, 0.050, 0.045);
    cairo_fill_preserve(cr);
    cairo_set_source_rgba(cr, 1, 1, 1, 0.22);
    cairo_set_line_width(cr, 0.8);
    cairo_stroke(cr);

    cairo_set_source_rgba(cr, 0, 0, 0, 0.55);
    cairo_set_line_width(cr, 0.8);
    for (int i = 0; i < 3; ++i) {
        const double y = cy + (i - 1) * 15.0;
        cairo_move_to(cr, cx - 2.5, y);
        cairo_line_to(cr, cx + 2.5, y);
    }
    cairo_stroke(cr);

    const double y = cy + (pos - 1) * 15.0;
    cairo_pattern_t* g = cairo_pattern_create_linear(cx - 7, y - 7, cx + 7, y + 7);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.96, 0.86, 0.66);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.34, 0.20, 0.10);
    cairo_new_path(cr);
    cairo_arc(cr, cx, y, 7.0, 0, 2 * M_PI);
    cairo_set_source(cr, g);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(g);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.55);
    cairo_set_line_width(cr, 0.7);
    cairo_stroke(cr);
    cairo_new_path(cr);
    cairo_arc(cr, cx - 2.0, y - 2.4, 2.0, 0, 2 * M_PI);
    cairo_set_source_rgba(cr, 1, 1, 1, 0.65);
    cairo_fill(cr);
}

// Two-position lever for EFFECT ORDER.
inline void lever2(cairo_t* cr, double cx, double cy, int pos)
{
    const double w = 16.0, h = 34.0;
    cairo_new_path(cr);
    rounded_rect(cr, cx - w / 2, cy - h / 2, w, h, w / 2, w / 2, w / 2, w / 2);
    cairo_set_source_rgb(cr, 0.055, 0.050, 0.045);
    cairo_fill_preserve(cr);
    cairo_set_source_rgba(cr, 1, 1, 1, 0.22);
    cairo_set_line_width(cr, 0.8);
    cairo_stroke(cr);

    cairo_set_source_rgba(cr, 0, 0, 0, 0.55);
    cairo_set_line_width(cr, 0.8);
    for (int i = 0; i < 2; ++i) {
        const double y = cy + (i == 0 ? -7.0 : 7.0);
        cairo_move_to(cr, cx - 2.5, y);
        cairo_line_to(cr, cx + 2.5, y);
    }
    cairo_stroke(cr);

    const double y = cy + (pos == 0 ? -7.0 : 7.0);
    cairo_pattern_t* g = cairo_pattern_create_linear(cx - 7, y - 7, cx + 7, y + 7);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.96, 0.86, 0.66);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.34, 0.20, 0.10);
    cairo_new_path(cr);
    cairo_arc(cr, cx, y, 6.0, 0, 2 * M_PI);
    cairo_set_source(cr, g);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(g);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.55);
    cairo_set_line_width(cr, 0.7);
    cairo_stroke(cr);
}

inline void footswitch(cairo_t* cr, double cx, double cy)
{
    const double rn = 19;
    cairo_new_path(cr);
    for (int i = 0; i < 6; ++i) {
        const double t = M_PI / 6 + i * M_PI / 3;
        if (i == 0) cairo_move_to(cr, cx + rn * cos(t), cy + rn * sin(t));
        else        cairo_line_to(cr, cx + rn * cos(t), cy + rn * sin(t));
    }
    cairo_close_path(cr);
    cairo_pattern_t* g = cairo_pattern_create_linear(cx - rn, cy - rn, cx + rn, cy + rn);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.62, 0.50, 0.34);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.20, 0.15, 0.10);
    cairo_set_source(cr, g);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(g);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.6);
    cairo_set_line_width(cr, 0.8);
    cairo_stroke(cr);
    cairo_arc(cr, cx, cy, 13.5, 0, 2 * M_PI);
    cairo_set_source_rgb(cr, 0.30, 0.24, 0.17);
    cairo_fill(cr);
    cairo_pattern_t* p = cairo_pattern_create_radial(cx - 3, cy - 4, 1, cx, cy, 10);
    cairo_pattern_add_color_stop_rgb(p, 0, 1.0, 0.96, 0.86);
    cairo_pattern_add_color_stop_rgb(p, 0.5, 0.74, 0.58, 0.38);
    cairo_pattern_add_color_stop_rgb(p, 1, 0.36, 0.25, 0.14);
    cairo_arc(cr, cx, cy, 9.5, 0, 2 * M_PI);
    cairo_set_source(cr, p);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(p);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.5);
    cairo_stroke(cr);
}

inline void led(cairo_t* cr, double cx, double cy, bool lit)
{
    cairo_new_path(cr);
    cairo_arc(cr, cx, cy, 5.5, 0, 2 * M_PI);
    cairo_set_source_rgb(cr, 0.16, 0.13, 0.10);
    cairo_fill(cr);
    if (lit) {
        cairo_pattern_t* glow = cairo_pattern_create_radial(cx, cy, 2, cx, cy, 15);
        cairo_pattern_add_color_stop_rgba(glow, 0, 1.0, 0.52, 0.14, 0.60);
        cairo_pattern_add_color_stop_rgba(glow, 1, 1.0, 0.52, 0.14, 0.0);
        cairo_arc(cr, cx, cy, 15, 0, 2 * M_PI);
        cairo_set_source(cr, glow);
        cairo_fill(cr);
        cairo_pattern_destroy(glow);
    }
    cairo_pattern_t* g = cairo_pattern_create_radial(cx - 1.2, cy - 1.4, 0.5, cx, cy, 4.2);
    if (lit) {
        cairo_pattern_add_color_stop_rgb(g, 0, 1.0, 0.95, 0.75);
        cairo_pattern_add_color_stop_rgb(g, 0.4, 1.0, 0.58, 0.13);
        cairo_pattern_add_color_stop_rgb(g, 1, 0.62, 0.18, 0.02);
    } else {
        cairo_pattern_add_color_stop_rgb(g, 0, 0.38, 0.24, 0.12);
        cairo_pattern_add_color_stop_rgb(g, 1, 0.12, 0.07, 0.03);
    }
    cairo_arc(cr, cx, cy, 4.2, 0, 2 * M_PI);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
}

inline void button(cairo_t* cr, double cx, double cy, double r, bool pressed)
{
    const double off = pressed ? 1.2 : 0.0;
    cairo_pattern_t* sh = cairo_pattern_create_radial(cx + 2, cy + 3, r * 0.8,
                                                      cx + 2, cy + 3, r * 1.5);
    cairo_pattern_add_color_stop_rgba(sh, 0, 0, 0, 0, 0.50);
    cairo_pattern_add_color_stop_rgba(sh, 1, 0, 0, 0, 0.0);
    cairo_arc(cr, cx + 2, cy + 3, r * 1.5, 0, 2 * M_PI);
    cairo_set_source(cr, sh);
    cairo_fill(cr);
    cairo_pattern_destroy(sh);

    cairo_arc(cr, cx, cy, r, 0, 2 * M_PI);
    cairo_pattern_t* ring = cairo_pattern_create_linear(cx - r, cy - r, cx + r, cy + r);
    cairo_pattern_add_color_stop_rgb(ring, 0, 0.72, 0.58, 0.38);
    cairo_pattern_add_color_stop_rgb(ring, 1, 0.22, 0.16, 0.10);
    cairo_set_source(cr, ring);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(ring);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.6);
    cairo_set_line_width(cr, 0.8);
    cairo_stroke(cr);

    cairo_arc(cr, cx, cy + off, r * 0.66, 0, 2 * M_PI);
    cairo_pattern_t* top = cairo_pattern_create_radial(cx - r * 0.25, cy - r * 0.3 + off,
                                                       0.5, cx, cy + off, r * 0.75);
    if (pressed) {
        cairo_pattern_add_color_stop_rgb(top, 0, 0.42, 0.32, 0.21);
        cairo_pattern_add_color_stop_rgb(top, 1, 0.16, 0.12, 0.08);
    } else {
        cairo_pattern_add_color_stop_rgb(top, 0, 1.0, 0.92, 0.74);
        cairo_pattern_add_color_stop_rgb(top, 1, 0.42, 0.30, 0.18);
    }
    cairo_set_source(cr, top);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(top);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.5);
    cairo_stroke(cr);
}

// ---- layers ----------------------------------------------------------
enum Layer {
    kLayerBody      = 1 << 0,
    kLayerKnobs     = 1 << 1,
    kLayerSmall     = 1 << 2,
    kLayerSelectors = 1 << 3,
    kLayerLed       = 1 << 4,
    kLayerButtons   = 1 << 5,
    kLayerAll       = 0xffff
};

inline double norm(const State& s, int p)
{
    for (const Control& c : kControls)
        if (c.param == p && c.max > c.min)
            return (s.value[p] - c.min) / (c.max - c.min);
    return 0.0;
}

inline void spark(cairo_t* cr, double cx, double cy, double s)
{
    // Two crossed flint strokes and a few sparks.
    set(cr, kCopper, 0.9);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_width(cr, 1.6);
    cairo_move_to(cr, cx - 18 * s, cy + 8 * s);
    cairo_line_to(cr, cx + 4 * s, cy - 12 * s);
    cairo_stroke(cr);
    cairo_set_line_width(cr, 1.2);
    cairo_move_to(cr, cx - 6 * s, cy - 10 * s);
    cairo_line_to(cr, cx + 14 * s, cy + 6 * s);
    cairo_stroke(cr);
    set(cr, kCopperLight);
    for (int i = 0; i < 3; ++i) {
        const double a = -0.5 + i * 0.55;
        cairo_arc(cr, cx + (18 + i * 5) * s * cos(a), cy - (14 + i * 3) * s * sin(a),
                  1.2 * s, 0, 2 * M_PI);
        cairo_fill(cr);
    }
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
}

inline void draw(cairo_t* cr, const State& s, unsigned layers = kLayerAll)
{
    if (layers & kLayerBody) {
        // enclosure
        cairo_new_path(cr);
        cairo_pattern_t* g = body_gradient();
        rounded_rect(cr, 1, 1, W - 2, H - 2, 10, 10, 10, 10);
        cairo_set_source(cr, g);
        cairo_fill_preserve(cr);
        cairo_pattern_destroy(g);
        cairo_set_source_rgba(cr, 0, 0, 0, 0.55);
        cairo_set_line_width(cr, 1.5);
        cairo_stroke(cr);
        rounded_rect(cr, 3, 3, W - 6, H - 6, 8, 8, 8, 8);
        cairo_set_source_rgba(cr, 1, 1, 1, 0.22);
        cairo_set_line_width(cr, 1.0);
        cairo_stroke(cr);

        // faceplate
        rounded_rect(cr, 14, 14, W - 28, 586, 5, 5, 5, 5);
        cairo_pattern_t* pg = panel_gradient();
        cairo_set_source(cr, pg);
        cairo_fill_preserve(cr);
        cairo_pattern_destroy(pg);
        cairo_set_source_rgba(cr, 0, 0, 0, 0.5);
        cairo_set_line_width(cr, 1.1);
        cairo_stroke(cr);
        rounded_rect(cr, 17, 17, W - 34, 580, 4, 4, 4, 4);
        cairo_set_source_rgba(cr, 0.78, 0.48, 0.23, 0.45);
        cairo_set_line_width(cr, 0.9);
        cairo_stroke(cr);

        // subtle brushed lines
        set(cr, kCopper, 0.045);
        cairo_set_line_width(cr, 0.4);
        for (int i = 0; i < 22; ++i) {
            const double y = 28 + i * 25.0;
            cairo_move_to(cr, 22, y);
            cairo_line_to(cr, W - 22, y);
        }
        cairo_stroke(cr);

        // corner screws
        for (int i = 0; i < 4; ++i)
            screw(cr, i & 1 ? W - 26 : 26, i & 2 ? 582 : 26, 4.2);

        // header
        spark(cr, W / 2, 45, 1.0);
        text(cr, "TINDERBOX", W / 2, 84, 31, kCream, kCenter, true,
             "DejaVu Sans Condensed", 0.0, 235.0);
        text(cr, "tremolo & reverb", W / 2, 101, 8.0, kCopperLight, kCenter, true,
             "DejaVu Sans", 0.0, 120.0);

        // Live Edit strip
        rounded_rect(cr, 20, 124, W - 40, 74, 4, 4, 4, 4);
        set(cr, kInk, 0.55);
        cairo_fill_preserve(cr);
        set(cr, kCopper, 0.55);
        cairo_set_line_width(cr, 0.7);
        cairo_stroke(cr);
        text(cr, "L I V E   E D I T", 32, 137, 6.0, kCopperLight, kLeft, true,
             "DejaVu Sans", 0.0, 0.0);

        // legends
        text(cr, "INTENSITY", X_LARGE[0], Y_LARGE[0] + R_LARGE + 15, 9.5, kCream, kCenter, true,
             "DejaVu Sans Condensed", 0.0, 82.0);
        text(cr, "MIX", X_LARGE[2], Y_LARGE[0] + R_LARGE + 15, 9.5, kCream, kCenter, true,
             "DejaVu Sans Condensed", 0.0, 50.0);
        text(cr, "DECAY", X_LARGE[1], Y_LARGE[1] + R_LARGE + 15, 9.5, kCream, kCenter, true,
             "DejaVu Sans Condensed", 0.0, 60.0);
        text(cr, "SPEED", X_LARGE[0], Y_LARGE[2] + R_LARGE + 12, 9.5, kCream, kCenter, true,
             "DejaVu Sans Condensed", 0.0, 60.0);
        text(cr, "COLOR", X_LARGE[2], Y_LARGE[2] + R_LARGE + 12, 9.5, kCream, kCenter, true,
             "DejaVu Sans Condensed", 0.0, 60.0);

        // selector legends and positions
        text(cr, "TREMOLO", 85.0, 326, 7.5, kCopperLight, kCenter, true,
             "DejaVu Sans", 0.0, 62.0);
        text(cr, "REVERB", 235.0, 326, 7.5, kCopperLight, kCenter, true,
             "DejaVu Sans", 0.0, 62.0);
        static const char* const trem_leg[3] = { "'61 harm", "'63 tube", "'65 photo" };
        static const char* const rev_leg[3]  = { "'60s", "'70s", "'80s" };
        for (int i = 0; i < 3; ++i) {
            const double y = Y_SEL + (i - 1) * 15.0 + 2.5;
            text(cr, trem_leg[i], 100.0, y, 5.8, kSoft, kLeft, true,
                 "DejaVu Sans", 0.0, 30.0);
            text(cr, rev_leg[i], 251.0, y, 5.8, kSoft, kLeft, true,
                 "DejaVu Sans", 0.0, 30.0);
        }

        // secondary labels
        static const char* const small_leg[4] = { "TREM BOOST", "PRE-DELAY", "REV BOOST", "ORDER" };
        for (int i = 0; i < 4; ++i)
            text(cr, small_leg[i], X_SMALL[i], Y_SMALL + R_SMALL + 12, 6.2, kCream,
                 kCenter, true, "DejaVu Sans", 0.0, 52.0);
        text(cr, "R>T", X_SMALL[3] - 19, Y_SMALL - 6, 5.0, kSoft, kRight, true,
             "DejaVu Sans", 0.0, 0.0);
        text(cr, "T>R", X_SMALL[3] - 19, Y_SMALL + 9, 5.0, kSoft, kRight, true,
             "DejaVu Sans", 0.0, 0.0);

        // LED and footswitch wells, LED legends
        text(cr, "TREMOLO ON", LED_TREM_X, 500, 6.8, kCream, kCenter, true,
             "DejaVu Sans", 0.0, 74.0);
        text(cr, "REVERB ON", LED_REV_X, 500, 6.8, kCream, kCenter, true,
             "DejaVu Sans", 0.0, 74.0);
        for (int i = 0; i < 2; ++i) {
            cairo_arc(cr, FOOT_X[i], Y_FOOT, 21.0, 0, 2 * M_PI);
            set(cr, kInk, 0.75);
            cairo_fill(cr);
            cairo_arc(cr, (i == 0 ? LED_TREM_X : LED_REV_X), Y_LED, 7.0, 0, 2 * M_PI);
            set(cr, kInk, 0.8);
            cairo_fill(cr);
        }
        cairo_arc(cr, LED_BYP_X, Y_LED_BYP, 6.0, 0, 2 * M_PI);
        set(cr, kInk, 0.8);
        cairo_fill(cr);

        text(cr, "TAP", TAP_X, TAP_Y + R_TAP + 12, 6.5, kCream, kCenter, true,
             "DejaVu Sans", 0.0, 26.0);
        text(cr, "BYPASS", BYP_X, BYP_Y + R_BYP + 11, 6.0, kCream, kCenter, true,
             "DejaVu Sans", 0.0, 40.0);

        // The TAP and host-bypass caps are static in the background so the
        // modgui (which has no tap control) still shows them.
        button(cr, TAP_X, TAP_Y, R_TAP, false);
        button(cr, BYP_X, BYP_Y, R_BYP, false);

        // maker line, baked from Bitcount Grid Double
        set(cr, kCream, 0.85);
        tb_brand::draw(cr, W / 2, 612, 12.0);
    }

    if (layers & kLayerKnobs) {
        for (const Control& c : kControls)
            if (c.kind == kKnob && c.r > 20.0)
                knob(cr, c.x, c.y, c.r, norm(s, c.param));
    }
    if (layers & kLayerSmall) {
        for (const Control& c : kControls)
            if (c.kind == kKnob && c.r <= 20.0)
                knob(cr, c.x, c.y, c.r, norm(s, c.param));
    }
    if (layers & kLayerSelectors) {
        for (const Control& c : kControls) {
            if (c.kind != kSelector)
                continue;
            if (c.param == P_ORDER)
                lever2(cr, c.x, c.y, static_cast<int>(s.value[c.param] + 0.5f));
            else
                lever3(cr, c.x, c.y, static_cast<int>(s.value[c.param] + 0.5f));
        }
    }
    if (layers & kLayerLed) {
        led(cr, LED_TREM_X, Y_LED, s.value[P_TREM_ON] > 0.5f);
        led(cr, LED_REV_X, Y_LED, s.value[P_REV_ON] > 0.5f);
        led(cr, LED_BYP_X, Y_LED_BYP, s.value[P_BYPASS] < 0.5f);
    }
    if (layers & kLayerButtons) {
        footswitch(cr, FOOT_X[0], Y_FOOT);
        footswitch(cr, FOOT_X[1], Y_FOOT);

    }
}

} // namespace tb_art
