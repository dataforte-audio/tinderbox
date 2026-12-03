# Tinderbox - tremolo and reverb
#
# Built with DPF: one codebase -> LV2 (+ modgui), VST3, CLAP and a JACK
# standalone app. The DSP is the faust-generated class in src/.
#
# Targets:
#   make               build all formats into bin/
#   make NOUI=true     DSP only (build hosts without cairo/X11)
#   make FORMATS=vst3  only the listed formats, colon-separated (used by the
#                      CI releases: FORMATS=lv2_sep:vst3:clap / vst3 / au)
#   make install       install the LV2 bundle into $(INSTALL_DIR)
#   make install-all   also VST3 and CLAP into $(VST3_DIR) / $(CLAP_DIR)
#   make test          LV2 C-API test harness (DSP behaviour)
#   make test-ui       drive the real UI under Xvfb (needs xvfb-run, XTest)
#   make test-modgui   check the modgui in headless Chrome (needs PIL)
#   make test-clap     CLAP load/process smoke test
#   make test-all      all of the above
#   make dsp           regenerate src/tinderbox.cc from the .dsp
#   make brand         regenerate plugins/Tinderbox/BrandPath.hpp (needs fontTools)
#   make presets       regenerate plugins/Tinderbox/Presets.hpp from presets/*.json
#   make screenshot    re-render screenshot.png (README image) from the artwork
#   make modgui        re-render the modgui images from the artwork
#   make clean

PLUG    := tinderbox
BUNDLE  := bin/$(PLUG).lv2
DSP     := src/$(PLUG).dsp
CC_GEN  := src/$(PLUG).cc

PREFIX      ?= /usr
INSTALL_DIR ?= $(PREFIX)/lib/lv2
VST3_DIR    ?= $(PREFIX)/lib/vst3
CLAP_DIR    ?= $(PREFIX)/lib/clap
BIN_DIR     ?= $(PREFIX)/bin

# Formats built into bin/ (passed to the plugin makefile). The default
# builds everything locally; the release workflow overrides it per
# platform with a colon-separated list, so the value needs no shell
# quoting: FORMATS=lv2_sep:vst3:clap (Linux), FORMATS=vst3 (Windows),
# FORMATS=au (macOS).
TARGETS ?= lv2_sep vst3 clap jack
ifneq ($(FORMATS),)
TARGETS := $(subst :, ,$(FORMATS))
endif
WITH_LV2 := $(if $(filter lv2 lv2_sep,$(TARGETS)),true,false)

# Path to the guitarix dsp2cc tool (used by 'make dsp' only; the
# checked-in generated C++ builds without it).
DSP2CC  ?= /home/tst/Fun/guitarix/trunk/tools/dsp2cc

TTL_GEN := dpf/utils/lv2_ttl_generator

.PHONY: screenshot all plugin ttl dsp brand presets modgui install install-all test test-clap test-ui test-modgui test-all cpu clean distclean

all: ttl

# queried by the CI action before building
features:
	@echo "features: LV2 (DSP+UI+modgui), VST3, CLAP, JACK standalone"

dpf/Makefile.plugins.mk:
	git submodule update --init --recursive

$(TTL_GEN): dpf/Makefile.plugins.mk
	$(MAKE) -C dpf/utils/lv2-ttl-generator

plugin: dpf/Makefile.plugins.mk
	$(MAKE) -C plugins/Tinderbox NOUI=$(NOUI) TARGETS="$(TARGETS)"

ifeq ($(WITH_LV2),true)
# generate the LV2 TTL (incl. presets.ttl from the plugin programs) and
# add the static modgui
ttl: plugin $(TTL_GEN)
	EXE_WRAPPER="$(EXE_WRAPPER)" dpf/utils/generate-ttl.sh bin
	# DPF prefixes audio port symbols with "lv2_"; restore the short
	# "in"/"out_l"/"out_r" symbols used by the artwork and pedalboards.
	# -i.bak works with both GNU sed (Linux) and BSD sed (macOS)
	sed -i.bak -e 's/lv2:symbol "lv2_in_l"/lv2:symbol "in_l"/' \
	           -e 's/lv2:symbol "lv2_in_r"/lv2:symbol "in_r"/' \
	           -e 's/lv2:symbol "lv2_out_l"/lv2:symbol "out_l"/' \
	           -e 's/lv2:symbol "lv2_out_r"/lv2:symbol "out_r"/' $(BUNDLE)/$(PLUG)_dsp.ttl
	rm -f $(BUNDLE)/$(PLUG)_dsp.ttl.bak
	rm -rf $(BUNDLE)/modgui
	if [ -f modgui/modgui.ttl ]; then \
	  cp -r modgui $(BUNDLE)/modgui; \
	  mv $(BUNDLE)/modgui/modgui.ttl $(BUNDLE)/modgui.ttl; \
	fi
else
ttl: plugin
	@echo "TARGETS=$(TARGETS): no LV2 bundle, skipping the TTL/modgui step"
endif

dsp:
	python3 $(DSP2CC) --init-type=plugin-lv2 -double -o $(CC_GEN) $(DSP)

brand:
	python3 tools/gen_brand.py

presets:
	python3 tools/gen_presets.py presets/tinderbox.json plugins/Tinderbox/Presets.hpp

build/render_modgui: tools/render_modgui.cpp plugins/Tinderbox/Artwork.hpp
	mkdir -p build
	$(CXX) -O2 -std=c++17 -Wall -o $@ $< $$(pkg-config --cflags --libs cairo)

modgui: build/render_modgui
	build/render_modgui modgui

# README image: the pedal at its default settings, 1.5x the design size
screenshot: build/render_modgui
	build/render_modgui --preview screenshot.png 1.5

install: ttl
	mkdir -p "$(DESTDIR)$(INSTALL_DIR)"
	rm -rf "$(DESTDIR)$(INSTALL_DIR)/$(PLUG).lv2"
	cp -r $(BUNDLE) "$(DESTDIR)$(INSTALL_DIR)/"

install-all: install
	mkdir -p "$(DESTDIR)$(VST3_DIR)" "$(DESTDIR)$(CLAP_DIR)" "$(DESTDIR)$(BIN_DIR)"
	rm -rf "$(DESTDIR)$(VST3_DIR)/$(PLUG).vst3"
	cp -r bin/$(PLUG).vst3 "$(DESTDIR)$(VST3_DIR)/"
	cp bin/$(PLUG).clap "$(DESTDIR)$(CLAP_DIR)/"
	cp bin/$(PLUG) "$(DESTDIR)$(BIN_DIR)/$(PLUG)"

test: ttl
	$(CC) -O2 -o build/tb_test tests/tb_test.c -ldl -lm
	build/tb_test $(CURDIR)/$(BUNDLE)/$(PLUG)_dsp.so

# Drives the real UI under Xvfb with XTest: host->UI values, knob drags,
# wheel, double-click reset, selector and footswitch clicks, resizing and a
# program change.
# Ports: in_l 0, in_r 1, out_l 2, out_r 3, events 4, trem_type 5 ...
# tap 23, lv2_enabled 24.
UI_SHOTS ?= build/ui-shots
test-ui: ttl
	mkdir -p build $(UI_SHOTS)
	$(CC) -O2 -o build/ui_test tests/ui_test.c -ldl -lm -lX11 -lXtst
	xvfb-run -a -s "-screen 0 1400x1400x24" build/ui_test \
	  $(CURDIR)/$(BUNDLE)/$(PLUG)_ui.so http://dataforte.net/plugins/$(PLUG) \
	  $(CURDIR)/$(BUNDLE)/ 320x620 portmap:lv2_enabled=24 \
	  size:320x620 shot:$(UI_SHOTS)/default.png \
	  set:5=0 set:6=0 set:7=5 set:8=5 set:9=5 set:10=5 set:11=5 set:12=0 set:13=5 set:14=5 set:15=0 set:16=1 set:17=1 set:18=3 set:19=0 set:20=3 set:21=120 set:22=0 set:23=0 shot:$(UI_SHOTS)/host-values.png \
	  drag:70,265,-50 expect:7\>5 \
	  wheel:70,445,5 expect:8\>5 \
	  dclick:70,445 expect:8=5 \
	  click:85,350 expect:5=1 \
	  click:85,350 expect:5=2 \
	  click:85,350 expect:5=0 \
	  click:235,350 expect:6=1 \
	  click:235,350 expect:6=2 \
	  click:235,350 expect:6=0 \
	  click:270,160 expect:15=1 \
	  click:270,160 expect:15=0 \
	  click:85,555 expect:16=0 \
	  click:85,555 expect:16=1 \
	  click:235,555 expect:17=0 \
	  click:235,555 expect:17=1 \
	  click:160,505 expect:23=0 \
	  click:160,570 expect:24=0 \
	  click:160,570 expect:24=1 \
	  resize:640x1240 size:640x1240 shot:$(UI_SHOTS)/640x1240.png \
	  drag:160,365,40 expect:11\<5 \
	  resize:480x300 shot:$(UI_SHOTS)/letterbox.png \
	  resize:320x620 \
	  program:0,1 shot:$(UI_SHOTS)/preset.png

# CLAP: load through the factory, activate, process, list parameters
test-clap: ttl
	mkdir -p build
	$(CC) -O2 -std=c11 -Idpf/distrho/src -o build/clap_check tests/clap_check.c -ldl -lm
	build/clap_check bin/$(PLUG).clap net.dataforte.$(PLUG) 20

test-all: test test-clap test-ui test-modgui

cpu: ttl
	$(CC) -O2 -o build/tb_cpu tests/tb_cpu.c -ldl -lm
	build/tb_cpu $(CURDIR)/$(BUNDLE)/$(PLUG)_dsp.so

# Renders the modgui in headless Chrome at the default values and checks
# every control against the cairo artwork (needs google-chrome + PIL).
test-modgui: build/render_modgui modgui
	build/render_modgui --preview build/modgui-ref.png 1.6 \
	  0 0 5 5 5 5 5 0 5 5 0 1 1 3 0 3 120 0 0 0 > /dev/null
	python3 tests/modgui_check.py modgui build build/modgui-ref.png \
	  intensity=5:0:10 mix=5:0:10 decay=5:0:10 speed=5:0:10 color=5:0:10 \
	  trem_boost=5:0:10 predelay=0:0:10 rev_boost=5:0:10 \
	  trem_type=0:0:2 rev_type=0:0:2 order=0:0:1 \
	  trem_on=1:0:1 rev_on=1:0:1 led=on
	# a second render with the effects off checks the footswitch/LED frames
	build/render_modgui --preview build/modgui-ref2.png 1.6 \
	  2 2 9 7 5 8 8 0 5 5 1 0 0 3 0 3 120 0 0 0 > /dev/null
	python3 tests/modgui_check.py modgui build build/modgui-ref2.png \
	  intensity=9:0:10 mix=5:0:10 decay=8:0:10 speed=7:0:10 color=8:0:10 \
	  trem_boost=5:0:10 predelay=0:0:10 rev_boost=5:0:10 \
	  trem_type=2:0:2 rev_type=2:0:2 order=1:0:1 \
	  trem_on=0:0:1 rev_on=0:0:1 led=on
	# bypassed: the bypass light is dark and the footswitches are on
	build/render_modgui --preview build/modgui-ref3.png 1.6 \
	  0 0 5 5 5 5 5 0 5 5 0 1 1 3 0 3 120 0 0 1 > /dev/null
	python3 tests/modgui_check.py modgui build build/modgui-ref3.png \
	  intensity=5:0:10 mix=5:0:10 decay=5:0:10 speed=5:0:10 color=5:0:10 \
	  trem_boost=5:0:10 predelay=0:0:10 rev_boost=5:0:10 \
	  trem_type=0:0:2 rev_type=0:0:2 order=0:0:1 \
	  trem_on=1:0:1 rev_on=1:0:1 led=off
	python3 tests/modgui_ports_check.py $(BUNDLE)/$(PLUG)_dsp.ttl modgui/icon.html

clean:
	$(MAKE) -C plugins/Tinderbox clean
	rm -rf bin build

distclean: clean
	$(MAKE) -C dpf clean

# --- website fragment -------------------------------------------------------
# site/ holds the page data (plugin.json, body.md) plus a hero render and one
# image per preset, generated from the artwork. `make site-check` compares a
# digest of the inputs with site/.render-stamp, so a fragment that no longer
# matches its artwork fails CI without needing a renderer.
site: build/render_modgui
	python3 tools/gen_site.py

site-check:
	python3 tools/gen_site.py --check

.PHONY: site site-check
