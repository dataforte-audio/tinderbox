#pragma once

#ifndef TB_TINDERBOX_H
#define TB_TINDERBOX_H

#define TBPLUGIN_URI "http://dataforte.net/plugins/tinderbox"

// Control ports in the order of the DPF Parameters enum in
// plugins/Tinderbox/DistrhoPluginInfo.h.  dsp2cc binds the generated
// connect() switch to this enum, so the order here is the parameter order.
typedef enum
{
  TREM_TYPE,
  REV_TYPE,
  INTENSITY,
  SPEED,
  MIX,
  COLOR,
  DECAY,
  PREDELAY,
  TREM_BOOST,
  REV_BOOST,
  ORDER,
  TREM_ON,
  REV_ON,
  TAP_DIV,
  CLOCK_SYNC,
  CLOCK_DIV,
  TEMPO,
  TRAILS,
  TAP,
  EFFECTS_OUTPUT_L,
  EFFECTS_OUTPUT_R,
  EFFECTS_INPUT_L,
  EFFECTS_INPUT_R,
} PortIndex;

#endif // TB_TINDERBOX_H
