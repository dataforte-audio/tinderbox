/*
 * Renders the modgui images for Tinderbox from the same cairo artwork as
 * the plugin UI (plugins/Tinderbox/Artwork.hpp).
 *
 *   render_modgui <outdir>            modgui images, icon.html, stylesheet.css
 *                                     and modgui.ttl (positions come from the
 *                                     artwork's control layout)
 *   render_modgui --preview <file> [scale [v0 v1 ...]]
 *                                     full pedal; optional parameter values
 *                                     in parameter order (default: defaults)
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "../plugins/Tinderbox/Artwork.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>

using namespace tb_art;

static constexpr double CSS_SCALE = 0.8;
static constexpr double IMG_SCALE = 2.0;
static constexpr int KNOB_FRAMES = 61;
static constexpr double FOOT_BOX = 100.0;
static constexpr double FOOT_FILM_Y = 535.0;
static constexpr double BYPASS_BOX = 40.0;
static constexpr double BYPASS_LED_BOX = 30.0;

static bool g_fractional = false;

static std::string px(double design)
{
    const double v = design * CSS_SCALE;
    if (std::fabs(v - std::round(v)) > 1e-6) {
        std::fprintf(stderr, "error: CSS value %g px is not a whole pixel\n", v);
        g_fractional = true;
    }
    char b[32];
    std::snprintf(b, sizeof b, "%gpx", design * CSS_SCALE);
    return b;
}

static std::string place(double x, double y, double box)
{
    return "left: " + px(x - box / 2) + "; top: " + px(y - box / 2) +
           "; width: " + px(box) + "; height: " + px(box) + ";";
}

static std::string film(const char* img, int frames, double box)
{
    return std::string("background-image: url(/resources/") + img +
           "{{{ns}}}); background-repeat: no-repeat; background-size: " +
           px(box * frames) + " " + px(box) + ";";
}

static bool write_text(const std::string& path, const std::string& body)
{
    std::ofstream f(path);
    f << body;
    std::printf("wrote %s\n", path.c_str());
    return bool(f);
}

static const char* kJacks = R"(    <div class="mod-pedal-input">
        {{#effect.ports.audio.input}}
        <div class="mod-input mod-input-disconnected" title="{{name}}" mod-role="input-audio-port" mod-port-symbol="{{symbol}}">
            <div class="mod-pedal-input-image"></div>
        </div>
        {{/effect.ports.audio.input}}
        {{#effect.ports.midi.input}}
        <div class="mod-input mod-input-disconnected" title="{{name}}" mod-role="input-midi-port" mod-port-symbol="{{symbol}}">
            <div class="mod-pedal-input-image"></div>
        </div>
        {{/effect.ports.midi.input}}
        {{#effect.ports.cv.input}}
        <div class="mod-input mod-input-disconnected" title="{{name}}" mod-role="input-cv-port" mod-port-symbol="{{symbol}}">
            <div class="mod-pedal-input-image"></div>
        </div>
        {{/effect.ports.cv.input}}
    </div>
    <div class="mod-pedal-output">
        {{#effect.ports.audio.output}}
        <div class="mod-output mod-output-disconnected" title="{{name}}" mod-role="output-audio-port" mod-port-symbol="{{symbol}}">
            <div class="mod-pedal-output-image"></div>
        </div>
        {{/effect.ports.audio.output}}
        {{#effect.ports.midi.output}}
        <div class="mod-output mod-output-disconnected" title="{{name}}" mod-role="output-midi-port" mod-port-symbol="{{symbol}}">
            <div class="mod-pedal-output-image"></div>
        </div>
        {{/effect.ports.midi.output}}
        {{#effect.ports.cv.output}}
        <div class="mod-output mod-output-disconnected" title="{{name}}" mod-role="output-cv-port" mod-port-symbol="{{symbol}}">
            <div class="mod-pedal-output-image"></div>
        </div>
        {{/effect.ports.cv.output}}
    </div>
)";

static const char* kind_class(const Control& c)
{
    if (c.kind == kFootswitch) return "tb-foot";
    if (c.kind == kSelector) return c.max > 1.0 ? "tb-sel3" : "tb-sel2";
    if (c.kind == kKnob) return c.r > 20.0 ? "tb-knob" : "tb-small";
    return "tb-btn";
}

static std::string kind_image(const Control& c, int& frames, double& box)
{
    if (c.kind == kFootswitch) { frames = 2; box = FOOT_BOX; return "foot.png"; }
    if (c.kind == kSelector) {
        frames = c.max > 1.0 ? 3 : 2;
        box = c.max > 1.0 ? BOX_SEL : 40.0;
        return c.max > 1.0 ? "sel3.png" : "sel2.png";
    }
    if (c.kind == kKnob) {
        frames = KNOB_FRAMES;
        box = c.r > 20.0 ? BOX_LARGE : BOX_SMALL;
        return c.r > 20.0 ? "knob.png" : "smallknob.png";
    }
    frames = 2; box = 40.0;
    return "button.png";
}

static double kind_y(const Control& c)
{
    return c.kind == kFootswitch ? FOOT_FILM_Y : c.y;
}

static bool write_modgui_text(const std::string& dir)
{
    std::string html =
        "<div class=\"mod-pedal tb-pedal\">\n"
        "    <div mod-role=\"drag-handle\" class=\"mod-drag-handle\"></div>\n";
    for (const Control& c : kControls) {
        if (c.kind == kTap || c.param == P_BYPASS)
            continue;
        int frames;
        double box;
        const std::string img = kind_image(c, frames, box);
        (void)img;
        html += std::string("    <div class=\"") + kind_class(c) + " tb-" + c.symbol +
                "\" mod-role=\"input-control-port\" mod-port-symbol=\"" + c.symbol +
                "\" mod-widget=\"film\"></div>\n";
    }
    html +=
        "    <div class=\"tb-bypassled mod-light\" mod-role=\"bypass-light\"></div>\n"
        "    <div class=\"tb-bypass\" mod-role=\"bypass\"></div>\n";
    html += kJacks;
    html += "</div>\n";

    std::string css = "/* generated by tools/render_modgui.cpp from Artwork.hpp -- do not edit */\n";
    css += ".tb-pedal { position: relative; width: " + px(W) + "; height: " + px(H) +
           "; background-image: url(/resources/pedal.png{{{ns}}}); background-size: " +
           px(W) + " " + px(H) + "; background-repeat: no-repeat; }\n";
    // mod-ui lays an invisible .mod-drag-handle over the whole pedal with
    // z-index 20, so our controls must sit above it.
    css += ".tb-pedal .tb-knob, .tb-pedal .tb-small, .tb-pedal .tb-sel3, .tb-pedal .tb-sel2,"
           " .tb-pedal .tb-foot, .tb-pedal .tb-btn, .tb-pedal .tb-bypassled,"
           " .tb-pedal .tb-bypass { position: absolute; cursor: pointer; z-index: 30; }\n";

    for (const Control& c : kControls) {
        if (c.kind == kTap || c.param == P_BYPASS)
            continue;
        int frames;
        double box;
        const std::string img = kind_image(c, frames, box);
        css += std::string(".tb-pedal .tb-") + c.symbol + " { " +
               place(c.x, kind_y(c), box) + " " + film(img.c_str(), frames, box) + " }\n";
    }

    // bypass light: out-specify mod-ui's own .mod-pedal .mod-light.on/.off
    css += ".mod-pedal.tb-pedal .tb-bypassled { " + place(LED_BYP_X, Y_LED_BYP, BYPASS_LED_BOX) +
           " " + film("led.png", 2, BYPASS_LED_BOX) + " background-position: 0px 0px; }\n";
    css += ".mod-pedal.tb-pedal .tb-bypassled.off { background-position: 0px 0px; }\n";
    css += ".mod-pedal.tb-pedal .tb-bypassled.on { background-position: -" +
           px(BYPASS_LED_BOX) + " 0px; }\n";
    css += ".tb-pedal .tb-bypass { " + place(BYP_X, BYP_Y, BYPASS_BOX) +
           " border-radius: 50%; cursor: pointer; }\n";
    css += ".tb-pedal .mod-pedal-input, .tb-pedal .mod-pedal-output { top: " + px(300) + "; }\n";

    const std::string ttl =
        "@prefix modgui: <http://moddevices.com/ns/modgui#> .\n"
        "@prefix lv2:    <http://lv2plug.in/ns/lv2core#> .\n\n"
        "<http://dataforte.net/plugins/tinderbox>\n"
        "    modgui:gui [\n"
        "        modgui:resourcesDirectory <modgui> ;\n"
        "        modgui:iconTemplate <modgui/icon.html> ;\n"
        "        modgui:stylesheet <modgui/stylesheet.css> ;\n"
        "        modgui:screenshot <modgui/screenshot.png> ;\n"
        "        modgui:thumbnail <modgui/thumbnail.png> ;\n"
        "        modgui:brand \"Dataforte\" ;\n"
        "        modgui:label \"Tinderbox\" ;\n"
        "    ] .\n";

    return write_text(dir + "/icon.html", html) &&
           write_text(dir + "/stylesheet.css", css) &&
           write_text(dir + "/modgui.ttl", ttl);
}

static bool save(cairo_surface_t* s, const std::string& path)
{
    if (cairo_surface_write_to_png(s, path.c_str()) != CAIRO_STATUS_SUCCESS) {
        std::fprintf(stderr, "cannot write %s\n", path.c_str());
        return false;
    }
    std::printf("wrote %s (%dx%d)\n", path.c_str(),
                cairo_image_surface_get_width(s), cairo_image_surface_get_height(s));
    return true;
}

static cairo_surface_t* surface(double w, double h, double scale, cairo_t** cr)
{
    cairo_surface_t* s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32,
                                                    (int)std::lround(w * scale),
                                                    (int)std::lround(h * scale));
    *cr = cairo_create(s);
    cairo_scale(*cr, scale, scale);
    return s;
}

static bool pedal(const std::string& path, unsigned layers, double scale, const State& st = State())
{
    cairo_t* cr;
    cairo_surface_t* s = surface(W, H, scale, &cr);
    draw(cr, st, layers);
    cairo_destroy(cr);
    const bool ok = save(s, path);
    cairo_surface_destroy(s);
    return ok;
}

template <typename F>
static bool strip(const std::string& path, int frames, double box_w, double box_h,
                  double scale, F fn)
{
    cairo_t* cr;
    cairo_surface_t* s = surface(box_w * frames, box_h, scale, &cr);
    for (int i = 0; i < frames; ++i) {
        cairo_save(cr);
        cairo_translate(cr, i * box_w + box_w / 2, box_h / 2);
        fn(cr, i);
        cairo_restore(cr);
    }
    cairo_destroy(cr);
    const bool ok = save(s, path);
    cairo_surface_destroy(s);
    return ok;
}

int main(int argc, char** argv)
{
    if (argc >= 3 && std::string(argv[1]) == "--preview") {
        const double scale = argc >= 4 ? std::atof(argv[3]) : 1.0;
        State st;
        for (int i = 4; i < argc && i - 4 < P_COUNT; ++i)
            st.value[i - 4] = static_cast<float>(std::atof(argv[i]));
        return pedal(argv[2], kLayerAll, scale, st) ? 0 : 1;
    }
    if (argc != 2) {
        std::fprintf(stderr, "usage: %s <outdir> | --preview <file.png> [scale [values...]]\n", argv[0]);
        return 1;
    }
    const std::string dir = argv[1];
    const double sc = CSS_SCALE * IMG_SCALE;
    bool ok = true;

    ok &= pedal(dir + "/pedal.png", kLayerBody, sc);

    ok &= strip(dir + "/knob.png", KNOB_FRAMES, BOX_LARGE, BOX_LARGE, sc, [](cairo_t* cr, int i) {
        knob(cr, 0, 0, R_LARGE, i / double(KNOB_FRAMES - 1));
    });
    ok &= strip(dir + "/smallknob.png", KNOB_FRAMES, BOX_SMALL, BOX_SMALL, sc, [](cairo_t* cr, int i) {
        knob(cr, 0, 0, R_SMALL, i / double(KNOB_FRAMES - 1));
    });
    ok &= strip(dir + "/sel3.png", 3, BOX_SEL, BOX_SEL, sc, [](cairo_t* cr, int i) {
        lever3(cr, 0, 0, i);
    });
    ok &= strip(dir + "/sel2.png", 2, 40.0, 40.0, sc, [](cairo_t* cr, int i) {
        lever2(cr, 0, 0, i);
    });

    // Footswitch + LED film: the LED sits 25 units above the switch, so
    // one strip can animate both from the on/off parameter.
    ok &= strip(dir + "/foot.png", 2, FOOT_BOX, FOOT_BOX, sc, [](cairo_t* cr, int i) {
        led(cr, 0, -20.0, i == 1);
        footswitch(cr, 0, 20.0);
    });
    ok &= strip(dir + "/led.png", 2, BYPASS_LED_BOX, BYPASS_LED_BOX, sc, [](cairo_t* cr, int i) {
        led(cr, 0, 0, i == 1);
    });

    ok &= pedal(dir + "/screenshot.png", kLayerAll, CSS_SCALE);
    ok &= pedal(dir + "/thumbnail.png", kLayerAll, CSS_SCALE * 0.3);

    ok &= write_modgui_text(dir);
    if (g_fractional) {
        std::fprintf(stderr, "error: fix the layout in Artwork.hpp (positions must snap to "
                             "1.25 design units)\n");
        return 1;
    }
    return ok ? 0 : 1;
}
