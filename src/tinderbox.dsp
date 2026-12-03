declare id "tinderbox";
declare name "Tinderbox";
declare category "Modulation";
declare author "Dataforte";
declare license "GPL-2.0-or-later";
declare description "Tremolo and reverb: three tremolo circuits ('61 harmonic band splitting, '63 output-tube bias, '65 neon/photocell) and three reverbs ('60s spring tank, '70s electronic plate, '80s rack hall), with independent tremolo and reverb switching, effect order, pre-delay, per-side boost/cut, tap tempo and MIDI clock sync. The control set follows the published Strymon Flint v2 manual; the circuits and reverbs are original models, not a copy of the pedal's firmware.";

import("stdfaust.lib");

// ====================================================================
//  Controls
//
//  Pot positions are 0..10 (fraction of clockwise travel), as on the
//  pedal, so published clock-face settings map 1:1.  The secondary
//  controls are the pedal's Live Edit functions.
// ====================================================================

trem_type  = nentry("trem_type[name:TREMOLO TYPE]", 0, 0, 2, 1);   // 0 '61, 1 '63, 2 '65
rev_type   = nentry("rev_type[name:REVERB TYPE]", 0, 0, 2, 1);     // 0 '60s, 1 '70s, 2 '80s

intensity  = hslider("intensity[name:INTENSITY]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
speed      = hslider("speed[name:SPEED]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
mix        = hslider("mix[name:MIX]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
color      = hslider("color[name:COLOR]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
decay      = hslider("decay[name:DECAY]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
predelay   = hslider("predelay[name:PRE-DELAY]", 0.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
trem_boost = hslider("trem_boost[name:TREMOLO BOOST/CUT]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
rev_boost  = hslider("rev_boost[name:REVERB BOOST/CUT]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);

order      = nentry("order[name:EFFECT ORDER]", 0, 0, 1, 1);        // 0 verb->trem, 1 trem->verb
trem_on    = nentry("trem_on[name:TREMOLO ON]", 1, 0, 1, 1);
rev_on     = nentry("rev_on[name:REVERB ON]", 1, 0, 1, 1);
trails     = nentry("trails[name:TRAILS]", 0, 0, 1, 1);

// Tap/MIDI-clock bookkeeping.  The wrapper turns taps and clock beats
// into SPEED (free-running) or TEMPO (clock sync); the DSP only needs
// the resulting rate.
tap_div    = nentry("tap_div[name:TAP DIVISION]", 3, 0, 3, 1);      // 0 1/16, 1 triplet, 2 1/8, 3 1/4
clock_sync = nentry("clock_sync[name:MIDI CLOCK]", 0, 0, 1, 1);
clock_div  = nentry("clock_div[name:CLOCK DIVISION]", 3, 0, 6, 1);  // 1/4..x4
tempo      = hslider("tempo[name:TEMPO]", 120.0, 20.0, 300.0, 0.01) : si.smooth(0.999);
tap        = nentry("tap[name:TAP]", 0, 0, 1, 1);                   // wrapper-only trigger

ty = int(trem_type + 0.5);
ry = int(rev_type + 0.5);

// ====================================================================
//  LFO rate
//
//  The v2 range is documented as slowing to nearly 1 Hz at minimum.
//  The top end is not published; 16 Hz is our estimate for the
//  fastest chop (see README).  The law is exponential, like a
//  rate control: equal knob travel is equal ratio.
// ====================================================================
f_free = pow(16.0, speed/10.0);          // 1 Hz .. 16 Hz

// MIDI clock: SPEED becomes a multiplier/divider of the clock tempo.
// Seven positions, x1 at noon (manual, "MIDI Clock Sync", p.12).
step = int(speed/10.0*6.0 + 0.5);
mult = ba.if(step == 0, 0.25,
       ba.if(step == 1, 1.0/3.0,
       ba.if(step == 2, 0.5,
       ba.if(step == 3, 1.0,
       ba.if(step == 4, 2.0,
       ba.if(step == 5, 3.0, 4.0))))));
// CLOCK DIVISION is an additional divider/multiplier on the synced
// tempo (x1 at its default, position 3), so a host can scale the synced
// rate without moving the SPEED knob's pedal-style multiplier.
cdiv = ba.if(clock_div == 0, 0.25,
       ba.if(clock_div == 1, 1.0/3.0,
       ba.if(clock_div == 2, 0.5,
       ba.if(clock_div == 3, 1.0,
       ba.if(clock_div == 4, 2.0,
       ba.if(clock_div == 5, 3.0, 4.0))))));
f_sync = tempo/60.0*mult*cdiv;
f_lfo  = ba.if(clock_sync > 0.5, f_sync, f_free);

lfo = os.osc(f_lfo);
b   = 0.5 + 0.5*lfo;                     // 0..1

// ====================================================================
//  '61 harmonic tremolo
//
//  The brown-panel Fender circuit splits the signal into a low band
//  (LPF -3 dB ~144 Hz) and a high band (HPF -3 dB ~636 Hz), both
//  gentle 6 dB/oct, and drives the two triodes from opposite LFO
//  phases, so the bands alternate.  (D. Morrin, "Fender Harmonic
//  Vibrato": HPF 636 Hz, LPF 144 Hz, 1-pole each.)
// ====================================================================
harm(x) = lo*glo + hi*ghi
with {
  d   = intensity/10.0;
  lo  = fi.lowpass(1, 144.0, x);
  hi  = fi.highpass(1, 636.0, x);
  glo = (1.0 - d) + d*b;
  ghi = (1.0 - d) + d*(1.0 - b);
};

// ====================================================================
//  '63 output-tube bias tremolo
//
//  A smooth sine of bias.  As the bias moves the tubes from hot to
//  cold, gain falls and the operating point adds a little even-order
//  dirt; at low bias the stage approaches cutoff (the "boggy" side of
//  the pedal's description).  Our own model, not a circuit copy.
// ====================================================================
tube_gain(x) = ma.tanh(drive*x*g + bias) - ma.tanh(bias)
with {
  d     = intensity/10.0;
  g     = (1.0 - d) + d*pow(b, 1.35);
  drive = 1.0 + 2.0*d;
  bias  = 0.10*d;
};

// ====================================================================
//  '65 neon-bulb / photocell tremolo
//
//  The neon bulb only strikes above a threshold and the LDR has a
//  fast rise and a much slower fall, so the gain moves between two
//  levels with a hard edge (the manual calls it "reminiscent of a
//  square wave").  LDR times are the usual VTL5C-class values.
// ====================================================================
photo_env(x) = loop ~ _
with {
  att = 1.0 - exp(0.0 - 1.0/(0.0015*ma.SR));
  rel = 1.0 - exp(0.0 - 1.0/(0.035*ma.SR));
  loop(e) = x*c + e*(1.0 - c)
  with { c = ba.if(x > e, att, rel); };
};

photo(x) = x*g
with {
  d   = intensity/10.0;
  lit0 = max(0.0, (b - 0.10)/0.90);
  lit  = pow(lit0, 1.5);
  env = lit : photo_env;
  g   = (1.0 - d) + d*pow(env, 0.55);
};

trem(x) = ba.if(ty == 0, harm(x), ba.if(ty == 1, tube_gain(x), photo(x)));

// ====================================================================
//  Reverb
//
//  One delay network serves all three voicings; the type changes the
//  comb lengths, diffusion, damping and (for the '80s hall) adds slow
//  modulation to the delay lines.  Each channel has eight damped
//  combs after four Schroeder allpasses, the classic Schroeder /
//  Freeverb topology.  The '60s spring adds a short dispersive
//  allpass chain (the spring's chirp) and shorter combs.
// ====================================================================

// Allpass with the delay in both legs (the form used by the older
// Dataforte echo; it is stable and cheap).
ap(d, g, x) = loop ~ (0.0)
with {
  xd = de.fdelay(8192, max(1.0, d*ma.SR), x);
  loop(p) = (0.0 - g*x) + xd + g*(p : de.fdelay(8192, max(1.0, d*ma.SR)));
};

// Damped feedback comb; output is the delayed signal.
comb(d, fb, damp, modf, x) = loop ~ _
with {
  dd = max(1.0, d*modf*ma.SR);
  loop(p) = (x + fb*p) : de.fdelay(16384, dd) : fi.lowpass(1, damp);
};

// Type-dependent comb lengths (seconds).  The right channel is
// detuned a little to give the tank/hall width.
cd(i, off) = off + ba.if(ry == 0,
                    ba.if(i == 0, 0.013, ba.if(i == 1, 0.017, ba.if(i == 2, 0.019,
                    ba.if(i == 3, 0.023, ba.if(i == 4, 0.029, ba.if(i == 5, 0.031,
                    ba.if(i == 6, 0.037, 0.041))))))),
                  ba.if(ry == 1,
                    ba.if(i == 0, 0.017, ba.if(i == 1, 0.019, ba.if(i == 2, 0.023,
                    ba.if(i == 3, 0.029, ba.if(i == 4, 0.031, ba.if(i == 5, 0.037,
                    ba.if(i == 6, 0.041, 0.043))))))),
                    ba.if(i == 0, 0.043, ba.if(i == 1, 0.047, ba.if(i == 2, 0.053,
                    ba.if(i == 3, 0.059, ba.if(i == 4, 0.061, ba.if(i == 5, 0.067,
                    ba.if(i == 6, 0.071, 0.079)))))))));

// Diffusion allpass lengths by type.
ad(i, off) = off + ba.if(ry == 0,
                    ba.if(i == 0, 0.0007, ba.if(i == 1, 0.0011,
                    ba.if(i == 2, 0.0017, 0.0023))),
                  ba.if(ry == 1,
                    ba.if(i == 0, 0.0047, ba.if(i == 1, 0.0036,
                    ba.if(i == 2, 0.0127, 0.0093))),
                    ba.if(i == 0, 0.0083, ba.if(i == 1, 0.0127,
                    ba.if(i == 2, 0.0181, 0.0237)))));

// Spring dispersion: a short cascade of alternating allpasses.
disp(x) = x : ap(0.0007, 0.60) : ap(0.0011, -0.55) : ap(0.0017, 0.50)
            : ap(0.0023, -0.45) : ap(0.0031, 0.40) : ap(0.0043, -0.35);
disp_or_dry(x) = ba.if(ry == 0, disp(x), x);

// Damping cutoff from COLOR (our estimate: 700 Hz dark .. 14 kHz bright;
// the spring tank is limited to 9 kHz).
fc_col = 700.0*pow(14000.0/700.0, color/10.0);
fc     = ba.if(ry == 0, min(fc_col, 9000.0), fc_col);

// Reverb time from DECAY.  The spring stays finite; plate and hall
// approach infinite at maximum (manual, p.4).
t60 = ba.if(ry == 0, 1.0 + 4.0*(decay/10.0),
      ba.if(ry == 1, 0.8*pow(50.0/0.8, decay/10.0),
                    1.2*pow(80.0/1.2, decay/10.0)));

// One channel of the network.  modf is the per-comb modulation (1 for
// the unmodulated spring and plate); hf is the diffusion spread.
rev_channel(x, hf, ph) = x
  : de.fdelay(49152, max(1.0, predelay/10.0*0.20*ma.SR))
  : disp_or_dry
  : ap(ad(0, 0.0*hf),  0.62)
  : ap(ad(1, 0.0002*hf), 0.60)
  : ap(ad(2, 0.0005*hf), 0.58)
  : ap(ad(3, 0.0008*hf), 0.56)
  : combs
  : fi.highpass(1, 120.0)
  : fi.lowpass(1, min(16000.0, fc*1.4))
with {
  // Hall modulation: slow, a fraction of a millisecond.
  m0 = ba.if(ry == 2, 1.0 + 0.0022*os.osc(0.11 + ph*0.017), 1.0);
  m1 = ba.if(ry == 2, 1.0 + 0.0022*os.osc(0.13 + ph*0.013), 1.0);
  m2 = ba.if(ry == 2, 1.0 + 0.0022*os.osc(0.09 + ph*0.019), 1.0);
  m3 = ba.if(ry == 2, 1.0 + 0.0022*os.osc(0.15 + ph*0.011), 1.0);
  m4 = ba.if(ry == 2, 1.0 + 0.0022*os.osc(0.12 + ph*0.021), 1.0);
  m5 = ba.if(ry == 2, 1.0 + 0.0022*os.osc(0.10 + ph*0.007), 1.0);
  m6 = ba.if(ry == 2, 1.0 + 0.0022*os.osc(0.14 + ph*0.023), 1.0);
  m7 = ba.if(ry == 2, 1.0 + 0.0022*os.osc(0.08 + ph*0.005), 1.0);

  // The right channel runs 0.7 ms longer combs, so a mono input still
  // produces a stereo tail (the two springs / two sides of the plate).
  coff = 0.0007*hf;
  fb(i) = min(0.9995, pow(10.0, 0.0 - 3.0*cd(i, coff)/t60));

  combs(xx) = (0.125)*(
      comb(cd(0, coff), fb(0), fc, m0, xx) +
      comb(cd(1, coff), fb(1), fc, m1, xx) +
      comb(cd(2, coff), fb(2), fc, m2, xx) +
      comb(cd(3, coff), fb(3), fc, m3, xx) +
      comb(cd(4, coff), fb(4), fc, m4, xx) +
      comb(cd(5, coff), fb(5), fc, m5, xx) +
      comb(cd(6, coff), fb(6), fc, m6, xx) +
      comb(cd(7, coff), fb(7), fc, m7, xx));
};

// ====================================================================
//  Mix, boost and routing
// ====================================================================

// Manual: 100 % dry at minimum, 100 % wet at maximum, 50/50 at
// 3 o'clock.  On the 0..10 pot 3 o'clock is 8, so wet = (mix/10)^3.
wet  = pow(mix/10.0, 3.0);
dry  = 1.0 - wet;

// +-3 dB, unity at noon (manual, Live Edit functions).
trem_g = ba.db2linear((trem_boost - 5.0)/5.0*3.0);
rev_g  = ba.db2linear((rev_boost - 5.0)/5.0*3.0);

// Smooth on/off gates: 10 ms crossfade.  With TRAILS the reverb input
// is cut but the wet gate stays open longer, so the tail rings out.
tg  = ba.if(trem_on > 0.5, 1.0, 0.0) : si.smooth(0.9995);
rgi = ba.if(rev_on > 0.5, 1.0, 0.0) : si.smooth(0.9995);
// longer release for the tail when TRAILS is on
rgt = ba.if(rev_on > 0.5, 1.0, 0.0) : si.smooth(ba.if(trails > 0.5, 0.99998, 0.9995));

make(xl, xr) = yl, yr
with {
  // tremolo before the reverb (order 1)
  tl = xl + tg*(trem_g*trem(xl) - xl);
  tr = xr + tg*(trem_g*trem(xr) - xr);

  // reverb input follows the effect order
  rl = ba.if(order > 0.5, tl, xl);
  rr = ba.if(order > 0.5, tr, xr);

  // one reverb instance
  wl = rev_channel(rgi*rl, 0.0, 0.0);
  wr = rev_channel(rgi*rr, 1.0, 1.0);

  // Reverb mix on its input.  When the reverb is off the dry path must
  // pass at unity, so the dry share follows the wet gate (and a trails
  // tail fades out as the dry fades back in).  The boost fades with it.
  g_eff = 1.0 + rgt*(rev_g - 1.0);
  ml = g_eff*((1.0 - wet*rgt)*rl + wet*rgt*wl);
  mr = g_eff*((1.0 - wet*rgt)*rr + wet*rgt*wr);

  // Reverb > Tremolo: the tremolo modulates the whole reverb output.
  // Tremolo > Reverb: the tremolo already sits on the reverb input.
  pl = ml + tg*(trem_g*trem(ml) - ml);
  pr = mr + tg*(trem_g*trem(mr) - mr);

  yl = ba.if(order > 0.5, ml, pl);
  yr = ba.if(order > 0.5, mr, pr);
};

process = make;
