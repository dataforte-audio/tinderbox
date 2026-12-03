/*
 * Tinderbox - tremolo and reverb
 * DPF plugin wrapper around the faust-generated DSP class.
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "DistrhoPlugin.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <initializer_list>
#include <vector>
#include <cstdio>
#include <cstdlib>

// Faust/dsp2cc generated DSP (binds controls by PortIndex)
#include "../../src/tb_glue.h"
#include "../../src/tinderbox.h"
#include "../../src/tinderbox.cc"

// Preset table and parameter defaults, generated from presets/tinderbox.json
#include "Presets.hpp"

START_NAMESPACE_DISTRHO

static_assert(preset_data::kParamCount == static_cast<unsigned>(kParamBypass),
              "presets/tinderbox.json parameter list does not match DistrhoPluginInfo.h");

class PluginTinderbox : public Plugin
{
public:
    PluginTinderbox()
        : Plugin(kParamCount, preset_data::kCount, 0),
          fDsp(tinderbox::plugin())
    {
        for (uint32_t i = 0; i < kParamBypass; ++i)
            fParams[i] = preset_data::kDefaults.value[i];
        fParams[kParamBypass] = 0.0f;

        for (uint32_t i = 0; i < kParamDspCount; ++i)
            fDsp->connect_ports(i, &fParams[i], fDsp);

        fDsp->set_samplerate(static_cast<uint32_t>(getSampleRate()), fDsp);
        fDryL.resize(getBufferSize());
        fDryR.resize(getBufferSize());
        fFadeStep = 1.0f / (0.010f * static_cast<float>(getSampleRate()));
    }

    ~PluginTinderbox() override
    {
        if (fDsp->activate_plugin != nullptr)
            fDsp->activate_plugin(false, fDsp);
        fDsp->delete_instance(fDsp);
    }

protected:
    const char* getLabel() const override { return "tinderbox"; }
    const char* getDescription() const override
    {
        return "Tremolo and reverb: three tremolo circuits ('61 harmonic band "
               "splitting, '63 output-tube bias, '65 neon/photocell) and three "
               "reverbs ('60s spring tank, '70s electronic plate, '80s rack hall), "
               "with independent tremolo and reverb switching, effect order, "
               "re-delay, per-side boost/cut, tap tempo and MIDI clock sync. The "
               "control set follows the published Strymon Flint v2 manual; the "
               "circuits and reverbs are original models.";
    }
    const char* getMaker() const override { return "Dataforte"; }
    const char* getHomePage() const override { return "https://github.com/dataforte-audio/tinderbox"; }
    const char* getLicense() const override { return "GPL-2.0-or-later"; }
    uint32_t getVersion() const override { return d_version(0, 10, 0); }
    int64_t getUniqueId() const override { return d_cconst('T', 'n', 'b', 'x'); }

    void initAudioPort(const bool input, const uint32_t index, AudioPort& port) override
    {
        port.groupId = input ? kPortGroupStereo : kPortGroupStereo;
        Plugin::initAudioPort(input, index, port);
        if (input)
        {
            port.symbol = index == 0 ? "in_l" : "in_r";
            port.name   = index == 0 ? "In L" : "In R";
        }
        else
        {
            port.symbol = index == 0 ? "out_l" : "out_r";
            port.name   = index == 0 ? "Out L" : "Out R";
        }
    }

    void initParameter(const uint32_t index, Parameter& p) override
    {
        p.hints = kParameterIsAutomatable;
        p.ranges.min = 0.0f;
        p.ranges.max = 10.0f;

        switch (index)
        {
        case kParamTremType:
            p.hints |= kParameterIsInteger;
            p.name = "TREMOLO TYPE"; p.symbol = "trem_type";
            p.ranges.max = 2.0f;
            setEnum(p, { "'61 harmonic", "'63 tube", "'65 photocell" });
            break;
        case kParamRevType:
            p.hints |= kParameterIsInteger;
            p.name = "REVERB TYPE"; p.symbol = "rev_type";
            p.ranges.max = 2.0f;
            setEnum(p, { "'60s spring", "'70s plate", "'80s hall" });
            break;
        case kParamIntensity: p.name = "INTENSITY"; p.symbol = "intensity"; break;
        case kParamSpeed:     p.name = "SPEED"; p.symbol = "speed"; break;
        case kParamMix:       p.name = "MIX"; p.symbol = "mix"; break;
        case kParamColor:     p.name = "COLOR"; p.symbol = "color"; break;
        case kParamDecay:     p.name = "DECAY"; p.symbol = "decay"; break;
        case kParamPredelay:  p.name = "PRE-DELAY"; p.symbol = "predelay"; break;
        case kParamTremBoost: p.name = "TREMOLO BOOST/CUT"; p.symbol = "trem_boost"; break;
        case kParamRevBoost:  p.name = "REVERB BOOST/CUT"; p.symbol = "rev_boost"; break;
        case kParamOrder:
            p.hints |= kParameterIsInteger;
            p.name = "EFFECT ORDER"; p.symbol = "order";
            p.ranges.max = 1.0f;
            setEnum(p, { "Reverb > Tremolo", "Tremolo > Reverb" });
            break;
        case kParamTremOn:
            p.hints |= kParameterIsInteger;
            p.name = "TREMOLO ON"; p.symbol = "trem_on";
            p.ranges.max = 1.0f;
            setEnum(p, { "Off", "On" });
            break;
        case kParamRevOn:
            p.hints |= kParameterIsInteger;
            p.name = "REVERB ON"; p.symbol = "rev_on";
            p.ranges.max = 1.0f;
            setEnum(p, { "Off", "On" });
            break;
        case kParamTapDiv:
            p.hints |= kParameterIsInteger;
            p.name = "TAP DIVISION"; p.symbol = "tap_div";
            p.ranges.max = 3.0f;
            setEnum(p, { "1/16", "triplet", "1/8", "1/4" });
            break;
        case kParamClockSync:
            p.hints |= kParameterIsInteger;
            p.name = "MIDI CLOCK"; p.symbol = "clock_sync";
            p.ranges.max = 1.0f;
            setEnum(p, { "Off", "On" });
            break;
        case kParamClockDiv:
            p.hints |= kParameterIsInteger;
            p.name = "CLOCK DIVISION"; p.symbol = "clock_div";
            p.ranges.max = 6.0f;
            setEnum(p, { "1/4", "1/3", "1/2", "x1", "x2", "x3", "x4" });
            break;
        case kParamTempo:
            p.name = "TEMPO"; p.symbol = "tempo";
            p.ranges.min = 20.0f; p.ranges.max = 300.0f;
            p.ranges.def = 120.0f;
            break;
        case kParamTrails:
            p.hints |= kParameterIsInteger;
            p.name = "TRAILS"; p.symbol = "trails";
            p.ranges.max = 1.0f;
            setEnum(p, { "Off", "On" });
            break;
        case kParamTap:
            p.hints |= kParameterIsInteger;
            p.name = "TAP"; p.symbol = "tap";
            p.ranges.max = 1.0f;
            break;
        case kParamBypass:
            p.initDesignation(kParameterDesignationBypass);
            break;
        }

        if (index < kParamBypass && index != kParamTempo)
            p.ranges.def = preset_data::kDefaults.value[index];
    }

    void initProgramName(const uint32_t index, String& name) override
    {
        if (index < preset_data::kCount)
            name = preset_data::kEntries[index].name;
    }

    void loadProgram(const uint32_t index) override
    {
        if (index >= preset_data::kCount)
            return;
        for (uint32_t i = 0; i < kParamBypass; ++i)
            fParams[i] = preset_data::kEntries[index].value[i];
    }

    float getParameterValue(const uint32_t index) const override
    {
        return index < kParamCount ? fParams[index] : 0.0f;
    }

    void setParameterValue(const uint32_t index, const float value) override
    {
        if (index >= kParamCount)
            return;
        fParams[index] = value;
        if (index == kParamTap && value > 0.5f)
            tapTempo();
    }

    void activate() override
    {
        if (fDsp->activate_plugin != nullptr)
            fDsp->activate_plugin(true, fDsp);
        fWet = fParams[kParamBypass] > 0.5f ? 0.0f : 1.0f;
        fSeconds = 0.0;
        fLastTap = -1.0;
        fClockTicks = 0;
        fLastClock = -1.0;
    }

    void deactivate() override
    {
        if (fDsp->activate_plugin != nullptr)
            fDsp->activate_plugin(false, fDsp);
    }

    void bufferSizeChanged(const uint32_t newBufferSize) override
    {
        fDryL.resize(newBufferSize);
        fDryR.resize(newBufferSize);
    }

    void sampleRateChanged(const double newSampleRate) override
    {
        fDsp->set_samplerate(static_cast<uint32_t>(newSampleRate), fDsp);
        fFadeStep = 1.0f / (0.010f * static_cast<float>(newSampleRate));
    }

    void run(const float** inputs, float** outputs, const uint32_t frames,
             const MidiEvent* midiEvents, const uint32_t midiEventCount) override
    {
        AVOIDDENORMALS();

        for (uint32_t e = 0; e < midiEventCount; ++e)
            handleMidiEvent(midiEvents[e]);

        const float* const inL = inputs[0];
        const float* const inR = inputs[1];
        float* const outL = outputs[0];
        float* const outR = outputs[1];
        if (frames == 0)
            return;

        const double sr = getSampleRate() > 0.0 ? getSampleRate() : 48000.0;
        const bool bypassed = fParams[kParamBypass] > 0.5f;
        const float target = bypassed ? 0.0f : 1.0f;
        const bool fading = fWet != target;

        if (fading || target == 0.0f)
        {
            std::memcpy(fDryL.data(), inL, sizeof(float) * frames);
            std::memcpy(fDryR.data(), inR, sizeof(float) * frames);
        }

        fDsp->stereo_audio(static_cast<int>(frames),
                           const_cast<float*>(inL), const_cast<float*>(inR),
                           outL, outR, fDsp);

        fSeconds += static_cast<double>(frames) / sr;

        if (!fading && target == 1.0f)
            return;
        if (!fading)
        {
            std::memcpy(outL, fDryL.data(), sizeof(float) * frames);
            std::memcpy(outR, fDryR.data(), sizeof(float) * frames);
            return;
        }
        for (uint32_t i = 0; i < frames; ++i)
        {
            if (fWet < target)
                fWet = std::min(target, fWet + fFadeStep);
            else if (fWet > target)
                fWet = std::max(target, fWet - fFadeStep);
            outL[i] = fDryL[i] + fWet * (outL[i] - fDryL[i]);
            outR[i] = fDryR[i] + fWet * (outR[i] - fDryR[i]);
        }
    }

private:
    // ---- MIDI ----------------------------------------------------------
    void handleMidiEvent(const MidiEvent& ev)
    {
        const uint8_t* const data = ev.size > MidiEvent::kDataSize ? ev.dataExt : ev.data;
        if (data == nullptr || ev.size == 0)
            return;

        if (data[0] == 0xF8u)               // clock tick: 24 per beat
        {
            if (++fClockTicks >= 24)
            {
                fClockTicks = 0;
                if (fLastClock >= 0.0 && fSeconds > fLastClock)
                {
                    const double beat = fSeconds - fLastClock;
                    if (beat > 0.1 && beat < 4.0)
                    {
                        fParams[kParamTempo] = static_cast<float>(60.0 / beat);
                        if (fParams[kParamClockSync] > 0.5f)
                            fLastClock = fSeconds;
                    }
                }
                fLastClock = fSeconds;
            }
            return;
        }
        if (data[0] >= 0xFAu && data[0] <= 0xFCu)   // start / continue / stop
        {
            fClockTicks = 0;
            fLastClock = -1.0;
            return;
        }

        const uint8_t status = data[0] & 0xF0u;
        if (status == 0xB0u && ev.size >= 3)        // control change
        {
            handleCC(data[1], data[2]);
            return;
        }
        if (status == 0xC0u && ev.size >= 2)        // program change
        {
            const uint32_t program = std::min<uint32_t>(data[1], preset_data::kCount - 1);
            loadProgram(program);
        }
    }

    void handleCC(const uint8_t number, const uint8_t value)
    {
        const float x = static_cast<float>(value) / 127.0f;

        switch (number)
        {
        case 10: fParams[kParamTremOn] = value > 0 ? 1.0f : 0.0f; return;
        case 11:
            fParams[kParamTremType] = value <= 3 ? static_cast<float>(value > 0 ? value - 1 : 0)
                                                 : std::min(2.0f, 3.0f * x);
            return;
        case 13: fParams[kParamSpeed] = 10.0f * x; return;
        case 14: fParams[kParamTapDiv] = std::min(3.0f, 4.0f * x); return;
        case 15: fParams[kParamTremBoost] = 10.0f * x; return;
        case 16: fParams[kParamRevOn] = value > 0 ? 1.0f : 0.0f; return;
        case 17:
            fParams[kParamRevType] = value <= 3 ? static_cast<float>(value > 0 ? value - 1 : 0)
                                                : std::min(2.0f, 3.0f * x);
            return;
        case 18: fParams[kParamMix] = 10.0f * x; return;
        case 19: fParams[kParamColor] = 10.0f * x; return;
        case 20: fParams[kParamDecay] = 10.0f * x; return;
        case 21: fParams[kParamPredelay] = 10.0f * x; return;
        case 22: fParams[kParamRevBoost] = 10.0f * x; return;
        case 23: fParams[kParamOrder] = value > 0 ? 1.0f : 0.0f; return;
        case 27: if (value > 0) fParams[kParamTremOn] = fParams[kParamTremOn] > 0.5f ? 0.0f : 1.0f; return;
        case 28: if (value > 0) fParams[kParamRevOn] = fParams[kParamRevOn] > 0.5f ? 0.0f : 1.0f; return;
        case 33:
            fParams[kParamTremOn] = value > 0 ? 1.0f : 0.0f;
            fParams[kParamRevOn] = value > 0 ? 1.0f : 0.0f;
            return;
        case 63: fParams[kParamClockSync] = value > 0 ? 1.0f : 0.0f; return;
        case 93: if (value > 0) tapTempo(); return;
        case 100: fParams[kParamSpeed] = 10.0f * x; return;
        default: return;
        }
    }

    // Tap tempo (footswitch, CC 93 or clock beat): set SPEED in free mode,
    // or TEMPO when synced, so the LFO follows the tapped interval and the
    // selected subdivision.
    void tapTempo()
    {
        if (fLastTap >= 0.0)
        {
            const double dt = fSeconds - fLastTap;
            if (dt >= 0.15 && dt <= 4.0)
                applyTap(dt);
        }
        fLastTap = fSeconds;
    }

    void applyTap(const double seconds)
    {
        // cycles per tapped interval: 1/16, triplet, 1/8, 1/4
        const int div = static_cast<int>(fParams[kParamTapDiv] + 0.5f);
        static const double kFactor[4] = { 4.0, 1.5, 2.0, 1.0 };
        const double hz = kFactor[std::max(0, std::min(3, div))] / seconds;
        if (std::getenv("TB_DEBUG"))
            std::fprintf(stderr, "tap dt=%.5f div=%d hz=%.4f\n", seconds, div, hz);

        if (fParams[kParamClockSync] > 0.5f)
        {
            fParams[kParamTempo] = static_cast<float>(std::max(20.0, std::min(300.0, 60.0 / seconds)));
            return;
        }
        // free-running SPEED law: 1 Hz .. 16 Hz exponential
        const double t = 10.0 * std::log(hz / 1.0) / std::log(16.0);
        fParams[kParamSpeed] = static_cast<float>(std::max(0.0, std::min(10.0, t)));
        if (std::getenv("TB_DEBUG"))
            std::fprintf(stderr, "tap speed=%.4f -> f=%.4f\n", t, pow(16.0, t/10.0));
    }

    PluginLV2* const fDsp;
    float fParams[kParamCount];
    std::vector<float> fDryL, fDryR;
    float fWet = 1.0f;
    float fFadeStep = 0.002f;
    double fSeconds = 0.0;
    double fLastTap = -1.0;
    double fLastClock = -1.0;
    uint32_t fClockTicks = 0;

    static void setEnum(Parameter& p, std::initializer_list<const char*> labels)
    {
        const uint32_t n = static_cast<uint32_t>(labels.size());
        ParameterEnumerationValue* const values = new ParameterEnumerationValue[n];
        uint32_t i = 0;
        for (const char* label : labels)
        {
            values[i].label = label;
            values[i].value = static_cast<float>(i);
            ++i;
        }
        p.enumValues.count = n;
        p.enumValues.restrictedMode = true;
        p.enumValues.values = values;
    }

    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginTinderbox)
};

Plugin* createPlugin()
{
    return new PluginTinderbox();
}

END_NAMESPACE_DISTRHO
