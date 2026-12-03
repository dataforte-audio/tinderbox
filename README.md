# Tinderbox

<p align="center"><img src="screenshot.png" width="320" alt="Tinderbox pedal face"></p>

**Tinderbox** is a tremolo and reverb pedal: three tremolo circuits and three
reverbs, switchable independently, with the pedal's Live Edit functions
(pre-delay, effect order and per-side boost/cut) on the face and tap division
in the host parameter list.
It follows the documented control set and ranges of the Strymon Flint v2; the
circuits and reverbs are our own models — no firmware, code or preset data from
the original is used.

Built with [DPF](https://github.com/DISTRHO/DPF) and Faust: one codebase
produces LV2 (with a scalable cairo UI and a static modgui), VST3, CLAP and a
JACK standalone app.

## Features

- **Three tremolos** (TREMOLO TYPE):
  - **'61 harmonic** — a two-band split (low-pass 144 Hz, high-pass 636 Hz)
    with the bands modulated in antiphase, the brown-panel Fender
    "harmonic vibrato" idea.
  - **'63 tube** — output-tube bias modulation: a smooth amplitude pulse that
    gets a little dirtier and more asymmetric as the bias swings.
  - **'65 photocell** — a neon-bulb/LDR model with a strike threshold and a
    fast rise / slow fall, which gives the hard, almost square two-level chop.
- **Three reverbs** (REVERB TYPE):
  - **'60s spring** — a short dispersive allpass chain into damped combs, the
    splash and chirp of a two-spring tank.
  - **'70s plate** — short, dense combs with filtered feedback: bright and
    thick, without the spring's dispersion.
  - **'80s hall** — longer combs with slow modulation on the delay lines, for
    a wide, smooth tail that approaches infinite at maximum DECAY.
- **Independent TREMOLO ON and REVERB ON footswitches**, and an EFFECT ORDER
  switch for reverb-into-tremolo (the vintage amp order, and the default) or
  tremolo-into-reverb.
- **Live Edit controls on the face**: TREMOLO BOOST/CUT and REVERB BOOST/CUT
  (±3 dB, unity at noon), PRE-DELAY, and ORDER (with TAP DIVISION in the host
  parameter list).
- **Tap tempo** on the desktop UI and over MIDI (CC 93), with 1/16, triplet,
  1/8 and 1/4 divisions; **MIDI clock sync** with the pedal's seven
  multiplier/divider positions (1/4 … x4, x1 at noon), plus a host-side
  CLOCK DIVISION for scaling the synced rate.
- **True stereo** processing; a mono input feeds both channels.
- **CPU:** about 0.8 % of one x86-64 core at 48 kHz in 256-sample blocks
  (`make cpu`); a Pi 4 is roughly an order of magnitude slower, so plan on
  around 8 %.

## Controls

Pot positions are 0–10 (fraction of clockwise travel), so published
clock-face settings map 1:1.

| Control | Range | Notes |
|---|---|---|
| TREMOLO TYPE | '61 harmonic / '63 tube / '65 photocell | The three tremolo circuits |
| REVERB TYPE | '60s spring / '70s plate / '80s hall | The three reverbs |
| INTENSITY | 0–10 | Tremolo depth; at 0 the LFO is off |
| SPEED | 0–10 | LFO rate, 1 Hz (min) to 16 Hz (max, estimate) |
| MIX | 0–10 | Dry → wet; the law puts 50/50 at 3 o'clock (pot 8) |
| COLOR | 0–10 | Reverb tone, dark → bright |
| DECAY | 0–10 | Reverb time; plate and hall approach infinite at max |
| PRE-DELAY | 0–10 | Live Edit: 0–200 ms before the reverb (estimate) |
| TREMOLO BOOST/CUT | 0–10 | Live Edit: ±3 dB when the tremolo is on, unity at noon |
| REVERB BOOST/CUT | 0–10 | Live Edit: ±3 dB when the reverb is on, unity at noon |
| EFFECT ORDER | Reverb > Tremolo / Tremolo > Reverb | Live Edit: the signal order |
| TAP DIVISION | 1/16 / triplet / 1/8 / 1/4 | Division used by tap tempo |
| MIDI CLOCK | off/on | Follow incoming MIDI clock |
| CLOCK DIVISION | 1/4 / 1/3 / 1/2 / x1 / x2 / x3 / x4 | Additional divider/multiplier on the synced tempo, x1 at default; SPEED selects the pedal's primary multiplier |
| TEMPO | 20–300 BPM | Host-visible tap/clock tempo |
| TREMOLO ON | off/on | The left footswitch |
| REVERB ON | off/on | The right footswitch |
| TRAILS | off/on | Let the reverb tail ring out when REVERB ON goes off |
| TAP | trigger | Desktop UI button; CC 93 also taps |
| Bypass | — | The host's bypass (the small centre button; the pedal itself has no global bypass) |

## Signal path

The input is stereo (a mono source is duplicated to both channels). The two
effects are switched independently; the dry path is always present unless MIX
is fully wet.

```
in ──► [reverb or tremolo, per EFFECT ORDER] ──► [the other] ──► out
```

**'61 harmonic tremolo.** The signal is split by a one-pole low-pass at 144 Hz
and a one-pole high-pass at 636 Hz, and the two bands are multiplied by
opposite halves of the LFO, so the low and high bands alternate. The filter
overlap gives the mid-range phase movement that players describe as a mild
phaser or Uni-Vibe flavour, and the total amplitude also pulses because both
bands are partly attenuated at the crossover. The crossover frequencies follow
David Morrin's analysis of the Fender Harmonic Vibrato ("Fender Harmonic
Vibrato", HPF ≈636 Hz, LPF ≈144 Hz, 6 dB/oct).

**'63 tube tremolo.** The LFO moves the output-tube bias. Gain follows a
`(1 − d) + d·bias^1.35` curve, so it is smooth but approaches cutoff at the
bottom of the swing; the stage is a `tanh` with a small bias offset, which
adds the even-order distortion and compression that the original's bias
modulation produces. At high INTENSITY the average level drops, as it does on
the pedal (use TREMOLO BOOST/CUT to compensate).

**'65 photocell tremolo.** The neon bulb only lights above a threshold, and the
LDR has a fast rise and a slow fall. The model shapes the LFO into a clipped
light curve, passes it through an asymmetric one-pole (1.5 ms attack, 35 ms
release, VTL5C-class values), and uses a steep gain law. The result moves
between two levels with a hard edge, which is why this is the "surf chop"
mode.

**Reverbs.** Each channel runs four Schroeder allpass diffusers into eight
damped feedback combs; the type changes the comb lengths, damping, diffusion
and modulation:

| Type | Comb lengths | Modulation | Decay (T60) |
|---|---|---|---|
| '60s spring | 13–41 ms, plus a six-stage dispersive allpass chain | none | 1–5 s |
| '70s plate | 17–43 ms | none | 0.8 s – near infinite |
| '80s hall | 43–79 ms | slow, ±0.22 % on eight lines | 1.2 s – near infinite |

The right channel is detuned slightly for width. COLOR sets the damping
cutoff (700 Hz dark to 14 kHz bright; the spring is limited to 9 kHz) and a
final low-pass; a 120 Hz high-pass keeps the low end out of the tail. PRE-DELAY
is a delay on the reverb input only. The plate and hall feedback coefficients
are computed from the requested T60 at each comb's own delay time, capped just
below unity.

**Mix and boosts.** MIX is `wet = (mix/10)^3`, so 3 o'clock (pot 8) is
approximately 50/50 and maximum is fully wet. The two boost/cut controls are
±3 dB around noon, applied to their own side only when that side is on.

**Effect order.** In `Reverb > Tremolo` the tremolo modulates the reverb mix
(dry and tail), the vintage amp order. In `Tremolo > Reverb` the tremolo sits
before the reverb, so the tail is smoother and the chop is less obvious.

## Presets

Program 0 is the pedal's factory default knob positions. The five "Sample
Settings" are the pedal manual's published programs, transcribed from the
printed knob positions; the rest are house settings. Sources are in
`presets/tinderbox.json`.

| Program | Setting | Tremolo | Reverb |
|---|---|---|---|
| 0 | Init | '61, intensity 5, speed 5 | '60s, mix 5, decay 5 |
| 1 | Dreamy Warm Trem (manual) | '61, intensity 5.5, speed 3 | '60s, mix 7, decay 7, color 7 |
| 2 | Short Poppy Trem (manual) | '65, intensity 9.5, speed 7 | '80s, mix 5, decay 7.5, color 7 |
| 3 | Ocean Waves (manual) | '61, intensity 3.5, speed 3 | '60s, mix 7, decay 8, color 7 |
| 4 | Vaporize (manual) | '65, intensity 8, speed 4 | '80s, mix 7.5, decay 8, color 8.5 |
| 5 | Slide On Out (manual) | '61, intensity 3, speed 3.5 | '60s, mix 7, decay 7.5, color 7.5 |
| 6 | Brownface Breathe | '61, intensity 6, speed 2.5 | '70s plate, pre-delay 1.5, trails |
| 7 | Swamp Bias | '63, intensity 7, speed 3 | '60s, dark, tremolo first, trails |
| 8 | Surf Chop | '65, intensity 9, speed 6 | '60s, mix 5, decay 6, trails |
| 9 | Plate & Bias | '63, intensity 6, speed 4 | '70s, mix 6, decay 7, trails |
| 10 | Hall Cathedral | '61, intensity 3, speed 2 | '80s, mix 8, decay 9, pre-delay 4, trails |
| 11 | Reverb Only | tremolo off | '80s, mix 8, decay 8, pre-delay 2 |
| 12 | Tremolo Only | '65, intensity 8, speed 6 | reverb off |
| 13 | Trem into Hall | '63, intensity 5, speed 3 | '80s, mix 7, decay 8, tremolo first |
| 14 | Boosted Solo | '61, intensity 4 | '70s, both boosts +1.2 dB |
| 15 | Alejandro Gutiérrez - dark layer | '61, intensity 5.5, speed 5.5 | '60s, mix 3.5, decay 5.5, color 3.5 |
| 16 | Estevan Gutiérrez - noon | '61, intensity 3, speed 5 | '60s, mix 4.5, decay 5, color 4.5 |

Programs 15 and 16 are two artist board settings transcribed from rig-rundown
photos. The switch types are clear; the cream knob positions are ±0.5–1.0,
least certain on Alejandro's DECAY/MIX/COLOR (off-axis and a hard shadow in the
frame). Both leave the documented default order (reverb → tremolo), pre-delay 0
and no boost/cut; the hidden Effect Order cannot be read from a photo. The
artists are credited for the settings, not for an endorsement.

## GUI

The pedal face is drawn with cairo in a 320 × 620 design space and scales
(resizable, aspect ratio kept, HiDPI). The modgui is generated from the same
artwork (`make modgui`), so the desktop UI and mod-ui look the same. Linux
GUIs use `ui:X11UI`; Wayland works through XWayland (LV2 has no Wayland UI
type).

The TAP button is desktop-only; mod-ui has no tap control, so tap the tempo
over MIDI (CC 93) or automate SPEED/TEMPO. The hardware's two footswitches map
to the TREMOLO ON and REVERB ON parameters; the small centre button is the
host bypass.

## Building and testing

```bash
make                 # LV2 + VST3 + CLAP + JACK into bin/
make NOUI=true       # DSP only (build hosts without cairo/X11)
make test            # LV2 C-API behavioural tests
make test-clap       # CLAP load/process smoke test
make test-ui         # real UI under Xvfb + XTest
make test-modgui     # modgui in headless Chrome vs the cairo artwork
make test-all        # all of the above
make cpu             # CPU measurement
make dsp             # regenerate src/tinderbox.cc from the .dsp
make presets         # regenerate plugins/Tinderbox/Presets.hpp from the JSON
make brand           # regenerate the baked "dataforte" wordmark
make modgui          # regenerate the modgui
make screenshot      # regenerate screenshot.png
make install-all INSTALL_DIR=~/.lv2 VST3_DIR=~/.vst3 CLAP_DIR=~/.clap BIN_DIR=~/.local/bin
```

The LV2 DSP binary does not link X11 or cairo, so mod-host can load it.

## Layout

```
src/tinderbox.dsp        Faust DSP (the authoritative source)
src/tinderbox.cc         checked-in dsp2cc output (make dsp)
src/tinderbox.h          PortIndex, shared by the wrapper and dsp2cc
plugins/Tinderbox/       DPF wrapper, cairo UI, artwork, presets
presets/tinderbox.json   preset and default definitions (make presets)
tests/                   LV2, CLAP, UI and modgui checks
tools/                   preset/brand/site generators and the modgui renderer
site/                    website fragment (plugin.json, body.md, generated data)
```

## Deviations and estimates

The control set, the three tremolo/reverb families, the effect order, the mix
law (50/50 at 3 o'clock), the ±3 dB boosts and the MIDI CC numbers follow the
published Flint v2 manual. The following are estimates or original choices:

- **SPEED top end** is 16 Hz. The v2 manual documents "nearly 1 Hz" at
  minimum; it does not publish the top. The law is exponential between those
  endpoints.
- **DECAY ranges** are our own: spring 1–5 s (the measured broadband RT60 at maximum is about 3.5 s), plate 0.8 s–near infinite,
  hall 1.2 s–near infinite. The manual only says short to long and that the
  '70s/'80s verbs approach infinite at maximum. At DECAY 10 the measured
  broadband RT60 is about 15–16 s, not literally infinite.
- **COLOR** is a 700 Hz–14 kHz damping law (estimated); the manual describes
  only darker to brighter.
- **PRE-DELAY** goes to 200 ms (estimated). The manual does not publish a
  maximum.
- The **reverb networks** are original Schroeder/Freeverb-style models, not
  the pedal's algorithms. The spring is a dispersive delay network, not a
  physical spring; the plate and hall share the same topology with different
  comb lengths, damping and modulation.
- The **tremolo circuits** are behavioural models from the classic topologies:
  the '61 crossover comes from the Morrin analysis, the '63 bias curve and
  '65 LDR times are our choices. The pedal's exact transfer curves are not
  public.
- The **JFET input stage, A/D and D/A converters** are not modelled. The
  pedal's selectable instrument/line input, true/buffered bypass and spillover
  mode are host-level concerns here; TRAILS approximates spillover.
- **Expression** CC 100 is mapped to SPEED (the pedal's factory assignment).
  The expression-jack modes (Favorite, Tap, MIDI) are not modelled.
- The **tap subdivision triplet** is 1.5 LFO cycles per tapped beat (a
  1/4-note triplet), and the tap button is a host/desktop convenience; the
  hardware taps through its EXP/MIDI jack.
- The LEDs' colours (tap/clock/order feedback) are not reproduced; the face
  shows each side's on/off state and the bypass state.

## Licence

GPL-2.0-or-later. The "dataforte" maker wordmark is baked from the Bitcount
Grid Double font (SIL Open Font License 1.1, `plugins/Tinderbox/fonts/OFL.txt`).
