/*
 * Tinderbox - tremolo and reverb
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef DISTRHO_PLUGIN_INFO_H_INCLUDED
#define DISTRHO_PLUGIN_INFO_H_INCLUDED

#define DISTRHO_PLUGIN_BRAND   "Dataforte"
#define DISTRHO_PLUGIN_NAME    "Tinderbox"
#define DISTRHO_PLUGIN_URI     "http://dataforte.net/plugins/tinderbox"
#define DISTRHO_PLUGIN_CLAP_ID "net.dataforte.tinderbox"

#define DISTRHO_PLUGIN_BRAND_ID  Dfte
#define DISTRHO_PLUGIN_UNIQUE_ID Tnbx

#define DISTRHO_PLUGIN_HAS_UI          1
#define DISTRHO_PLUGIN_IS_RT_SAFE      1
#define DISTRHO_PLUGIN_NUM_INPUTS      2
#define DISTRHO_PLUGIN_NUM_OUTPUTS     2
#define DISTRHO_PLUGIN_WANT_PROGRAMS   1
#define DISTRHO_PLUGIN_WANT_MIDI_INPUT 1
#define DISTRHO_PLUGIN_USES_MODGUI        1
#define DISTRHO_PLUGIN_USES_CUSTOM_MODGUI 1

#define DISTRHO_PLUGIN_LV2_CATEGORY    "lv2:ModulatorPlugin"
#define DISTRHO_PLUGIN_VST3_CATEGORIES "Fx|Modulation|Stereo"
#define DISTRHO_PLUGIN_CLAP_FEATURES   "audio-effect", "modulation", "reverb", "stereo"

#define DISTRHO_UI_USE_CAIRO       1
#define DISTRHO_UI_USER_RESIZABLE  1
#define DISTRHO_UI_DEFAULT_WIDTH   320
#define DISTRHO_UI_DEFAULT_HEIGHT  620

// Parameter order matches PortIndex in src/tinderbox.h (the faust-generated
// DSP binds its controls by that enum); bypass is ours.
enum Parameters {
    kParamTremType,
    kParamRevType,
    kParamIntensity,
    kParamSpeed,
    kParamMix,
    kParamColor,
    kParamDecay,
    kParamPredelay,
    kParamTremBoost,
    kParamRevBoost,
    kParamOrder,
    kParamTremOn,
    kParamRevOn,
    kParamTapDiv,
    kParamClockSync,
    kParamClockDiv,
    kParamTempo,
    kParamTrails,
    kParamTap,         // wrapper-only: momentary tap trigger
    kParamBypass,
    kParamCount
};

// The first wrapper-only parameter; everything below it is a Faust control
// except that the DSP may optimise away controls it does not read.
enum { kParamDspCount = kParamTap };

#endif // DISTRHO_PLUGIN_INFO_H_INCLUDED
