// generated from file 'src/tinderbox.dsp' by dsp2cc:
// Code generated with Faust 2.85.9 (https://faust.grame.fr)


namespace tinderbox {
class mydspSIG0 {
	
  private:
	
	int iVec2[2];
	int iRec7[2];
	int fSampleRate;
	
  public:
	
	int getNumInputsmydspSIG0() {
		return 0;
	}
	int getNumOutputsmydspSIG0() {
		return 1;
	}
	
	void instanceInitmydspSIG0(int sample_rate) {
		fSampleRate = sample_rate;
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec7[l5] = 0;
		}
	}
	
	void fillmydspSIG0(int count, double* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec7[0] = (iVec2[1] + iRec7[1]) % 65536;
			table[i1] = std::sin(9.587379924285257e-05 * static_cast<double>(iRec7[0]));
			iVec2[1] = iVec2[0];
			iRec7[1] = iRec7[0];
		}
	}

};

static mydspSIG0* newmydspSIG0() { return (mydspSIG0*)new mydspSIG0(); }
static void deletemydspSIG0(mydspSIG0* dsp) { delete dsp; }

static double ftbl0mydspSIG0[65536];


class Dsp: public PluginLV2 {
private:
	uint32_t fSampleRate;
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT	*fEntry0_;
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT	*fHslider0_;
	double fRec0[2];
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT	*fEntry1_;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT	*fHslider1_;
	double fRec2[2];
	double fConst0;
	double fConst1;
	double fConst2;
	double fConst3;
	double fConst4;
	double fVec1[2];
	FAUSTFLOAT fEntry2;
	FAUSTFLOAT	*fEntry2_;
	FAUSTFLOAT fEntry3;
	FAUSTFLOAT	*fEntry3_;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT	*fHslider2_;
	double fRec9[2];
	FAUSTFLOAT fEntry4;
	FAUSTFLOAT	*fEntry4_;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT	*fHslider3_;
	double fRec10[2];
	double fConst5;
	double fRec8[2];
	double fConst6;
	double fConst7;
	double fRec6[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT	*fHslider4_;
	double fRec11[2];
	double fConst8;
	double fConst9;
	double fConst10;
	double fRec12[2];
	double fConst11;
	double fConst12;
	double fConst13;
	double fRec13[2];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT	*fHslider5_;
	double fRec14[2];
	FAUSTFLOAT fEntry5;
	FAUSTFLOAT	*fEntry5_;
	double fRec15[2];
	FAUSTFLOAT fEntry6;
	FAUSTFLOAT	*fEntry6_;
	double fRec16[2];
	int IOTA0;
	double fVec3[65536];
	FAUSTFLOAT fHslider6;
	FAUSTFLOAT	*fHslider6_;
	double fRec17[2];
	double fConst14;
	double fVec4[256];
	double fConst15;
	int iConst16;
	int iConst17;
	double fConst18;
	double fConst19;
	int iConst20;
	double fConst21;
	double fVec5[256];
	double fConst22;
	int iConst23;
	int iConst24;
	double fConst25;
	double fConst26;
	int iConst27;
	double fConst28;
	double fVec6[512];
	double fConst29;
	int iConst30;
	int iConst31;
	double fConst32;
	double fConst33;
	int iConst34;
	double fConst35;
	double fVec7[512];
	double fConst36;
	int iConst37;
	int iConst38;
	double fConst39;
	double fConst40;
	int iConst41;
	double fConst42;
	double fVec8[1024];
	double fConst43;
	int iConst44;
	int iConst45;
	double fConst46;
	double fConst47;
	int iConst48;
	double fConst49;
	double fVec9[1024];
	double fConst50;
	int iConst51;
	int iConst52;
	double fConst53;
	double fConst54;
	int iConst55;
	double fConst56;
	double fVec10[2048];
	double fVec11[4096];
	double fVec12[4096];
	double fVec13[8192];
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT	*fHslider7_;
	double fRec18[2];
	double fVec14[16384];
	double fConst57;
	double fRec19[2];
	double fVec15[2];
	double fRec5[2];
	double fRec4[2];
	double fVec16[16384];
	double fConst58;
	double fRec22[2];
	double fVec17[2];
	double fRec21[2];
	double fRec20[2];
	double fVec18[16384];
	double fConst59;
	double fRec25[2];
	double fVec19[2];
	double fRec24[2];
	double fRec23[2];
	double fVec20[16384];
	double fConst60;
	double fRec28[2];
	double fVec21[2];
	double fRec27[2];
	double fRec26[2];
	double fVec22[16384];
	double fConst61;
	double fRec31[2];
	double fVec23[2];
	double fRec30[2];
	double fRec29[2];
	double fVec24[16384];
	double fConst62;
	double fRec34[2];
	double fVec25[2];
	double fRec33[2];
	double fRec32[2];
	double fVec26[16384];
	double fConst63;
	double fRec37[2];
	double fVec27[2];
	double fRec36[2];
	double fRec35[2];
	double fVec28[16384];
	double fConst64;
	double fRec40[2];
	double fVec29[2];
	double fRec39[2];
	double fRec38[2];
	double fVec30[2];
	double fConst65;
	double fConst66;
	double fRec3[2];
	double fRec1[2];
	FAUSTFLOAT fEntry7;
	FAUSTFLOAT	*fEntry7_;
	double fRec41[2];
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT	*fHslider8_;
	double fRec42[2];
	double fVec31[2];
	double fRec43[2];
	double fRec44[2];
	double fVec32[2];
	double fRec49[2];
	double fRec50[2];
	double fVec33[65536];
	double fVec34[256];
	double fVec35[256];
	double fVec36[512];
	double fVec37[512];
	double fVec38[1024];
	double fVec39[1024];
	double fVec40[2048];
	double fVec41[4096];
	double fVec42[4096];
	double fVec43[8192];
	double fVec44[16384];
	double fConst67;
	double fRec51[2];
	double fVec45[2];
	double fRec48[2];
	double fRec47[2];
	double fVec46[16384];
	double fConst68;
	double fRec54[2];
	double fVec47[2];
	double fRec53[2];
	double fRec52[2];
	double fVec48[16384];
	double fConst69;
	double fRec57[2];
	double fVec49[2];
	double fRec56[2];
	double fRec55[2];
	double fVec50[16384];
	double fConst70;
	double fRec60[2];
	double fVec51[2];
	double fRec59[2];
	double fRec58[2];
	double fVec52[16384];
	double fConst71;
	double fRec63[2];
	double fVec53[2];
	double fRec62[2];
	double fRec61[2];
	double fVec54[16384];
	double fConst72;
	double fRec66[2];
	double fVec55[2];
	double fRec65[2];
	double fRec64[2];
	double fVec56[16384];
	double fConst73;
	double fRec69[2];
	double fVec57[2];
	double fRec68[2];
	double fRec67[2];
	double fVec58[16384];
	double fConst74;
	double fRec72[2];
	double fVec59[2];
	double fRec71[2];
	double fRec70[2];
	double fVec60[2];
	double fRec46[2];
	double fRec45[2];
	double fVec61[2];
	double fRec73[2];
	double fRec74[2];

	void connect(uint32_t port,void* data);
	void clear_state_f();
	void init(uint32_t sample_rate);
	void compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1);

	static void clear_state_f_static(PluginLV2*);
	static void init_static(uint32_t sample_rate, PluginLV2*);
	static void compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1, PluginLV2*);
	static void del_instance(PluginLV2 *p);
	static void connect_static(uint32_t port,void* data, PluginLV2 *p);
public:
	Dsp();
	~Dsp();
};



Dsp::Dsp()
	: PluginLV2() {
	version = PLUGINLV2_VERSION;
	id = "tinderbox";
	name = N_("Tinderbox");
	mono_audio = 0;
	stereo_audio = compute_static;
	set_samplerate = init_static;
	activate_plugin = 0;
	connect_ports = connect_static;
	clear_state = clear_state_f_static;
	delete_instance = del_instance;
}

Dsp::~Dsp() {
}

inline void Dsp::clear_state_f()
{
	for (int l0 = 0; l0 < 2; l0 = l0 + 1) iVec0[l0] = 0;
	for (int l1 = 0; l1 < 2; l1 = l1 + 1) fRec0[l1] = 0.0;
	for (int l2 = 0; l2 < 2; l2 = l2 + 1) fRec2[l2] = 0.0;
	for (int l3 = 0; l3 < 2; l3 = l3 + 1) fVec1[l3] = 0.0;
	for (int l6 = 0; l6 < 2; l6 = l6 + 1) fRec9[l6] = 0.0;
	for (int l7 = 0; l7 < 2; l7 = l7 + 1) fRec10[l7] = 0.0;
	for (int l8 = 0; l8 < 2; l8 = l8 + 1) fRec8[l8] = 0.0;
	for (int l9 = 0; l9 < 2; l9 = l9 + 1) fRec6[l9] = 0.0;
	for (int l10 = 0; l10 < 2; l10 = l10 + 1) fRec11[l10] = 0.0;
	for (int l11 = 0; l11 < 2; l11 = l11 + 1) fRec12[l11] = 0.0;
	for (int l12 = 0; l12 < 2; l12 = l12 + 1) fRec13[l12] = 0.0;
	for (int l13 = 0; l13 < 2; l13 = l13 + 1) fRec14[l13] = 0.0;
	for (int l14 = 0; l14 < 2; l14 = l14 + 1) fRec15[l14] = 0.0;
	for (int l15 = 0; l15 < 2; l15 = l15 + 1) fRec16[l15] = 0.0;
	for (int l16 = 0; l16 < 65536; l16 = l16 + 1) fVec3[l16] = 0.0;
	for (int l17 = 0; l17 < 2; l17 = l17 + 1) fRec17[l17] = 0.0;
	for (int l18 = 0; l18 < 256; l18 = l18 + 1) fVec4[l18] = 0.0;
	for (int l19 = 0; l19 < 256; l19 = l19 + 1) fVec5[l19] = 0.0;
	for (int l20 = 0; l20 < 512; l20 = l20 + 1) fVec6[l20] = 0.0;
	for (int l21 = 0; l21 < 512; l21 = l21 + 1) fVec7[l21] = 0.0;
	for (int l22 = 0; l22 < 1024; l22 = l22 + 1) fVec8[l22] = 0.0;
	for (int l23 = 0; l23 < 1024; l23 = l23 + 1) fVec9[l23] = 0.0;
	for (int l24 = 0; l24 < 2048; l24 = l24 + 1) fVec10[l24] = 0.0;
	for (int l25 = 0; l25 < 4096; l25 = l25 + 1) fVec11[l25] = 0.0;
	for (int l26 = 0; l26 < 4096; l26 = l26 + 1) fVec12[l26] = 0.0;
	for (int l27 = 0; l27 < 8192; l27 = l27 + 1) fVec13[l27] = 0.0;
	for (int l28 = 0; l28 < 2; l28 = l28 + 1) fRec18[l28] = 0.0;
	for (int l29 = 0; l29 < 16384; l29 = l29 + 1) fVec14[l29] = 0.0;
	for (int l30 = 0; l30 < 2; l30 = l30 + 1) fRec19[l30] = 0.0;
	for (int l31 = 0; l31 < 2; l31 = l31 + 1) fVec15[l31] = 0.0;
	for (int l32 = 0; l32 < 2; l32 = l32 + 1) fRec5[l32] = 0.0;
	for (int l33 = 0; l33 < 2; l33 = l33 + 1) fRec4[l33] = 0.0;
	for (int l34 = 0; l34 < 16384; l34 = l34 + 1) fVec16[l34] = 0.0;
	for (int l35 = 0; l35 < 2; l35 = l35 + 1) fRec22[l35] = 0.0;
	for (int l36 = 0; l36 < 2; l36 = l36 + 1) fVec17[l36] = 0.0;
	for (int l37 = 0; l37 < 2; l37 = l37 + 1) fRec21[l37] = 0.0;
	for (int l38 = 0; l38 < 2; l38 = l38 + 1) fRec20[l38] = 0.0;
	for (int l39 = 0; l39 < 16384; l39 = l39 + 1) fVec18[l39] = 0.0;
	for (int l40 = 0; l40 < 2; l40 = l40 + 1) fRec25[l40] = 0.0;
	for (int l41 = 0; l41 < 2; l41 = l41 + 1) fVec19[l41] = 0.0;
	for (int l42 = 0; l42 < 2; l42 = l42 + 1) fRec24[l42] = 0.0;
	for (int l43 = 0; l43 < 2; l43 = l43 + 1) fRec23[l43] = 0.0;
	for (int l44 = 0; l44 < 16384; l44 = l44 + 1) fVec20[l44] = 0.0;
	for (int l45 = 0; l45 < 2; l45 = l45 + 1) fRec28[l45] = 0.0;
	for (int l46 = 0; l46 < 2; l46 = l46 + 1) fVec21[l46] = 0.0;
	for (int l47 = 0; l47 < 2; l47 = l47 + 1) fRec27[l47] = 0.0;
	for (int l48 = 0; l48 < 2; l48 = l48 + 1) fRec26[l48] = 0.0;
	for (int l49 = 0; l49 < 16384; l49 = l49 + 1) fVec22[l49] = 0.0;
	for (int l50 = 0; l50 < 2; l50 = l50 + 1) fRec31[l50] = 0.0;
	for (int l51 = 0; l51 < 2; l51 = l51 + 1) fVec23[l51] = 0.0;
	for (int l52 = 0; l52 < 2; l52 = l52 + 1) fRec30[l52] = 0.0;
	for (int l53 = 0; l53 < 2; l53 = l53 + 1) fRec29[l53] = 0.0;
	for (int l54 = 0; l54 < 16384; l54 = l54 + 1) fVec24[l54] = 0.0;
	for (int l55 = 0; l55 < 2; l55 = l55 + 1) fRec34[l55] = 0.0;
	for (int l56 = 0; l56 < 2; l56 = l56 + 1) fVec25[l56] = 0.0;
	for (int l57 = 0; l57 < 2; l57 = l57 + 1) fRec33[l57] = 0.0;
	for (int l58 = 0; l58 < 2; l58 = l58 + 1) fRec32[l58] = 0.0;
	for (int l59 = 0; l59 < 16384; l59 = l59 + 1) fVec26[l59] = 0.0;
	for (int l60 = 0; l60 < 2; l60 = l60 + 1) fRec37[l60] = 0.0;
	for (int l61 = 0; l61 < 2; l61 = l61 + 1) fVec27[l61] = 0.0;
	for (int l62 = 0; l62 < 2; l62 = l62 + 1) fRec36[l62] = 0.0;
	for (int l63 = 0; l63 < 2; l63 = l63 + 1) fRec35[l63] = 0.0;
	for (int l64 = 0; l64 < 16384; l64 = l64 + 1) fVec28[l64] = 0.0;
	for (int l65 = 0; l65 < 2; l65 = l65 + 1) fRec40[l65] = 0.0;
	for (int l66 = 0; l66 < 2; l66 = l66 + 1) fVec29[l66] = 0.0;
	for (int l67 = 0; l67 < 2; l67 = l67 + 1) fRec39[l67] = 0.0;
	for (int l68 = 0; l68 < 2; l68 = l68 + 1) fRec38[l68] = 0.0;
	for (int l69 = 0; l69 < 2; l69 = l69 + 1) fVec30[l69] = 0.0;
	for (int l70 = 0; l70 < 2; l70 = l70 + 1) fRec3[l70] = 0.0;
	for (int l71 = 0; l71 < 2; l71 = l71 + 1) fRec1[l71] = 0.0;
	for (int l72 = 0; l72 < 2; l72 = l72 + 1) fRec41[l72] = 0.0;
	for (int l73 = 0; l73 < 2; l73 = l73 + 1) fRec42[l73] = 0.0;
	for (int l74 = 0; l74 < 2; l74 = l74 + 1) fVec31[l74] = 0.0;
	for (int l75 = 0; l75 < 2; l75 = l75 + 1) fRec43[l75] = 0.0;
	for (int l76 = 0; l76 < 2; l76 = l76 + 1) fRec44[l76] = 0.0;
	for (int l77 = 0; l77 < 2; l77 = l77 + 1) fVec32[l77] = 0.0;
	for (int l78 = 0; l78 < 2; l78 = l78 + 1) fRec49[l78] = 0.0;
	for (int l79 = 0; l79 < 2; l79 = l79 + 1) fRec50[l79] = 0.0;
	for (int l80 = 0; l80 < 65536; l80 = l80 + 1) fVec33[l80] = 0.0;
	for (int l81 = 0; l81 < 256; l81 = l81 + 1) fVec34[l81] = 0.0;
	for (int l82 = 0; l82 < 256; l82 = l82 + 1) fVec35[l82] = 0.0;
	for (int l83 = 0; l83 < 512; l83 = l83 + 1) fVec36[l83] = 0.0;
	for (int l84 = 0; l84 < 512; l84 = l84 + 1) fVec37[l84] = 0.0;
	for (int l85 = 0; l85 < 1024; l85 = l85 + 1) fVec38[l85] = 0.0;
	for (int l86 = 0; l86 < 1024; l86 = l86 + 1) fVec39[l86] = 0.0;
	for (int l87 = 0; l87 < 2048; l87 = l87 + 1) fVec40[l87] = 0.0;
	for (int l88 = 0; l88 < 4096; l88 = l88 + 1) fVec41[l88] = 0.0;
	for (int l89 = 0; l89 < 4096; l89 = l89 + 1) fVec42[l89] = 0.0;
	for (int l90 = 0; l90 < 8192; l90 = l90 + 1) fVec43[l90] = 0.0;
	for (int l91 = 0; l91 < 16384; l91 = l91 + 1) fVec44[l91] = 0.0;
	for (int l92 = 0; l92 < 2; l92 = l92 + 1) fRec51[l92] = 0.0;
	for (int l93 = 0; l93 < 2; l93 = l93 + 1) fVec45[l93] = 0.0;
	for (int l94 = 0; l94 < 2; l94 = l94 + 1) fRec48[l94] = 0.0;
	for (int l95 = 0; l95 < 2; l95 = l95 + 1) fRec47[l95] = 0.0;
	for (int l96 = 0; l96 < 16384; l96 = l96 + 1) fVec46[l96] = 0.0;
	for (int l97 = 0; l97 < 2; l97 = l97 + 1) fRec54[l97] = 0.0;
	for (int l98 = 0; l98 < 2; l98 = l98 + 1) fVec47[l98] = 0.0;
	for (int l99 = 0; l99 < 2; l99 = l99 + 1) fRec53[l99] = 0.0;
	for (int l100 = 0; l100 < 2; l100 = l100 + 1) fRec52[l100] = 0.0;
	for (int l101 = 0; l101 < 16384; l101 = l101 + 1) fVec48[l101] = 0.0;
	for (int l102 = 0; l102 < 2; l102 = l102 + 1) fRec57[l102] = 0.0;
	for (int l103 = 0; l103 < 2; l103 = l103 + 1) fVec49[l103] = 0.0;
	for (int l104 = 0; l104 < 2; l104 = l104 + 1) fRec56[l104] = 0.0;
	for (int l105 = 0; l105 < 2; l105 = l105 + 1) fRec55[l105] = 0.0;
	for (int l106 = 0; l106 < 16384; l106 = l106 + 1) fVec50[l106] = 0.0;
	for (int l107 = 0; l107 < 2; l107 = l107 + 1) fRec60[l107] = 0.0;
	for (int l108 = 0; l108 < 2; l108 = l108 + 1) fVec51[l108] = 0.0;
	for (int l109 = 0; l109 < 2; l109 = l109 + 1) fRec59[l109] = 0.0;
	for (int l110 = 0; l110 < 2; l110 = l110 + 1) fRec58[l110] = 0.0;
	for (int l111 = 0; l111 < 16384; l111 = l111 + 1) fVec52[l111] = 0.0;
	for (int l112 = 0; l112 < 2; l112 = l112 + 1) fRec63[l112] = 0.0;
	for (int l113 = 0; l113 < 2; l113 = l113 + 1) fVec53[l113] = 0.0;
	for (int l114 = 0; l114 < 2; l114 = l114 + 1) fRec62[l114] = 0.0;
	for (int l115 = 0; l115 < 2; l115 = l115 + 1) fRec61[l115] = 0.0;
	for (int l116 = 0; l116 < 16384; l116 = l116 + 1) fVec54[l116] = 0.0;
	for (int l117 = 0; l117 < 2; l117 = l117 + 1) fRec66[l117] = 0.0;
	for (int l118 = 0; l118 < 2; l118 = l118 + 1) fVec55[l118] = 0.0;
	for (int l119 = 0; l119 < 2; l119 = l119 + 1) fRec65[l119] = 0.0;
	for (int l120 = 0; l120 < 2; l120 = l120 + 1) fRec64[l120] = 0.0;
	for (int l121 = 0; l121 < 16384; l121 = l121 + 1) fVec56[l121] = 0.0;
	for (int l122 = 0; l122 < 2; l122 = l122 + 1) fRec69[l122] = 0.0;
	for (int l123 = 0; l123 < 2; l123 = l123 + 1) fVec57[l123] = 0.0;
	for (int l124 = 0; l124 < 2; l124 = l124 + 1) fRec68[l124] = 0.0;
	for (int l125 = 0; l125 < 2; l125 = l125 + 1) fRec67[l125] = 0.0;
	for (int l126 = 0; l126 < 16384; l126 = l126 + 1) fVec58[l126] = 0.0;
	for (int l127 = 0; l127 < 2; l127 = l127 + 1) fRec72[l127] = 0.0;
	for (int l128 = 0; l128 < 2; l128 = l128 + 1) fVec59[l128] = 0.0;
	for (int l129 = 0; l129 < 2; l129 = l129 + 1) fRec71[l129] = 0.0;
	for (int l130 = 0; l130 < 2; l130 = l130 + 1) fRec70[l130] = 0.0;
	for (int l131 = 0; l131 < 2; l131 = l131 + 1) fVec60[l131] = 0.0;
	for (int l132 = 0; l132 < 2; l132 = l132 + 1) fRec46[l132] = 0.0;
	for (int l133 = 0; l133 < 2; l133 = l133 + 1) fRec45[l133] = 0.0;
	for (int l134 = 0; l134 < 2; l134 = l134 + 1) fVec61[l134] = 0.0;
	for (int l135 = 0; l135 < 2; l135 = l135 + 1) fRec73[l135] = 0.0;
	for (int l136 = 0; l136 < 2; l136 = l136 + 1) fRec74[l136] = 0.0;
}

void Dsp::clear_state_f_static(PluginLV2 *p)
{
	static_cast<Dsp*>(p)->clear_state_f();
}

inline void Dsp::init(uint32_t sample_rate)
{
	mydspSIG0* sig0 = newmydspSIG0();
	sig0->instanceInitmydspSIG0(sample_rate);
	sig0->fillmydspSIG0(65536, ftbl0mydspSIG0);
	deletemydspSIG0(sig0);
	fSampleRate = sample_rate;
	fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, static_cast<double>(fSampleRate)));
	fConst1 = 3.141592653589793 / fConst0;
	fConst2 = std::tan(376.99111843077515 / fConst0);
	fConst3 = 1.0 / fConst2;
	fConst4 = 1.0 - fConst3;
	fConst5 = 1.0 / fConst0;
	fConst6 = 1.0 - std::exp(-(28.57142857142857 / fConst0));
	fConst7 = 1.0 - std::exp(-(666.6666666666666 / fConst0));
	fConst8 = 1.0 / std::tan(1998.0529276831085 / fConst0);
	fConst9 = 1.0 - fConst8;
	fConst10 = 1.0 / (fConst8 + 1.0);
	fConst11 = 1.0 / std::tan(452.3893421169302 / fConst0);
	fConst12 = 1.0 - fConst11;
	fConst13 = 1.0 / (fConst11 + 1.0);
	fConst14 = 0.020000000000000004 * fConst0;
	fConst15 = std::max<double>(1.0, 0.0007 * fConst0);
	iConst16 = static_cast<int>(fConst15);
	iConst17 = std::min<int>(8193, std::max<int>(0, iConst16 + 1));
	fConst18 = std::floor(fConst15);
	fConst19 = fConst15 - fConst18;
	iConst20 = std::min<int>(8193, std::max<int>(0, iConst16));
	fConst21 = fConst18 + (1.0 - fConst15);
	fConst22 = std::max<double>(1.0, 0.0011 * fConst0);
	iConst23 = static_cast<int>(fConst22);
	iConst24 = std::min<int>(8193, std::max<int>(0, iConst23 + 1));
	fConst25 = std::floor(fConst22);
	fConst26 = fConst22 - fConst25;
	iConst27 = std::min<int>(8193, std::max<int>(0, iConst23));
	fConst28 = fConst25 + (1.0 - fConst22);
	fConst29 = std::max<double>(1.0, 0.0017 * fConst0);
	iConst30 = static_cast<int>(fConst29);
	iConst31 = std::min<int>(8193, std::max<int>(0, iConst30 + 1));
	fConst32 = std::floor(fConst29);
	fConst33 = fConst29 - fConst32;
	iConst34 = std::min<int>(8193, std::max<int>(0, iConst30));
	fConst35 = fConst32 + (1.0 - fConst29);
	fConst36 = std::max<double>(1.0, 0.0023 * fConst0);
	iConst37 = static_cast<int>(fConst36);
	iConst38 = std::min<int>(8193, std::max<int>(0, iConst37 + 1));
	fConst39 = std::floor(fConst36);
	fConst40 = fConst36 - fConst39;
	iConst41 = std::min<int>(8193, std::max<int>(0, iConst37));
	fConst42 = fConst39 + (1.0 - fConst36);
	fConst43 = std::max<double>(1.0, 0.0031 * fConst0);
	iConst44 = static_cast<int>(fConst43);
	iConst45 = std::min<int>(8193, std::max<int>(0, iConst44 + 1));
	fConst46 = std::floor(fConst43);
	fConst47 = fConst43 - fConst46;
	iConst48 = std::min<int>(8193, std::max<int>(0, iConst44));
	fConst49 = fConst46 + (1.0 - fConst43);
	fConst50 = std::max<double>(1.0, 0.0043 * fConst0);
	iConst51 = static_cast<int>(fConst50);
	iConst52 = std::min<int>(8193, std::max<int>(0, iConst51 + 1));
	fConst53 = std::floor(fConst50);
	fConst54 = fConst50 - fConst53;
	iConst55 = std::min<int>(8193, std::max<int>(0, iConst51));
	fConst56 = fConst53 + (1.0 - fConst50);
	fConst57 = 0.08 / fConst0;
	fConst58 = 0.14 / fConst0;
	fConst59 = 0.1 / fConst0;
	fConst60 = 0.12 / fConst0;
	fConst61 = 0.15 / fConst0;
	fConst62 = 0.09 / fConst0;
	fConst63 = 0.13 / fConst0;
	fConst64 = 0.11 / fConst0;
	fConst65 = 0.125 / fConst2;
	fConst66 = 1.0 / (fConst3 + 1.0);
	fConst67 = 0.085 / fConst0;
	fConst68 = 0.163 / fConst0;
	fConst69 = 0.10700000000000001 / fConst0;
	fConst70 = 0.141 / fConst0;
	fConst71 = 0.161 / fConst0;
	fConst72 = 0.109 / fConst0;
	fConst73 = 0.14300000000000002 / fConst0;
	fConst74 = 0.127 / fConst0;
	IOTA0 = 0;
	clear_state_f();
}

void Dsp::init_static(uint32_t sample_rate, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->init(sample_rate);
}

void always_inline Dsp::compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1)
{
#define fEntry0 (*fEntry0_)
#define fHslider0 (*fHslider0_)
#define fEntry1 (*fEntry1_)
#define fHslider1 (*fHslider1_)
#define fEntry2 (*fEntry2_)
#define fEntry3 (*fEntry3_)
#define fHslider2 (*fHslider2_)
#define fEntry4 (*fEntry4_)
#define fHslider3 (*fHslider3_)
#define fHslider4 (*fHslider4_)
#define fHslider5 (*fHslider5_)
#define fEntry5 (*fEntry5_)
#define fEntry6 (*fEntry6_)
#define fHslider6 (*fHslider6_)
#define fHslider7 (*fHslider7_)
#define fEntry7 (*fEntry7_)
#define fHslider8 (*fHslider8_)
	int iSlow0 = static_cast<double>(fEntry0) > 0.5;
	double fSlow1 = 0.0010000000000000009 * static_cast<double>(fHslider0);
	int iSlow2 = static_cast<int>(static_cast<double>(fEntry1) + 0.5);
	int iSlow3 = iSlow2 == 0;
	double fSlow4 = 0.0010000000000000009 * static_cast<double>(fHslider1);
	int iSlow5 = static_cast<int>(static_cast<double>(fEntry2) + 0.5);
	int iSlow6 = iSlow5 == 0;
	int iSlow7 = iSlow5 == 1;
	int iSlow8 = static_cast<double>(fEntry3) > 0.5;
	double fSlow9 = 0.0010000000000000009 * static_cast<double>(fHslider2);
	double fSlow10 = static_cast<double>(fEntry4);
	double fSlow11 = ((fSlow10 == 0.0) ? 0.25 : ((fSlow10 == 1.0) ? 0.3333333333333333 : ((fSlow10 == 2.0) ? 0.5 : ((fSlow10 == 3.0) ? 1.0 : ((fSlow10 == 4.0) ? 2.0 : ((fSlow10 == 5.0) ? 3.0 : 4.0))))));
	double fSlow12 = 0.0010000000000000009 * static_cast<double>(fHslider3);
	double fSlow13 = 0.0010000000000000009 * static_cast<double>(fHslider4);
	double fSlow14 = 0.0010000000000000009 * static_cast<double>(fHslider5);
	double fSlow15 = 0.0004999999999999449 * ((static_cast<double>(fEntry5) > 0.5) ? 1.0 : 0.0);
	double fSlow16 = ((static_cast<double>(fEntry6) > 0.5) ? 1.0 : 0.0);
	double fSlow17 = 0.0004999999999999449 * fSlow16;
	double fSlow18 = 0.0010000000000000009 * static_cast<double>(fHslider6);
	int iSlow19 = iSlow2 == 1;
	double fSlow20 = std::max<double>(1.0, fConst0 * ((iSlow3) ? 0.0007 : ((iSlow19) ? 0.0047 : 0.0083)));
	int iSlow21 = static_cast<int>(fSlow20);
	int iSlow22 = std::min<int>(8193, std::max<int>(0, iSlow21 + 1));
	double fSlow23 = std::floor(fSlow20);
	double fSlow24 = fSlow20 - fSlow23;
	double fSlow25 = fSlow23 + (1.0 - fSlow20);
	int iSlow26 = std::min<int>(8193, std::max<int>(0, iSlow21));
	double fSlow27 = ((iSlow3) ? 0.0011 : ((iSlow19) ? 0.0036 : 0.0127));
	double fSlow28 = std::max<double>(1.0, fConst0 * fSlow27);
	int iSlow29 = static_cast<int>(fSlow28);
	int iSlow30 = std::min<int>(8193, std::max<int>(0, iSlow29 + 1));
	double fSlow31 = std::floor(fSlow28);
	double fSlow32 = fSlow28 - fSlow31;
	double fSlow33 = fSlow31 + (1.0 - fSlow28);
	int iSlow34 = std::min<int>(8193, std::max<int>(0, iSlow29));
	double fSlow35 = ((iSlow3) ? 0.0017 : ((iSlow19) ? 0.0127 : 0.0181));
	double fSlow36 = std::max<double>(1.0, fConst0 * fSlow35);
	int iSlow37 = static_cast<int>(fSlow36);
	int iSlow38 = std::min<int>(8193, std::max<int>(0, iSlow37 + 1));
	double fSlow39 = std::floor(fSlow36);
	double fSlow40 = fSlow36 - fSlow39;
	double fSlow41 = fSlow39 + (1.0 - fSlow36);
	int iSlow42 = std::min<int>(8193, std::max<int>(0, iSlow37));
	double fSlow43 = 0.0010000000000000009 * static_cast<double>(fHslider7);
	double fSlow44 = ((iSlow3) ? 0.041 : ((iSlow19) ? 0.043 : 0.079));
	double fSlow45 = ((iSlow3) ? 0.0023 : ((iSlow19) ? 0.0093 : 0.0237));
	double fSlow46 = std::max<double>(1.0, fConst0 * fSlow45);
	int iSlow47 = static_cast<int>(fSlow46);
	int iSlow48 = std::min<int>(8193, std::max<int>(0, iSlow47 + 1));
	double fSlow49 = std::floor(fSlow46);
	double fSlow50 = fSlow46 - fSlow49;
	double fSlow51 = fSlow49 + (1.0 - fSlow46);
	int iSlow52 = std::min<int>(8193, std::max<int>(0, iSlow47));
	int iSlow53 = iSlow2 == 2;
	double fSlow54 = ((iSlow3) ? 0.037 : ((iSlow19) ? 0.041 : 0.071));
	double fSlow55 = ((iSlow3) ? 0.031 : ((iSlow19) ? 0.037 : 0.067));
	double fSlow56 = ((iSlow3) ? 0.029 : ((iSlow19) ? 0.031 : 0.061));
	double fSlow57 = ((iSlow3) ? 0.023 : ((iSlow19) ? 0.029 : 0.059));
	double fSlow58 = ((iSlow3) ? 0.019 : ((iSlow19) ? 0.023 : 0.053));
	double fSlow59 = ((iSlow3) ? 0.017 : ((iSlow19) ? 0.019 : 0.047));
	double fSlow60 = ((iSlow3) ? 0.013 : ((iSlow19) ? 0.017 : 0.043));
	double fSlow61 = ((static_cast<double>(fEntry7) > 0.5) ? 0.99998 : 0.9995);
	double fSlow62 = fSlow16 * (1.0 - fSlow61);
	double fSlow63 = 0.0010000000000000009 * static_cast<double>(fHslider8);
	double fSlow64 = std::max<double>(1.0, fConst0 * (fSlow27 + 0.0002));
	int iSlow65 = static_cast<int>(fSlow64);
	int iSlow66 = std::min<int>(8193, std::max<int>(0, iSlow65 + 1));
	double fSlow67 = std::floor(fSlow64);
	double fSlow68 = fSlow64 - fSlow67;
	double fSlow69 = fSlow67 + (1.0 - fSlow64);
	int iSlow70 = std::min<int>(8193, std::max<int>(0, iSlow65));
	double fSlow71 = std::max<double>(1.0, fConst0 * (fSlow35 + 0.0005));
	int iSlow72 = static_cast<int>(fSlow71);
	int iSlow73 = std::min<int>(8193, std::max<int>(0, iSlow72 + 1));
	double fSlow74 = std::floor(fSlow71);
	double fSlow75 = fSlow71 - fSlow74;
	double fSlow76 = fSlow74 + (1.0 - fSlow71);
	int iSlow77 = std::min<int>(8193, std::max<int>(0, iSlow72));
	double fSlow78 = fSlow44 + 0.0007;
	double fSlow79 = std::max<double>(1.0, fConst0 * (fSlow45 + 0.0008));
	int iSlow80 = static_cast<int>(fSlow79);
	int iSlow81 = std::min<int>(8193, std::max<int>(0, iSlow80 + 1));
	double fSlow82 = std::floor(fSlow79);
	double fSlow83 = fSlow79 - fSlow82;
	double fSlow84 = fSlow82 + (1.0 - fSlow79);
	int iSlow85 = std::min<int>(8193, std::max<int>(0, iSlow80));
	double fSlow86 = fSlow54 + 0.0007;
	double fSlow87 = fSlow55 + 0.0007;
	double fSlow88 = fSlow56 + 0.0007;
	double fSlow89 = fSlow57 + 0.0007;
	double fSlow90 = fSlow58 + 0.0007;
	double fSlow91 = fSlow59 + 0.0007;
	double fSlow92 = fSlow60 + 0.0007;
	for (int i0 = 0; i0 < count; i0 = i0 + 1) {
		iVec0[0] = 1;
		fRec0[0] = fSlow1 + 0.999 * fRec0[1];
		double fTemp0 = mydsp_faustpower3_f(0.1 * fRec0[0]);
		fRec2[0] = fSlow4 + 0.999 * fRec2[1];
		double fTemp1 = 7e+02 * std::pow(2e+01, 0.1 * fRec2[0]);
		double fTemp2 = ((iSlow3) ? std::min<double>(fTemp1, 9e+03) : fTemp1);
		double fTemp3 = 1.0 / std::tan(fConst1 * std::min<double>(1.6e+04, 1.4 * fTemp2));
		double fTemp4 = fTemp3 + 1.0;
		double fTemp5 = 1.0 / std::tan(fConst1 * fTemp2);
		double fTemp6 = fTemp5 + 1.0;
		double fTemp7 = static_cast<double>(input0[i0]);
		fVec1[0] = fTemp7;
		int iTemp8 = 1 - iVec0[1];
		fRec9[0] = fSlow9 + 0.999 * fRec9[1];
		int iTemp9 = static_cast<int>(0.6000000000000001 * fRec9[0] + 0.5);
		fRec10[0] = fSlow12 + 0.999 * fRec10[1];
		double fTemp10 = ((iTemp8) ? 0.0 : fRec8[1] + fConst5 * ((iSlow8) ? 0.016666666666666666 * fRec10[0] * fSlow11 * ((iTemp9 == 0) ? 0.25 : ((iTemp9 == 1) ? 0.3333333333333333 : ((iTemp9 == 2) ? 0.5 : ((iTemp9 == 3) ? 1.0 : ((iTemp9 == 4) ? 2.0 : ((iTemp9 == 5) ? 3.0 : 4.0)))))) : std::pow(16.0, 0.1 * fRec9[0])));
		fRec8[0] = fTemp10 - std::floor(fTemp10);
		double fTemp11 = ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec8[0]), 65535))] + 1.0;
		double fTemp12 = 0.5 * fTemp11;
		double fTemp13 = std::pow(std::max<double>(0.0, 1.1111111111111112 * (fTemp12 + -0.1)), 1.5);
		double fTemp14 = ((fTemp13 > fRec6[1]) ? fConst7 : fConst6);
		fRec6[0] = fTemp13 * fTemp14 + fRec6[1] * (1.0 - fTemp14);
		fRec11[0] = fSlow13 + 0.999 * fRec11[1];
		double fTemp15 = 1.0 - 0.1 * fRec11[0] * (1.0 - std::pow(fRec6[0], 0.55));
		double fTemp16 = 0.010000000000000002 * fRec11[0];
		double fTemp17 = tanh(fTemp16);
		double fTemp18 = 1.0 - 0.1 * fRec11[0] * (1.0 - std::pow(fTemp12, 1.35));
		double fTemp19 = 0.2 * fRec11[0] + 1.0;
		double fTemp20 = 1.0 - 0.1 * fRec11[0] * (1.0 - (1.0 - fTemp12));
		fRec12[0] = -(fConst10 * (fConst9 * fRec12[1] - fConst8 * (fTemp7 - fVec1[1])));
		double fTemp21 = fRec11[0] * (0.05 * fTemp11 + -0.1) + 1.0;
		fRec13[0] = -(fConst13 * (fConst12 * fRec13[1] - (fTemp7 + fVec1[1])));
		fRec14[0] = fSlow14 + 0.999 * fRec14[1];
		double fTemp22 = std::pow(1e+01, 0.030000000000000006 * (fRec14[0] + -5.0));
		fRec15[0] = fSlow15 + 0.9995 * fRec15[1];
		double fTemp23 = ((iSlow0) ? fTemp7 + fRec15[0] * (fTemp22 * ((iSlow6) ? fRec13[0] * fTemp21 + fRec12[0] * fTemp20 : ((iSlow7) ? tanh(fTemp7 * fTemp19 * fTemp18 + fTemp16) - fTemp17 : fTemp7 * fTemp15)) - fTemp7) : fTemp7);
		fRec16[0] = fSlow17 + 0.9995 * fRec16[1];
		double fTemp24 = fRec16[0] * fTemp23;
		fVec3[IOTA0 & 65535] = fTemp24;
		fRec17[0] = fSlow18 + 0.999 * fRec17[1];
		double fTemp25 = std::max<double>(1.0, fConst14 * fRec17[0]);
		int iTemp26 = static_cast<int>(fTemp25);
		int iTemp27 = std::min<int>(49153, std::max<int>(0, iTemp26 + 1));
		double fTemp28 = std::floor(fTemp25);
		double fTemp29 = fTemp25 - fTemp28;
		double fTemp30 = fTemp28 + (1.0 - fTemp25);
		int iTemp31 = std::min<int>(49153, std::max<int>(0, iTemp26));
		double fTemp32 = fVec3[(IOTA0 - iTemp31) & 65535] * fTemp30 + fTemp29 * fVec3[(IOTA0 - iTemp27) & 65535];
		fVec4[IOTA0 & 255] = fTemp32;
		double fTemp33 = fConst21 * fVec4[(IOTA0 - iConst20) & 255] + fConst19 * fVec4[(IOTA0 - iConst17) & 255];
		double fTemp34 = 0.6 * fTemp32;
		double fTemp35 = fTemp33 - fTemp34;
		fVec5[IOTA0 & 255] = fTemp35;
		double fTemp36 = fConst28 * fVec5[(IOTA0 - iConst27) & 255] + fConst26 * fVec5[(IOTA0 - iConst24) & 255] - 0.55 * (fTemp34 - fTemp33);
		fVec6[IOTA0 & 511] = fTemp36;
		double fTemp37 = fConst35 * fVec6[(IOTA0 - iConst34) & 511] + fConst33 * fVec6[(IOTA0 - iConst31) & 511];
		double fTemp38 = 0.5 * fTemp36;
		double fTemp39 = fTemp37 - fTemp38;
		fVec7[IOTA0 & 511] = fTemp39;
		double fTemp40 = fConst42 * fVec7[(IOTA0 - iConst41) & 511] + fConst40 * fVec7[(IOTA0 - iConst38) & 511] - 0.45 * (fTemp38 - fTemp37);
		fVec8[IOTA0 & 1023] = fTemp40;
		double fTemp41 = fConst49 * fVec8[(IOTA0 - iConst48) & 1023] + fConst47 * fVec8[(IOTA0 - iConst45) & 1023];
		double fTemp42 = 0.4 * fTemp40;
		double fTemp43 = fTemp41 - fTemp42;
		fVec9[IOTA0 & 1023] = fTemp43;
		double fTemp44 = ((iSlow3) ? fConst56 * fVec9[(IOTA0 - iConst55) & 1023] + fConst54 * fVec9[(IOTA0 - iConst52) & 1023] - 0.35 * (fTemp42 - fTemp41) : fTemp32);
		fVec10[IOTA0 & 2047] = fTemp44;
		double fTemp45 = fVec10[(IOTA0 - iSlow26) & 2047] * fSlow25 + fSlow24 * fVec10[(IOTA0 - iSlow22) & 2047] - 0.62 * fTemp44;
		fVec11[IOTA0 & 4095] = fTemp45;
		double fTemp46 = fVec11[(IOTA0 - iSlow34) & 4095] * fSlow33 + fSlow32 * fVec11[(IOTA0 - iSlow30) & 4095] - 0.6 * fTemp45;
		fVec12[IOTA0 & 4095] = fTemp46;
		double fTemp47 = fVec12[(IOTA0 - iSlow42) & 4095] * fSlow41 + fSlow40 * fVec12[(IOTA0 - iSlow38) & 4095] - 0.58 * fTemp46;
		fVec13[IOTA0 & 8191] = fTemp47;
		double fTemp48 = 0.56 * fTemp47;
		fRec18[0] = fSlow43 + 0.999 * fRec18[1];
		double fTemp49 = 0.1 * fRec18[0];
		double fTemp50 = ((iSlow3) ? 0.4 * fRec18[0] + 1.0 : ((iSlow19) ? 0.8 * std::pow(62.5, fTemp49) : 1.2 * std::pow(66.66666666666667, fTemp49)));
		double fTemp51 = fVec13[(IOTA0 - iSlow52) & 8191] * fSlow51 + fSlow50 * fVec13[(IOTA0 - iSlow48) & 8191];
		double fTemp52 = fTemp51 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow44 / fTemp50)))) * fRec4[1] - fTemp48;
		fVec14[IOTA0 & 16383] = fTemp52;
		double fTemp53 = ((iTemp8) ? 0.0 : fConst57 + fRec19[1]);
		fRec19[0] = fTemp53 - std::floor(fTemp53);
		double fTemp54 = std::max<double>(1.0, fConst0 * fSlow44 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec19[0]), 65535))] + 1.0 : 1.0));
		int iTemp55 = static_cast<int>(fTemp54);
		double fTemp56 = std::floor(fTemp54);
		double fTemp57 = fVec14[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp55))) & 16383] * (fTemp56 + (1.0 - fTemp54)) + (fTemp54 - fTemp56) * fVec14[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp55 + 1))) & 16383];
		fVec15[0] = fTemp57;
		double fTemp58 = 1.0 - fTemp5;
		fRec5[0] = -((fTemp58 * fRec5[1] - (fTemp57 + fVec15[1])) / fTemp6);
		fRec4[0] = fRec5[0];
		double fTemp59 = fTemp51 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow54 / fTemp50)))) * fRec20[1] - fTemp48;
		fVec16[IOTA0 & 16383] = fTemp59;
		double fTemp60 = ((iTemp8) ? 0.0 : fConst58 + fRec22[1]);
		fRec22[0] = fTemp60 - std::floor(fTemp60);
		double fTemp61 = std::max<double>(1.0, fConst0 * fSlow54 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec22[0]), 65535))] + 1.0 : 1.0));
		int iTemp62 = static_cast<int>(fTemp61);
		double fTemp63 = std::floor(fTemp61);
		double fTemp64 = fVec16[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp62))) & 16383] * (fTemp63 + (1.0 - fTemp61)) + (fTemp61 - fTemp63) * fVec16[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp62 + 1))) & 16383];
		fVec17[0] = fTemp64;
		fRec21[0] = -((fTemp58 * fRec21[1] - (fTemp64 + fVec17[1])) / fTemp6);
		fRec20[0] = fRec21[0];
		double fTemp65 = fTemp51 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow55 / fTemp50)))) * fRec23[1] - fTemp48;
		fVec18[IOTA0 & 16383] = fTemp65;
		double fTemp66 = ((iTemp8) ? 0.0 : fConst59 + fRec25[1]);
		fRec25[0] = fTemp66 - std::floor(fTemp66);
		double fTemp67 = std::max<double>(1.0, fConst0 * fSlow55 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec25[0]), 65535))] + 1.0 : 1.0));
		int iTemp68 = static_cast<int>(fTemp67);
		double fTemp69 = std::floor(fTemp67);
		double fTemp70 = fVec18[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp68))) & 16383] * (fTemp69 + (1.0 - fTemp67)) + (fTemp67 - fTemp69) * fVec18[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp68 + 1))) & 16383];
		fVec19[0] = fTemp70;
		fRec24[0] = -((fTemp58 * fRec24[1] - (fTemp70 + fVec19[1])) / fTemp6);
		fRec23[0] = fRec24[0];
		double fTemp71 = fTemp51 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow56 / fTemp50)))) * fRec26[1] - fTemp48;
		fVec20[IOTA0 & 16383] = fTemp71;
		double fTemp72 = ((iTemp8) ? 0.0 : fConst60 + fRec28[1]);
		fRec28[0] = fTemp72 - std::floor(fTemp72);
		double fTemp73 = std::max<double>(1.0, fConst0 * fSlow56 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec28[0]), 65535))] + 1.0 : 1.0));
		int iTemp74 = static_cast<int>(fTemp73);
		double fTemp75 = std::floor(fTemp73);
		double fTemp76 = fVec20[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp74))) & 16383] * (fTemp75 + (1.0 - fTemp73)) + (fTemp73 - fTemp75) * fVec20[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp74 + 1))) & 16383];
		fVec21[0] = fTemp76;
		fRec27[0] = -((fTemp58 * fRec27[1] - (fTemp76 + fVec21[1])) / fTemp6);
		fRec26[0] = fRec27[0];
		double fTemp77 = fTemp51 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow57 / fTemp50)))) * fRec29[1] - fTemp48;
		fVec22[IOTA0 & 16383] = fTemp77;
		double fTemp78 = ((iTemp8) ? 0.0 : fConst61 + fRec31[1]);
		fRec31[0] = fTemp78 - std::floor(fTemp78);
		double fTemp79 = std::max<double>(1.0, fConst0 * fSlow57 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec31[0]), 65535))] + 1.0 : 1.0));
		int iTemp80 = static_cast<int>(fTemp79);
		double fTemp81 = std::floor(fTemp79);
		double fTemp82 = fVec22[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp80))) & 16383] * (fTemp81 + (1.0 - fTemp79)) + (fTemp79 - fTemp81) * fVec22[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp80 + 1))) & 16383];
		fVec23[0] = fTemp82;
		fRec30[0] = -((fTemp58 * fRec30[1] - (fTemp82 + fVec23[1])) / fTemp6);
		fRec29[0] = fRec30[0];
		double fTemp83 = fTemp51 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow58 / fTemp50)))) * fRec32[1] - fTemp48;
		fVec24[IOTA0 & 16383] = fTemp83;
		double fTemp84 = ((iTemp8) ? 0.0 : fConst62 + fRec34[1]);
		fRec34[0] = fTemp84 - std::floor(fTemp84);
		double fTemp85 = std::max<double>(1.0, fConst0 * fSlow58 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec34[0]), 65535))] + 1.0 : 1.0));
		int iTemp86 = static_cast<int>(fTemp85);
		double fTemp87 = std::floor(fTemp85);
		double fTemp88 = fVec24[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp86))) & 16383] * (fTemp87 + (1.0 - fTemp85)) + (fTemp85 - fTemp87) * fVec24[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp86 + 1))) & 16383];
		fVec25[0] = fTemp88;
		fRec33[0] = -((fTemp58 * fRec33[1] - (fTemp88 + fVec25[1])) / fTemp6);
		fRec32[0] = fRec33[0];
		double fTemp89 = fTemp51 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow59 / fTemp50)))) * fRec35[1] - fTemp48;
		fVec26[IOTA0 & 16383] = fTemp89;
		double fTemp90 = ((iTemp8) ? 0.0 : fConst63 + fRec37[1]);
		fRec37[0] = fTemp90 - std::floor(fTemp90);
		double fTemp91 = std::max<double>(1.0, fConst0 * fSlow59 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec37[0]), 65535))] + 1.0 : 1.0));
		int iTemp92 = static_cast<int>(fTemp91);
		double fTemp93 = std::floor(fTemp91);
		double fTemp94 = fVec26[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp92))) & 16383] * (fTemp93 + (1.0 - fTemp91)) + (fTemp91 - fTemp93) * fVec26[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp92 + 1))) & 16383];
		fVec27[0] = fTemp94;
		fRec36[0] = -((fTemp58 * fRec36[1] - (fTemp94 + fVec27[1])) / fTemp6);
		fRec35[0] = fRec36[0];
		double fTemp95 = fTemp51 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow60 / fTemp50)))) * fRec38[1] - fTemp48;
		fVec28[IOTA0 & 16383] = fTemp95;
		double fTemp96 = ((iTemp8) ? 0.0 : fConst64 + fRec40[1]);
		fRec40[0] = fTemp96 - std::floor(fTemp96);
		double fTemp97 = std::max<double>(1.0, fConst0 * fSlow60 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec40[0]), 65535))] + 1.0 : 1.0));
		int iTemp98 = static_cast<int>(fTemp97);
		double fTemp99 = std::floor(fTemp97);
		double fTemp100 = fVec28[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp98))) & 16383] * (fTemp99 + (1.0 - fTemp97)) + (fTemp97 - fTemp99) * fVec28[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp98 + 1))) & 16383];
		fVec29[0] = fTemp100;
		fRec39[0] = -((fRec39[1] * fTemp58 - (fTemp100 + fVec29[1])) / fTemp6);
		fRec38[0] = fRec39[0];
		double fTemp101 = fRec38[0] + fRec35[0] + fRec32[0] + fRec29[0] + fRec26[0] + fRec23[0] + fRec20[0] + fRec4[0];
		fVec30[0] = fTemp101;
		fRec3[0] = fConst66 * (fConst65 * (fTemp101 - fVec30[1]) - fConst4 * fRec3[1]);
		double fTemp102 = 1.0 - fTemp3;
		fRec1[0] = -((fRec1[1] * fTemp102 - (fRec3[0] + fRec3[1])) / fTemp4);
		fRec41[0] = fSlow62 + fSlow61 * fRec41[1];
		double fTemp103 = 1.0 - fRec41[0] * fTemp0;
		double fTemp104 = fTemp103 * fTemp23 + fRec41[0] * fRec1[0] * fTemp0;
		fRec42[0] = fSlow63 + 0.999 * fRec42[1];
		double fTemp105 = fRec41[0] * (std::pow(1e+01, 0.030000000000000006 * (fRec42[0] + -5.0)) + -1.0) + 1.0;
		double fTemp106 = fTemp105 * fTemp104;
		fVec31[0] = fTemp106;
		double fTemp107 = fTemp105 * fTemp15;
		double fTemp108 = fTemp105 * fTemp19 * fTemp18;
		fRec43[0] = -(fConst10 * (fConst9 * fRec43[1] - fConst8 * (fTemp106 - fVec31[1])));
		fRec44[0] = -(fConst13 * (fConst12 * fRec44[1] - (fTemp106 + fVec31[1])));
		output0[i0] = static_cast<FAUSTFLOAT>(((iSlow0) ? fTemp106 : fTemp106 + fRec15[0] * (fTemp22 * ((iSlow6) ? fRec44[0] * fTemp21 + fRec43[0] * fTemp20 : ((iSlow7) ? tanh(fTemp16 + fTemp108 * fTemp104) - fTemp17 : fTemp107 * fTemp104)) - fTemp106)));
		double fTemp109 = static_cast<double>(input1[i0]);
		fVec32[0] = fTemp109;
		fRec49[0] = -(fConst10 * (fConst9 * fRec49[1] - fConst8 * (fTemp109 - fVec32[1])));
		fRec50[0] = -(fConst13 * (fConst12 * fRec50[1] - (fTemp109 + fVec32[1])));
		double fTemp110 = ((iSlow0) ? fTemp109 + fRec15[0] * (fTemp22 * ((iSlow6) ? fRec50[0] * fTemp21 + fRec49[0] * fTemp20 : ((iSlow7) ? tanh(fTemp16 + fTemp109 * fTemp19 * fTemp18) - fTemp17 : fTemp109 * fTemp15)) - fTemp109) : fTemp109);
		double fTemp111 = fRec16[0] * fTemp110;
		fVec33[IOTA0 & 65535] = fTemp111;
		double fTemp112 = fTemp30 * fVec33[(IOTA0 - iTemp31) & 65535] + fTemp29 * fVec33[(IOTA0 - iTemp27) & 65535];
		fVec34[IOTA0 & 255] = fTemp112;
		double fTemp113 = fConst21 * fVec34[(IOTA0 - iConst20) & 255] + fConst19 * fVec34[(IOTA0 - iConst17) & 255];
		double fTemp114 = 0.6 * fTemp112;
		double fTemp115 = fTemp113 - fTemp114;
		fVec35[IOTA0 & 255] = fTemp115;
		double fTemp116 = fConst28 * fVec35[(IOTA0 - iConst27) & 255] + fConst26 * fVec35[(IOTA0 - iConst24) & 255] - 0.55 * (fTemp114 - fTemp113);
		fVec36[IOTA0 & 511] = fTemp116;
		double fTemp117 = fConst35 * fVec36[(IOTA0 - iConst34) & 511] + fConst33 * fVec36[(IOTA0 - iConst31) & 511];
		double fTemp118 = 0.5 * fTemp116;
		double fTemp119 = fTemp117 - fTemp118;
		fVec37[IOTA0 & 511] = fTemp119;
		double fTemp120 = fConst42 * fVec37[(IOTA0 - iConst41) & 511] + fConst40 * fVec37[(IOTA0 - iConst38) & 511] - 0.45 * (fTemp118 - fTemp117);
		fVec38[IOTA0 & 1023] = fTemp120;
		double fTemp121 = fConst49 * fVec38[(IOTA0 - iConst48) & 1023] + fConst47 * fVec38[(IOTA0 - iConst45) & 1023];
		double fTemp122 = 0.4 * fTemp120;
		double fTemp123 = fTemp121 - fTemp122;
		fVec39[IOTA0 & 1023] = fTemp123;
		double fTemp124 = ((iSlow3) ? fConst56 * fVec39[(IOTA0 - iConst55) & 1023] + fConst54 * fVec39[(IOTA0 - iConst52) & 1023] - 0.35 * (fTemp122 - fTemp121) : fTemp112);
		fVec40[IOTA0 & 2047] = fTemp124;
		double fTemp125 = fSlow25 * fVec40[(IOTA0 - iSlow26) & 2047] + fSlow24 * fVec40[(IOTA0 - iSlow22) & 2047] - 0.62 * fTemp124;
		fVec41[IOTA0 & 4095] = fTemp125;
		double fTemp126 = fVec41[(IOTA0 - iSlow70) & 4095] * fSlow69 + fSlow68 * fVec41[(IOTA0 - iSlow66) & 4095] - 0.6 * fTemp125;
		fVec42[IOTA0 & 4095] = fTemp126;
		double fTemp127 = fVec42[(IOTA0 - iSlow77) & 4095] * fSlow76 + fSlow75 * fVec42[(IOTA0 - iSlow73) & 4095] - 0.58 * fTemp126;
		fVec43[IOTA0 & 8191] = fTemp127;
		double fTemp128 = 0.56 * fTemp127;
		double fTemp129 = fVec43[(IOTA0 - iSlow85) & 8191] * fSlow84 + fSlow83 * fVec43[(IOTA0 - iSlow81) & 8191];
		double fTemp130 = fTemp129 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow78 / fTemp50)))) * fRec47[1] - fTemp128;
		fVec44[IOTA0 & 16383] = fTemp130;
		double fTemp131 = ((iTemp8) ? 0.0 : fConst67 + fRec51[1]);
		fRec51[0] = fTemp131 - std::floor(fTemp131);
		double fTemp132 = std::max<double>(1.0, fConst0 * fSlow78 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec51[0]), 65535))] + 1.0 : 1.0));
		int iTemp133 = static_cast<int>(fTemp132);
		double fTemp134 = std::floor(fTemp132);
		double fTemp135 = fVec44[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp133))) & 16383] * (fTemp134 + (1.0 - fTemp132)) + (fTemp132 - fTemp134) * fVec44[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp133 + 1))) & 16383];
		fVec45[0] = fTemp135;
		fRec48[0] = -((fTemp58 * fRec48[1] - (fTemp135 + fVec45[1])) / fTemp6);
		fRec47[0] = fRec48[0];
		double fTemp136 = fTemp129 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow86 / fTemp50)))) * fRec52[1] - fTemp128;
		fVec46[IOTA0 & 16383] = fTemp136;
		double fTemp137 = ((iTemp8) ? 0.0 : fConst68 + fRec54[1]);
		fRec54[0] = fTemp137 - std::floor(fTemp137);
		double fTemp138 = std::max<double>(1.0, fConst0 * fSlow86 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec54[0]), 65535))] + 1.0 : 1.0));
		int iTemp139 = static_cast<int>(fTemp138);
		double fTemp140 = std::floor(fTemp138);
		double fTemp141 = fVec46[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp139))) & 16383] * (fTemp140 + (1.0 - fTemp138)) + (fTemp138 - fTemp140) * fVec46[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp139 + 1))) & 16383];
		fVec47[0] = fTemp141;
		fRec53[0] = -((fTemp58 * fRec53[1] - (fTemp141 + fVec47[1])) / fTemp6);
		fRec52[0] = fRec53[0];
		double fTemp142 = fTemp129 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow87 / fTemp50)))) * fRec55[1] - fTemp128;
		fVec48[IOTA0 & 16383] = fTemp142;
		double fTemp143 = ((iTemp8) ? 0.0 : fConst69 + fRec57[1]);
		fRec57[0] = fTemp143 - std::floor(fTemp143);
		double fTemp144 = std::max<double>(1.0, fConst0 * fSlow87 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec57[0]), 65535))] + 1.0 : 1.0));
		int iTemp145 = static_cast<int>(fTemp144);
		double fTemp146 = std::floor(fTemp144);
		double fTemp147 = fVec48[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp145))) & 16383] * (fTemp146 + (1.0 - fTemp144)) + (fTemp144 - fTemp146) * fVec48[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp145 + 1))) & 16383];
		fVec49[0] = fTemp147;
		fRec56[0] = -((fTemp58 * fRec56[1] - (fTemp147 + fVec49[1])) / fTemp6);
		fRec55[0] = fRec56[0];
		double fTemp148 = fTemp129 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow88 / fTemp50)))) * fRec58[1] - fTemp128;
		fVec50[IOTA0 & 16383] = fTemp148;
		double fTemp149 = ((iTemp8) ? 0.0 : fConst70 + fRec60[1]);
		fRec60[0] = fTemp149 - std::floor(fTemp149);
		double fTemp150 = std::max<double>(1.0, fConst0 * fSlow88 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec60[0]), 65535))] + 1.0 : 1.0));
		int iTemp151 = static_cast<int>(fTemp150);
		double fTemp152 = std::floor(fTemp150);
		double fTemp153 = fVec50[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp151))) & 16383] * (fTemp152 + (1.0 - fTemp150)) + (fTemp150 - fTemp152) * fVec50[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp151 + 1))) & 16383];
		fVec51[0] = fTemp153;
		fRec59[0] = -((fTemp58 * fRec59[1] - (fTemp153 + fVec51[1])) / fTemp6);
		fRec58[0] = fRec59[0];
		double fTemp154 = fTemp129 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow89 / fTemp50)))) * fRec61[1] - fTemp128;
		fVec52[IOTA0 & 16383] = fTemp154;
		double fTemp155 = ((iTemp8) ? 0.0 : fConst71 + fRec63[1]);
		fRec63[0] = fTemp155 - std::floor(fTemp155);
		double fTemp156 = std::max<double>(1.0, fConst0 * fSlow89 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec63[0]), 65535))] + 1.0 : 1.0));
		int iTemp157 = static_cast<int>(fTemp156);
		double fTemp158 = std::floor(fTemp156);
		double fTemp159 = fVec52[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp157))) & 16383] * (fTemp158 + (1.0 - fTemp156)) + (fTemp156 - fTemp158) * fVec52[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp157 + 1))) & 16383];
		fVec53[0] = fTemp159;
		fRec62[0] = -((fTemp58 * fRec62[1] - (fTemp159 + fVec53[1])) / fTemp6);
		fRec61[0] = fRec62[0];
		double fTemp160 = fTemp129 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow90 / fTemp50)))) * fRec64[1] - fTemp128;
		fVec54[IOTA0 & 16383] = fTemp160;
		double fTemp161 = ((iTemp8) ? 0.0 : fConst72 + fRec66[1]);
		fRec66[0] = fTemp161 - std::floor(fTemp161);
		double fTemp162 = std::max<double>(1.0, fConst0 * fSlow90 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec66[0]), 65535))] + 1.0 : 1.0));
		int iTemp163 = static_cast<int>(fTemp162);
		double fTemp164 = std::floor(fTemp162);
		double fTemp165 = fVec54[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp163))) & 16383] * (fTemp164 + (1.0 - fTemp162)) + (fTemp162 - fTemp164) * fVec54[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp163 + 1))) & 16383];
		fVec55[0] = fTemp165;
		fRec65[0] = -((fTemp58 * fRec65[1] - (fTemp165 + fVec55[1])) / fTemp6);
		fRec64[0] = fRec65[0];
		double fTemp166 = fTemp129 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow91 / fTemp50)))) * fRec67[1] - fTemp128;
		fVec56[IOTA0 & 16383] = fTemp166;
		double fTemp167 = ((iTemp8) ? 0.0 : fConst73 + fRec69[1]);
		fRec69[0] = fTemp167 - std::floor(fTemp167);
		double fTemp168 = std::max<double>(1.0, fConst0 * fSlow91 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec69[0]), 65535))] + 1.0 : 1.0));
		int iTemp169 = static_cast<int>(fTemp168);
		double fTemp170 = std::floor(fTemp168);
		double fTemp171 = fVec56[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp169))) & 16383] * (fTemp170 + (1.0 - fTemp168)) + (fTemp168 - fTemp170) * fVec56[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp169 + 1))) & 16383];
		fVec57[0] = fTemp171;
		fRec68[0] = -((fTemp58 * fRec68[1] - (fTemp171 + fVec57[1])) / fTemp6);
		fRec67[0] = fRec68[0];
		double fTemp172 = fTemp129 + std::min<double>(0.9995, std::pow(1e+01, -(3.0 * (fSlow92 / fTemp50)))) * fRec70[1] - fTemp128;
		fVec58[IOTA0 & 16383] = fTemp172;
		double fTemp173 = ((iTemp8) ? 0.0 : fConst74 + fRec72[1]);
		fRec72[0] = fTemp173 - std::floor(fTemp173);
		double fTemp174 = std::max<double>(1.0, fConst0 * fSlow92 * ((iSlow53) ? 0.0022 * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0 * fRec72[0]), 65535))] + 1.0 : 1.0));
		int iTemp175 = static_cast<int>(fTemp174);
		double fTemp176 = std::floor(fTemp174);
		double fTemp177 = fVec58[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp175))) & 16383] * (fTemp176 + (1.0 - fTemp174)) + (fTemp174 - fTemp176) * fVec58[(IOTA0 - std::min<int>(16385, std::max<int>(0, iTemp175 + 1))) & 16383];
		fVec59[0] = fTemp177;
		fRec71[0] = -((fTemp58 * fRec71[1] - (fTemp177 + fVec59[1])) / fTemp6);
		fRec70[0] = fRec71[0];
		double fTemp178 = fRec70[0] + fRec67[0] + fRec64[0] + fRec61[0] + fRec58[0] + fRec55[0] + fRec52[0] + fRec47[0];
		fVec60[0] = fTemp178;
		fRec46[0] = fConst66 * (fConst65 * (fTemp178 - fVec60[1]) - fConst4 * fRec46[1]);
		fRec45[0] = -((fTemp102 * fRec45[1] - (fRec46[0] + fRec46[1])) / fTemp4);
		double fTemp179 = fTemp103 * fTemp110 + fRec41[0] * fRec45[0] * fTemp0;
		double fTemp180 = fTemp105 * fTemp179;
		fVec61[0] = fTemp180;
		fRec73[0] = -(fConst10 * (fConst9 * fRec73[1] - fConst8 * (fTemp180 - fVec61[1])));
		fRec74[0] = -(fConst13 * (fConst12 * fRec74[1] - (fTemp180 + fVec61[1])));
		output1[i0] = static_cast<FAUSTFLOAT>(((iSlow0) ? fTemp180 : fTemp180 + fRec15[0] * (fTemp22 * ((iSlow6) ? fRec74[0] * fTemp21 + fRec73[0] * fTemp20 : ((iSlow7) ? tanh(fTemp16 + fTemp108 * fTemp179) - fTemp17 : fTemp107 * fTemp179)) - fTemp180)));
		iVec0[1] = iVec0[0];
		fRec0[1] = fRec0[0];
		fRec2[1] = fRec2[0];
		fVec1[1] = fVec1[0];
		fRec9[1] = fRec9[0];
		fRec10[1] = fRec10[0];
		fRec8[1] = fRec8[0];
		fRec6[1] = fRec6[0];
		fRec11[1] = fRec11[0];
		fRec12[1] = fRec12[0];
		fRec13[1] = fRec13[0];
		fRec14[1] = fRec14[0];
		fRec15[1] = fRec15[0];
		fRec16[1] = fRec16[0];
		IOTA0 = IOTA0 + 1;
		fRec17[1] = fRec17[0];
		fRec18[1] = fRec18[0];
		fRec19[1] = fRec19[0];
		fVec15[1] = fVec15[0];
		fRec5[1] = fRec5[0];
		fRec4[1] = fRec4[0];
		fRec22[1] = fRec22[0];
		fVec17[1] = fVec17[0];
		fRec21[1] = fRec21[0];
		fRec20[1] = fRec20[0];
		fRec25[1] = fRec25[0];
		fVec19[1] = fVec19[0];
		fRec24[1] = fRec24[0];
		fRec23[1] = fRec23[0];
		fRec28[1] = fRec28[0];
		fVec21[1] = fVec21[0];
		fRec27[1] = fRec27[0];
		fRec26[1] = fRec26[0];
		fRec31[1] = fRec31[0];
		fVec23[1] = fVec23[0];
		fRec30[1] = fRec30[0];
		fRec29[1] = fRec29[0];
		fRec34[1] = fRec34[0];
		fVec25[1] = fVec25[0];
		fRec33[1] = fRec33[0];
		fRec32[1] = fRec32[0];
		fRec37[1] = fRec37[0];
		fVec27[1] = fVec27[0];
		fRec36[1] = fRec36[0];
		fRec35[1] = fRec35[0];
		fRec40[1] = fRec40[0];
		fVec29[1] = fVec29[0];
		fRec39[1] = fRec39[0];
		fRec38[1] = fRec38[0];
		fVec30[1] = fVec30[0];
		fRec3[1] = fRec3[0];
		fRec1[1] = fRec1[0];
		fRec41[1] = fRec41[0];
		fRec42[1] = fRec42[0];
		fVec31[1] = fVec31[0];
		fRec43[1] = fRec43[0];
		fRec44[1] = fRec44[0];
		fVec32[1] = fVec32[0];
		fRec49[1] = fRec49[0];
		fRec50[1] = fRec50[0];
		fRec51[1] = fRec51[0];
		fVec45[1] = fVec45[0];
		fRec48[1] = fRec48[0];
		fRec47[1] = fRec47[0];
		fRec54[1] = fRec54[0];
		fVec47[1] = fVec47[0];
		fRec53[1] = fRec53[0];
		fRec52[1] = fRec52[0];
		fRec57[1] = fRec57[0];
		fVec49[1] = fVec49[0];
		fRec56[1] = fRec56[0];
		fRec55[1] = fRec55[0];
		fRec60[1] = fRec60[0];
		fVec51[1] = fVec51[0];
		fRec59[1] = fRec59[0];
		fRec58[1] = fRec58[0];
		fRec63[1] = fRec63[0];
		fVec53[1] = fVec53[0];
		fRec62[1] = fRec62[0];
		fRec61[1] = fRec61[0];
		fRec66[1] = fRec66[0];
		fVec55[1] = fVec55[0];
		fRec65[1] = fRec65[0];
		fRec64[1] = fRec64[0];
		fRec69[1] = fRec69[0];
		fVec57[1] = fVec57[0];
		fRec68[1] = fRec68[0];
		fRec67[1] = fRec67[0];
		fRec72[1] = fRec72[0];
		fVec59[1] = fVec59[0];
		fRec71[1] = fRec71[0];
		fRec70[1] = fRec70[0];
		fVec60[1] = fVec60[0];
		fRec46[1] = fRec46[0];
		fRec45[1] = fRec45[0];
		fVec61[1] = fVec61[0];
		fRec73[1] = fRec73[0];
		fRec74[1] = fRec74[0];
	}
#undef fEntry0
#undef fHslider0
#undef fEntry1
#undef fHslider1
#undef fEntry2
#undef fEntry3
#undef fHslider2
#undef fEntry4
#undef fHslider3
#undef fHslider4
#undef fHslider5
#undef fEntry5
#undef fEntry6
#undef fHslider6
#undef fHslider7
#undef fEntry7
#undef fHslider8
}

void __rt_func Dsp::compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->compute(count, input0, input1, output0, output1);
}


void Dsp::connect(uint32_t port,void* data)
{
	switch ((PortIndex)port)
	{
	case COLOR: 
		fHslider1_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case DECAY: 
		fHslider7_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case INTENSITY: 
		fHslider4_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case MIX: 
		fHslider0_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case PREDELAY: 
		fHslider6_ = (float*)data; // , 0.0, 0.0, 1e+01, 0.001 
		break;
	case REV_BOOST: 
		fHslider8_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case SPEED: 
		fHslider2_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case TEMPO: 
		fHslider3_ = (float*)data; // , 1.2e+02, 2e+01, 3e+02, 0.01 
		break;
	case TREM_BOOST: 
		fHslider5_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.001 
		break;
	case CLOCK_DIV: 
		fEntry4_ = (float*)data; // , 3.0, 0.0, 6.0, 1.0 
		break;
	case CLOCK_SYNC: 
		fEntry3_ = (float*)data; // , 0.0, 0.0, 1.0, 1.0 
		break;
	case ORDER: 
		fEntry0_ = (float*)data; // , 0.0, 0.0, 1.0, 1.0 
		break;
	case REV_ON: 
		fEntry6_ = (float*)data; // , 1.0, 0.0, 1.0, 1.0 
		break;
	case REV_TYPE: 
		fEntry1_ = (float*)data; // , 0.0, 0.0, 2.0, 1.0 
		break;
	case TRAILS: 
		fEntry7_ = (float*)data; // , 0.0, 0.0, 1.0, 1.0 
		break;
	case TREM_ON: 
		fEntry5_ = (float*)data; // , 1.0, 0.0, 1.0, 1.0 
		break;
	case TREM_TYPE: 
		fEntry2_ = (float*)data; // , 0.0, 0.0, 2.0, 1.0 
		break;
	default:
		break;
	}
}

void Dsp::connect_static(uint32_t port,void* data, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->connect(port, data);
}


PluginLV2 *plugin() {
	return new Dsp();
}

void Dsp::del_instance(PluginLV2 *p)
{
	delete static_cast<Dsp*>(p);
}

/*
typedef enum
{
   CLOCK_DIV, 
   CLOCK_SYNC, 
   COLOR, 
   DECAY, 
   INTENSITY, 
   MIX, 
   ORDER, 
   PREDELAY, 
   REV_BOOST, 
   REV_ON, 
   REV_TYPE, 
   SPEED, 
   TEMPO, 
   TRAILS, 
   TREM_BOOST, 
   TREM_ON, 
   TREM_TYPE, 
} PortIndex;
*/

} // end namespace tinderbox
