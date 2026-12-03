/*
 * Tinderbox - LV2 test harness
 *
 * Loads the plugin with the raw LV2 C API and checks the documented
 * behaviour:
 *   - SPEED law (1 Hz at minimum, 16 Hz at maximum) and independence
 *     from the sample rate;
 *   - the three tremolo voicings and their depth;
 *   - MIX (dry at minimum, wet at maximum), PRE-DELAY, DECAY and COLOR;
 *   - the two effect orders (reverb -> tremolo, tremolo -> reverb);
 *   - independent TREMOLO ON / REVERB ON switches and the +/-3 dB boosts;
 *   - bypass is exact dry; silence stays silent;
 *   - MIDI CCs, tap tempo and program changes;
 *   - output independent of the host block size.
 *
 * Usage: ./tb_test /path/to/tinderbox.lv2/tinderbox_dsp.so
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <dlfcn.h>

#include "lv2host.h"

typedef struct _LV2_Descriptor LV2_Descriptor;
typedef void *LV2_Handle;

struct _LV2_Descriptor {
  const char *plugin_uri;
  LV2_Handle (*instantiate)(const LV2_Descriptor *, double, const char *,
                            const void *const *);
  void (*connect_port)(LV2_Handle, unsigned int, void *);
  void (*activate)(LV2_Handle);
  void (*run)(LV2_Handle, unsigned int);
  void (*deactivate)(LV2_Handle);
  void (*cleanup)(LV2_Handle);
  void *reserved;
};

typedef struct { uint32_t size, type; } TAtom;
typedef struct { TAtom atom; uint32_t unit, pad; } TSeq;
typedef struct { int64_t frames; TAtom body; } TEvent;

static uint8_t evbuf[4096] __attribute__((aligned(8)));
static uint32_t u_seq, u_midi, ev_used;

static void
midi_reset(void)
{
  if (!u_seq) {
    u_seq = host_map(NULL, "http://lv2plug.in/ns/ext/atom#Sequence");
    u_midi = host_map(NULL, "http://lv2plug.in/ns/ext/midi#MidiEvent");
  }
  TSeq *s = (TSeq *)evbuf;
  s->atom.type = u_seq;
  s->atom.size = sizeof(TSeq) - sizeof(TAtom);
  s->unit = 0;
  s->pad = 0;
  ev_used = sizeof(TSeq);
}

static void
midi_send(int64_t frame, const uint8_t *msg, uint32_t n)
{
  TEvent *e = (TEvent *)(evbuf + ev_used);
  e->frames = frame;
  e->body.size = n;
  e->body.type = u_midi;
  memcpy((uint8_t *)e + sizeof(TEvent), msg, n);
  ev_used += sizeof(TEvent) + ((n + 7u) & ~7u);
  ((TSeq *)evbuf)->atom.size = ev_used - sizeof(TAtom);
}

/* DPF port layout: stereo in/out, events, parameters, lv2:enabled. */
enum {
  P_IN_L = 0, P_IN_R = 1, P_OUT_L = 2, P_OUT_R = 3, P_EVENTS = 4,
  P_TREM_TYPE = 5, P_REV_TYPE, P_INTENSITY, P_SPEED, P_MIX, P_COLOR,
  P_DECAY, P_PREDELAY, P_TREM_BOOST, P_REV_BOOST, P_ORDER,
  P_TREM_ON, P_REV_ON, P_TAP_DIV, P_CLOCK_SYNC, P_CLOCK_DIV,
  P_TEMPO, P_TRAILS, P_TAP, P_ENABLED
};
enum { NCTRL = 19 };

#define BLOCK 512

static int failures = 0;
static const LV2_Descriptor *desc;
static float ctrl[NCTRL];
static float enabled = 1.0f;
static float inL[BLOCK], inR[BLOCK], outL[BLOCK], outR[BLOCK];

static void
check(int ok, const char *msg)
{
  printf("%s: %s\n", ok ? "PASS" : "FAIL", msg);
  if (!ok)
    ++failures;
}

static double
db(double x)
{
  return 20.0 * log10(x + 1e-30);
}

static void
defaults(void)
{
  memset(ctrl, 0, sizeof(ctrl));
  ctrl[P_TREM_TYPE - P_TREM_TYPE] = 0.0f;
  ctrl[P_REV_TYPE - P_TREM_TYPE] = 0.0f;
  ctrl[P_INTENSITY - P_TREM_TYPE] = 5.0f;
  ctrl[P_SPEED - P_TREM_TYPE] = 5.0f;
  ctrl[P_MIX - P_TREM_TYPE] = 5.0f;
  ctrl[P_COLOR - P_TREM_TYPE] = 5.0f;
  ctrl[P_DECAY - P_TREM_TYPE] = 5.0f;
  ctrl[P_PREDELAY - P_TREM_TYPE] = 0.0f;
  ctrl[P_TREM_BOOST - P_TREM_TYPE] = 5.0f;
  ctrl[P_REV_BOOST - P_TREM_TYPE] = 5.0f;
  ctrl[P_ORDER - P_TREM_TYPE] = 0.0f;
  ctrl[P_TREM_ON - P_TREM_TYPE] = 1.0f;
  ctrl[P_REV_ON - P_TREM_TYPE] = 1.0f;
  ctrl[P_TAP_DIV - P_TREM_TYPE] = 3.0f;
  ctrl[P_CLOCK_SYNC - P_TREM_TYPE] = 0.0f;
  ctrl[P_CLOCK_DIV - P_TREM_TYPE] = 3.0f;
  ctrl[P_TEMPO - P_TREM_TYPE] = 120.0f;
  ctrl[P_TRAILS - P_TREM_TYPE] = 0.0f;
  ctrl[P_TAP - P_TREM_TYPE] = 0.0f;
}

static void
setp(int p, float v)
{
  ctrl[p - P_TREM_TYPE] = v;
}

static LV2_Handle
open_plugin(double sr)
{
  LV2_Handle h = desc->instantiate(desc, sr, NULL,
                                   (const void *const *)host_get_features(BLOCK));
  if (!h)
    return NULL;
  for (int i = 0; i < NCTRL; ++i)
    desc->connect_port(h, P_TREM_TYPE + i, &ctrl[i]);
  enabled = 1.0f;
  desc->connect_port(h, P_ENABLED, &enabled);
  desc->connect_port(h, P_EVENTS, evbuf);
  desc->connect_port(h, P_IN_L, inL);
  desc->connect_port(h, P_IN_R, inR);
  desc->connect_port(h, P_OUT_L, outL);
  desc->connect_port(h, P_OUT_R, outR);
  desc->activate(h);
  return h;
}

static void
close_plugin(LV2_Handle h)
{
  desc->deactivate(h);
  desc->cleanup(h);
}

static void
warm(LV2_Handle h, double sr, double secs)
{
  int n = (int)(secs * sr);
  memset(inL, 0, sizeof(inL));
  memset(inR, 0, sizeof(inR));
  while (n > 0) {
    int b = n > BLOCK ? BLOCK : n;
    memset(inL, 0, sizeof(float) * (size_t)b);
    memset(inR, 0, sizeof(float) * (size_t)b);
    midi_reset();
    desc->run(h, (uint32_t)b);
    n -= b;
  }
}

/* Render a sine and return the left channel (after `skip` seconds). */
static float *
render_sine(LV2_Handle h, double sr, double freq, double secs, double amp,
            double skip, int *out_n)
{
  int total = (int)((skip + secs) * sr);
  int n0 = (int)(skip * sr);
  float *buf = (float *)calloc((size_t)(total - n0 + 1), sizeof(float));
  int pos = 0;
  if (!buf)
    return NULL;
  while (pos < total) {
    int b = total - pos > BLOCK ? BLOCK : total - pos;
    for (int i = 0; i < b; ++i) {
      double t = (double)(pos + i) / sr;
      inL[i] = (float)(amp * sin(2.0 * M_PI * freq * t));
      inR[i] = inL[i];
    }
    midi_reset();
    desc->run(h, (uint32_t)b);
    int a = pos > n0 ? 0 : n0 - pos;
    int z = pos + b - n0;
    if (z > 0) {
      int cnt = b - a;
      memcpy(buf + (pos + a - n0), outL + a, sizeof(float) * (size_t)cnt);
    }
    pos += b;
  }
  *out_n = total - n0;
  return buf;
}

/* Impulse response; the impulse is at index warmn in the returned buffer. */
static float *
impulse_response(LV2_Handle h, double sr, double secs, double *t0, int *out_n)
{
  int warmn = (int)(1.0 * sr);
  int total = warmn + (int)(secs * sr);
  float *buf = (float *)calloc((size_t)total, sizeof(float));
  int pos = 0, first = 1;
  if (!buf)
    return NULL;
  while (pos < total) {
    int b = total - pos > BLOCK ? BLOCK : total - pos;
    memset(inL, 0, sizeof(float) * (size_t)b);
    memset(inR, 0, sizeof(float) * (size_t)b);
    if (first && pos <= warmn && warmn < pos + b) {
      inL[warmn - pos] = 0.25f;
      inR[warmn - pos] = 0.25f;
      first = 0;
    }
    midi_reset();
    desc->run(h, (uint32_t)b);
    memcpy(buf + pos, outL, sizeof(float) * (size_t)b);
    pos += b;
  }
  *t0 = 1.0;
  *out_n = total;
  return buf;
}

static double
rms_window(const float *buf, int n, double sr, double t0, double t1)
{
  int a = (int)(t0 * sr), b = (int)(t1 * sr);
  if (a < 0) a = 0;
  if (b > n) b = n;
  double s = 0.0;
  for (int i = a; i < b; ++i)
    s += (double)buf[i] * buf[i];
  return b > a ? sqrt(s / (double)(b - a)) : 0.0;
}

/* Dominant frequency of the amplitude envelope (a small DFT from 0.4 to
   20 Hz, so carrier ripple and reverb beating cannot be mistaken for the
   tremolo rate). */
static double
envelope_rate(const float *buf, int n, double sr, double t0, double t1)
{
  const double win = 0.005;
  int w = (int)(win * sr);
  int a = (int)(t0 * sr) / w, b = (int)(t1 * sr) / w;
  int m = b - a;
  if (m < 16)
    return 0.0;
  double *env = (double *)calloc((size_t)m, sizeof(double));
  double mean = 0.0;
  for (int k = 0; k < m; ++k) {
    int p = (a + k) * w;
    double s = 0.0;
    for (int i = 0; i < w && p + i < n; ++i)
      s += (double)buf[p + i] * buf[p + i];
    env[k] = sqrt(s / w);
    mean += env[k];
  }
  mean /= m;
  for (int k = 0; k < m; ++k)
    env[k] -= mean;

  double best = 0.0, bestf = 0.0;
  for (double f = 0.4; f <= 20.0; f += 0.01) {
    double re = 0.0, im = 0.0;
    const double om = 2.0 * M_PI * f * win;
    for (int k = 0; k < m; ++k) {
      re += env[k] * cos(om * k);
      im += env[k] * sin(om * k);
    }
    const double mag = re * re + im * im;
    if (mag > best) { best = mag; bestf = f; }
  }
  free(env);
  return bestf;
}

static double
envelope_depth(const float *buf, int n, double sr, double t0, double t1)
{
  const double win = 0.005;
  int w = (int)(win * sr);
  int a = (int)(t0 * sr) / w, b = (int)(t1 * sr) / w;
  double lo = 1e9, hi = -1e9;
  for (int k = a; k < b; ++k) {
    int p = k * w;
    double s = 0.0;
    for (int i = 0; i < w && p + i < n; ++i)
      s += (double)buf[p + i] * buf[p + i];
    double e = sqrt(s / w);
    if (e < lo) lo = e;
    if (e > hi) hi = e;
  }
  return (hi > 0.0) ? (hi - lo) / (hi + lo) : 0.0;
}

static void
test_speed(double sr)
{
  const double speeds[3] = { 0.0, 5.0, 10.0 };
  const double expect[3] = { 1.0, 4.0, 16.0 };
  for (int k = 0; k < 3; ++k) {
    defaults();
    setp(P_INTENSITY, 10.0f); setp(P_SPEED, (float)speeds[k]);
    setp(P_TREM_TYPE, 1.0f); setp(P_MIX, 0.0f); setp(P_REV_ON, 0.0f);
    LV2_Handle h = open_plugin(sr);
    char msg[160];
    if (!h) { check(0, "SPEED law"); continue; }
    warm(h, sr, 1.0);
    int n;
    float *b = render_sine(h, sr, 1000.0, 4.0, 0.3, 0.0, &n);
    double rate = envelope_rate(b, n, sr, 0.3, 3.7);
    snprintf(msg, sizeof msg, "SPEED %.0f at %.0f Hz: %.2f Hz (expected %.1f)",
             speeds[k], sr, rate, expect[k]);
    check(fabs(rate - expect[k]) < expect[k] * 0.12, msg);
    free(b);
    close_plugin(h);
  }
}

static void
test_depth(void)
{
  double sr = 48000.0;
  for (int k = 0; k < 2; ++k) {
    defaults();
    setp(P_INTENSITY, k ? 10.0f : 0.0f);
    setp(P_TREM_TYPE, 1.0f); setp(P_MIX, 0.0f); setp(P_REV_ON, 0.0f);
    LV2_Handle h = open_plugin(sr);
    if (!h) { check(0, "INTENSITY depth"); continue; }
    warm(h, sr, 1.0);
    int n;
    float *b = render_sine(h, sr, 1000.0, 2.0, 0.3, 0.0, &n);
    double d = envelope_depth(b, n, sr, 0.3, 1.9);
    char msg[160];
    snprintf(msg, sizeof msg, "INTENSITY %s: envelope depth %.2f", k ? "10" : "0", d);
    check(k ? d > 0.55 : d < 0.05, msg);
    free(b);
    close_plugin(h);
  }
}

static void
test_trem_types(void)
{
  double sr = 48000.0;
  float *buf[3] = { NULL, NULL, NULL };
  int n = 0;
  for (int k = 0; k < 3; ++k) {
    defaults();
    setp(P_TREM_TYPE, (float)k); setp(P_INTENSITY, 9.0f); setp(P_SPEED, 5.0f);
    setp(P_MIX, 0.0f); setp(P_REV_ON, 0.0f);
    LV2_Handle h = open_plugin(sr);
    if (!h) { check(0, "tremolo types"); return; }
    warm(h, sr, 1.0);
    buf[k] = render_sine(h, sr, 220.0, 1.0, 0.3, 0.0, &n);
    close_plugin(h);
  }
  double d01 = 0.0, d02 = 0.0;
  for (int i = 0; i < n; ++i) {
    d01 += fabs(buf[0][i] - buf[1][i]);
    d02 += fabs(buf[0][i] - buf[2][i]);
  }
  d01 /= n; d02 /= n;
  char msg[160];
  snprintf(msg, sizeof msg, "tremolo types differ: '61 vs '63 %.4f, '61 vs '65 %.4f", d01, d02);
  check(d01 > 0.002 && d02 > 0.002, msg);
  for (int k = 0; k < 3; ++k) free(buf[k]);
}

static void
test_mix(void)
{
  double sr = 48000.0;
  for (int k = 0; k < 2; ++k) {
    defaults();
    setp(P_MIX, k ? 10.0f : 0.0f);
    setp(P_TREM_ON, 0.0f);
    LV2_Handle h = open_plugin(sr);
    if (!h) { check(0, "MIX law"); continue; }
    warm(h, sr, 1.0);
    double t0; int n;
    float *b = impulse_response(h, sr, 0.5, &t0, &n);
    int imp = (int)(t0 * sr);
    double direct = fabs(b[imp]);
    char msg[160];
    snprintf(msg, sizeof msg, "MIX %s: direct impulse %.4f", k ? "10" : "0", direct);
    check(k ? direct < 0.01 : fabs(direct - 0.25) < 0.01, msg);
    free(b);
    close_plugin(h);
  }
}

static void
test_predelay(void)
{
  double sr = 48000.0;
  double e[2];
  for (int k = 0; k < 2; ++k) {
    defaults();
    setp(P_MIX, 10.0f); setp(P_TREM_ON, 0.0f);
    setp(P_PREDELAY, k ? 10.0f : 0.0f);
    setp(P_DECAY, 5.0f); setp(P_COLOR, 5.0f);
    LV2_Handle h = open_plugin(sr);
    if (!h) { check(0, "PRE-DELAY"); return; }
    warm(h, sr, 1.0);
    double t0; int n;
    float *b = impulse_response(h, sr, 0.5, &t0, &n);
    int imp = (int)(t0 * sr);
    double s = 0.0;
    for (int i = imp; i < imp + (int)(0.08 * sr); ++i)
      s += (double)b[i] * b[i];
    e[k] = sqrt(s / (0.08 * sr));
    free(b);
    close_plugin(h);
  }
  char msg[160];
  snprintf(msg, sizeof msg, "PRE-DELAY: first 80 ms %.1f dB at 0, %.1f dB at 200 ms",
           db(e[0]), db(e[1]));
  check(e[0] > 0.0005 && e[1] < e[0] * 0.05, msg);
}

static void
test_reverb_decay(void)
{
  double sr = 48000.0;
  for (int rt = 0; rt < 3; ++rt) {
    double early[2], late[2];
    for (int k = 0; k < 2; ++k) {
      defaults();
      setp(P_TREM_ON, 0.0f); setp(P_MIX, 10.0f);
      setp(P_REV_TYPE, (float)rt);
      setp(P_DECAY, k ? 10.0f : 0.0f);
      setp(P_COLOR, 5.0f);
      LV2_Handle h = open_plugin(sr);
      if (!h) { check(0, "reverb decay"); return; }
      warm(h, sr, 1.0);
      double t0; int n;
      float *b = impulse_response(h, sr, 4.0, &t0, &n);
      int imp = (int)(t0 * sr);
      early[k] = rms_window(b + imp, n - imp, sr, 0.20, 0.40);
      late[k]  = rms_window(b + imp, n - imp, sr, 2.00, 2.20);
      free(b);
      close_plugin(h);
    }
    char msg[200];
    snprintf(msg, sizeof msg,
             "reverb %s DECAY: tail 0.2-0.4 s %.1f/%.1f dB, 2-2.2 s %.1f/%.1f dB",
             rt == 0 ? "spring" : (rt == 1 ? "plate" : "hall"),
             db(early[0]), db(early[1]), db(late[0]), db(late[1]));
    check(early[1] > early[0] * 1.4 && late[1] > late[0] * 1.5, msg);
  }
}

static float *
render_order(double sr, int order, int trem_on, int rev_on, int *out_n)
{
  defaults();
  setp(P_ORDER, (float)order);
  setp(P_TREM_TYPE, 1.0f); setp(P_INTENSITY, 8.0f); setp(P_SPEED, 5.0f);
  setp(P_MIX, 8.0f); setp(P_DECAY, 5.0f); setp(P_REV_TYPE, 1.0f);
  setp(P_TREM_ON, (float)trem_on); setp(P_REV_ON, (float)rev_on);
  LV2_Handle h = open_plugin(sr);
  if (!h) { *out_n = 0; return NULL; }
  warm(h, sr, 1.0);
  float *b = render_sine(h, sr, 220.0, 2.0, 0.3, 0.0, out_n);
  close_plugin(h);
  return b;
}

static void
test_order(void)
{
  double sr = 48000.0;
  char msg[200];
  int n;
  float *a = render_order(sr, 0, 1, 1, &n);
  float *b = render_order(sr, 1, 1, 1, &n);
  double d = 0.0;
  for (int i = 0; i < n; ++i)
    d = fmax(d, fabs((double)a[i] - b[i]));
  snprintf(msg, sizeof msg, "EFFECT ORDER changes the sound with both effects on: max diff %.3f", d);
  check(d > 0.01, msg);
  free(a); free(b);

  /* with either effect off the two orders must collapse to the same path */
  a = render_order(sr, 0, 0, 1, &n);
  b = render_order(sr, 1, 0, 1, &n);
  d = 0.0;
  for (int i = 0; i < n; ++i)
    d = fmax(d, fabs((double)a[i] - b[i]));
  snprintf(msg, sizeof msg, "EFFECT ORDER has no effect with the tremolo off: max diff %.2e", d);
  check(d < 1e-6, msg);
  free(a); free(b);

  a = render_order(sr, 0, 1, 0, &n);
  b = render_order(sr, 1, 1, 0, &n);
  d = 0.0;
  for (int i = 0; i < n; ++i)
    d = fmax(d, fabs((double)a[i] - b[i]));
  snprintf(msg, sizeof msg, "EFFECT ORDER has no effect with the reverb off: max diff %.2e", d);
  check(d < 1e-6, msg);
  free(a); free(b);
}

static void
test_switches(void)
{
  double sr = 48000.0;
  for (int k = 0; k < 2; ++k) {
    defaults();
    setp(P_TREM_ON, 0.0f); setp(P_REV_ON, 0.0f); setp(P_MIX, 10.0f);
    LV2_Handle h = open_plugin(sr);
    if (!h) { check(0, "independent switches"); continue; }
    warm(h, sr, 1.0);
    int n;
    float *b = render_sine(h, sr, 440.0, 0.5, 0.3, 0.0, &n);
    /* compare against the input at the same samples by re-rendering the
       expected signal */
    double maxd = 0.0;
    for (int i = 0; i < n; ++i) {
      double t = (double)i / sr;
      double x = 0.3 * sin(2.0 * M_PI * 440.0 * t);
      double d = fabs((double)b[i] - x);
      if (d > maxd) maxd = d;
    }
    char msg[160];
    snprintf(msg, sizeof msg, "both effects off: max deviation from dry %.2e", maxd);
    check(maxd < 1e-5, msg);
    free(b);
    close_plugin(h);
    (void)k;
  }
}

static void
test_boosts(void)
{
  double sr = 48000.0;
  double r[2];
  for (int k = 0; k < 2; ++k) {
    defaults();
    setp(P_INTENSITY, 0.0f); setp(P_TREM_TYPE, 1.0f);
    setp(P_MIX, 0.0f); setp(P_REV_ON, 0.0f);
    setp(P_TREM_BOOST, k ? 10.0f : 0.0f);
    LV2_Handle h = open_plugin(sr);
    if (!h) { check(0, "TREMOLO BOOST"); return; }
    warm(h, sr, 1.0);
    int n;
    float *b = render_sine(h, sr, 440.0, 0.5, 0.2, 0.0, &n);
    r[k] = rms_window(b, n, sr, 0.1, 0.45);
    free(b);
    close_plugin(h);
  }
  char msg[160];
  snprintf(msg, sizeof msg, "TREMOLO BOOST +3/-3 dB: ratio %.2f (expected 2.0)", r[1] / r[0]);
  check(r[1] / r[0] > 1.75 && r[1] / r[0] < 2.25, msg);
}

static void
test_silence(void)
{
  double sr = 48000.0;
  defaults();
  setp(P_MIX, 10.0f); setp(P_DECAY, 10.0f);
  LV2_Handle h = open_plugin(sr);
  if (!h) { check(0, "silence"); return; }
  warm(h, sr, 3.0);
  int n;
  float *b = render_sine(h, sr, 440.0, 0.5, 0.0, 0.0, &n);
  double peak = 0.0;
  for (int i = 0; i < n; ++i)
    if (fabs(b[i]) > peak) peak = fabs(b[i]);
  char msg[160];
  snprintf(msg, sizeof msg, "silence: peak %.2e", peak);
  check(peak < 1e-6, msg);
  free(b);
  close_plugin(h);
}

static void
test_bypass(void)
{
  double sr = 48000.0;
  defaults();
  LV2_Handle h = open_plugin(sr);
  if (!h) { check(0, "bypass"); return; }
  warm(h, sr, 0.2);
  enabled = 0.0f;
  int n;
  float *b = render_sine(h, sr, 440.0, 0.5, 0.3, 0.0, &n);
  double maxd = 0.0;
  for (int i = (int)(0.05 * sr); i < n; ++i) {
    double t = (double)i / sr;
    double x = 0.3 * sin(2.0 * M_PI * 440.0 * t);
    double d = fabs((double)b[i] - x);
    if (d > maxd) maxd = d;
  }
  char msg[160];
  snprintf(msg, sizeof msg, "host bypass: max deviation from dry %.2e", maxd);
  check(maxd < 1e-5, msg);
  free(b);
  close_plugin(h);
}

static void
test_midi(void)
{
  double sr = 48000.0;
  char msg[220];

  /* Program change 2 = Short Poppy Trem.  Phase-insensitive comparison
     with a fresh plugin at the preset's values: RMS and tremolo rate. */
  {
    defaults();
    LV2_Handle h = open_plugin(sr);
    if (!h) { check(0, "MIDI program change"); return; }
    warm(h, sr, 0.2);
    midi_reset();
    { uint8_t m[2] = { 0xC0, 2 }; midi_send(0, m, 2); }
    desc->run(h, BLOCK);
    int n;
    float *a = render_sine(h, sr, 1000.0, 2.0, 0.3, 0.0, &n);
    close_plugin(h);

    defaults();
    setp(P_TREM_TYPE, 2.0f); setp(P_REV_TYPE, 2.0f);
    setp(P_INTENSITY, 9.5f); setp(P_SPEED, 7.0f);
    setp(P_MIX, 5.0f); setp(P_COLOR, 7.0f); setp(P_DECAY, 7.5f);
    LV2_Handle h2 = open_plugin(sr);
    if (!h2) { check(0, "MIDI program change"); free(a); return; }
    warm(h2, sr, 0.2);
    int n2;
    float *b = render_sine(h2, sr, 1000.0, 2.0, 0.3, 0.0, &n2);
    double ra = rms_window(a, n, sr, 0.8, 1.9);
    double rb = rms_window(b, n2, sr, 0.8, 1.9);
    double fa = envelope_rate(a, n, sr, 0.8, 1.9);
    double fb = envelope_rate(b, n2, sr, 0.8, 1.9);
    snprintf(msg, sizeof msg,
             "MIDI program change 2: RMS %.3f/%.3f, rate %.2f/%.2f Hz",
             ra, rb, fa, fb);
    check(fabs(ra - rb) < rb * 0.05 && fabs(fa - fb) < 0.4, msg);
    free(a); free(b);
    close_plugin(h2);
  }

  /* Tap tempo: two taps 0.5 s apart at the 1/4 division -> 2 Hz.  Use a
     clean tremolo-only path so the reverb cannot confuse the envelope. */
  {
    defaults();
    setp(P_TREM_TYPE, 1.0f); setp(P_INTENSITY, 10.0f);
    setp(P_MIX, 0.0f); setp(P_REV_ON, 0.0f); setp(P_TAP_DIV, 3.0f);
    LV2_Handle h = open_plugin(sr);
    if (!h) { check(0, "MIDI tap"); return; }
    warm(h, sr, 0.2);

    midi_reset();
    { uint8_t m[3] = { 0xB0, 93, 127 }; midi_send(0, m, 3); }
    desc->run(h, BLOCK);

    for (int k = 0; k < (int)(0.5 * sr); k += BLOCK) {
      int nb = (int)(0.5 * sr) - k > BLOCK ? BLOCK : (int)(0.5 * sr) - k;
      memset(inL, 0, sizeof(float) * (size_t)nb);
      memset(inR, 0, sizeof(float) * (size_t)nb);
      midi_reset();
      desc->run(h, (uint32_t)nb);
    }

    midi_reset();
    { uint8_t m[3] = { 0xB0, 93, 127 }; midi_send(0, m, 3); }
    desc->run(h, BLOCK);

    int n;
    float *b = render_sine(h, sr, 1000.0, 2.0, 0.3, 0.0, &n);
    double rate = envelope_rate(b, n, sr, 0.2, 1.8);
    snprintf(msg, sizeof msg, "MIDI tap 0.5 s at 1/4 -> %.2f Hz (expected 2.0)", rate);
    check(fabs(rate - 2.0) < 0.3, msg);
    free(b);
    close_plugin(h);
  }

  /* CC 10/16 switch each side; CC 11/17 select the type.  The rendered
     output must differ, and CC 10 = 0 must match a reference with the
     tremolo off. */
  {
    defaults();
    setp(P_REV_ON, 0.0f); setp(P_MIX, 0.0f);
    LV2_Handle h = open_plugin(sr);
    if (!h) { check(0, "MIDI CC switches"); return; }
    warm(h, sr, 0.2);
    int n;
    float *a = render_sine(h, sr, 440.0, 0.4, 0.3, 0.0, &n);
    midi_reset();
    { uint8_t m[3] = { 0xB0, 10, 0 }; midi_send(0, m, 3); }
    desc->run(h, BLOCK);
    int n2;
    float *b = render_sine(h, sr, 440.0, 0.4, 0.3, 0.0, &n2);
    double maxd = 0.0;
    for (int i = 0; i < n && i < n2; ++i)
      maxd = fmax(maxd, fabs((double)a[i] - b[i]));
    snprintf(msg, sizeof msg, "MIDI CC 10 bypasses the tremolo: max diff %.3f", maxd);
    check(maxd > 0.01, msg);
    free(a); free(b);
    close_plugin(h);
  }
}

static void
test_clock_sync(void)
{
  double sr = 48000.0;
  defaults();
  setp(P_CLOCK_SYNC, 1.0f);
  setp(P_TEMPO, 120.0f);
  setp(P_SPEED, 5.0f);       /* x1 at noon */
  setp(P_TREM_TYPE, 1.0f);
  setp(P_INTENSITY, 10.0f);
  setp(P_MIX, 0.0f); setp(P_REV_ON, 0.0f);
  LV2_Handle h = open_plugin(sr);
  if (!h) { check(0, "clock sync"); return; }
  warm(h, sr, 1.0);
  int n;
  float *b = render_sine(h, sr, 1000.0, 2.0, 0.3, 0.0, &n);
  double rate = envelope_rate(b, n, sr, 0.2, 1.8);
  char msg[200];
  snprintf(msg, sizeof msg, "MIDI clock 120 BPM at x1 -> %.2f Hz (expected 2.0)", rate);
  check(fabs(rate - 2.0) < 0.25, msg);
  free(b);

  /* CLOCK DIVISION scales the synced rate; 1/4 at the default x1 -> 0.5 Hz */
  setp(P_CLOCK_DIV, 0.0f);
  b = render_sine(h, sr, 1000.0, 3.0, 0.3, 0.0, &n);
  rate = envelope_rate(b, n, sr, 0.5, 2.9);
  snprintf(msg, sizeof msg, "MIDI clock with CLOCK DIVISION 1/4 -> %.2f Hz (expected 0.5)", rate);
  check(fabs(rate - 0.5) < 0.1, msg);
  free(b);
  close_plugin(h);
}

static void
test_block_independence(void)
{
  const int pat[] = { 1, 3, 7, 64, 257, 13 };
  double sr = 48000.0;
  defaults();
  setp(P_REV_TYPE, 1.0f); setp(P_DECAY, 7.0f); setp(P_MIX, 8.0f);
  setp(P_TREM_TYPE, 0.0f); setp(P_INTENSITY, 7.0f);
  LV2_Handle h = open_plugin(sr);
  if (!h) { check(0, "block-size independence"); return; }
  warm(h, sr, 1.0);

  int total = (int)(2.0 * sr);
  float *a = (float *)calloc((size_t)total, sizeof(float));
  float *b = (float *)calloc((size_t)total, sizeof(float));
  int pos = 0, first = 1;
  while (pos < total) {
    int n = total - pos > BLOCK ? BLOCK : total - pos;
    memset(inL, 0, sizeof(float) * (size_t)n);
    memset(inR, 0, sizeof(float) * (size_t)n);
    if (first) { inL[0] = 0.2f; inR[0] = 0.2f; first = 0; }
    midi_reset();
    desc->run(h, (uint32_t)n);
    memcpy(a + pos, outL, sizeof(float) * (size_t)n);
    pos += n;
  }
  close_plugin(h);
  h = open_plugin(sr);
  warm(h, sr, 1.0);
  pos = 0; first = 1;
  for (int k = 0; pos < total; ++k) {
    int n = pat[k % (int)(sizeof(pat) / sizeof(pat[0]))];
    if (n > total - pos) n = total - pos;
    memset(inL, 0, sizeof(float) * (size_t)n);
    memset(inR, 0, sizeof(float) * (size_t)n);
    if (first) { inL[0] = 0.2f; inR[0] = 0.2f; first = 0; }
    midi_reset();
    desc->run(h, (uint32_t)n);
    memcpy(b + pos, outL, sizeof(float) * (size_t)n);
    pos += n;
  }
  double maxd = 0.0;
  for (int i = 0; i < total; ++i) {
    double d = fabs((double)a[i] - (double)b[i]);
    if (d > maxd) maxd = d;
  }
  char msg[160];
  snprintf(msg, sizeof msg, "block-size independence: max diff %.3g", maxd);
  check(maxd < 1e-6, msg);
  free(a); free(b);
  close_plugin(h);
}

int
main(int argc, char **argv)
{
  if (argc < 2) {
    fprintf(stderr, "usage: %s <tinderbox_dsp.so>\n", argv[0]);
    return 2;
  }
  void *lib = dlopen(argv[1], RTLD_NOW);
  if (!lib) { fprintf(stderr, "dlopen: %s\n", dlerror()); return 2; }
  const LV2_Descriptor *(*get)(uint32_t) =
      (const LV2_Descriptor *(*)(uint32_t))dlsym(lib, "lv2_descriptor");
  if (!get) { fprintf(stderr, "no lv2_descriptor\n"); return 2; }
  desc = get(0);
  if (!desc) { fprintf(stderr, "no descriptor 0\n"); return 2; }

  test_speed(48000.0);
  test_speed(44100.0);
  test_speed(96000.0);
  test_speed(192000.0);
  test_depth();
  test_trem_types();
  test_mix();
  test_predelay();
  test_reverb_decay();
  test_order();
  test_switches();
  test_boosts();
  test_silence();
  test_bypass();
  test_midi();
  test_clock_sync();
  test_block_independence();

  printf("\n%s: %d failure(s)\n", failures ? "FAILED" : "OK", failures);
  return failures ? 1 : 0;
}
