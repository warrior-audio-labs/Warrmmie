#include "plugin.hpp"
#include <cmath>

static inline float clampf(float x, float a, float b) { return x < a ? a : (x > b ? b : x); }

struct Warrmmie : Module {
	enum ParamId {
		INPUT_LEVEL_PARAM,
		SATURATION_PARAM,
		COMPRESSOR_PARAM,
		OUTPUT_LEVEL_PARAM,
		BYPASS_PARAM,
		PARAMS_LEN
	};
	enum InputId {
		COMPRESSOR_LEFT_INPUT,
		COMPRESSOR_RIGHT_INPUT,
		SATURATION_LEFT_INPUT,
		SATURATION_RIGHT_INPUT,
		BOTH_LEFT_INPUT,
		BOTH_RIGHT_INPUT,
		INPUTS_LEN
	};
	enum OutputId {
		COMPRESSOR_LEFT_OUTPUT,
		COMPRESSOR_RIGHT_OUTPUT,
		SATURATION_LEFT_OUTPUT,
		SATURATION_RIGHT_OUTPUT,
		BOTH_LEFT_OUTPUT,
		BOTH_RIGHT_OUTPUT,
		OUTPUTS_LEN
	};
	enum LightId {
		LIGHTS_LEN
	};

	struct LevelDbQuantity : ParamQuantity {
		std::string getUnit() override { return " dB"; }
	};

	Warrmmie() {
		config(PARAMS_LEN, INPUTS_LEN, OUTPUTS_LEN, LIGHTS_LEN);
		configParam<LevelDbQuantity>(INPUT_LEVEL_PARAM, -60.f, 24.f, 0.f, "Input level", " dB");
		configParam(SATURATION_PARAM, 0.f, 1.f, 0.f, "Saturation", "%", 0.f, 100.f);
		configParam(COMPRESSOR_PARAM, 0.f, 1.f, 0.f, "Compressor", "%", 0.f, 100.f);
		configParam<LevelDbQuantity>(OUTPUT_LEVEL_PARAM, -60.f, 24.f, 0.f, "Output level", " dB");
		configSwitch(BYPASS_PARAM, 0.f, 1.f, 0.f, "Bypass", {"Off", "On"});

		configInput(COMPRESSOR_LEFT_INPUT, "Compressor input left (mono)");
		configInput(COMPRESSOR_RIGHT_INPUT, "Compressor input right");
		configInput(SATURATION_LEFT_INPUT, "Saturation input left (mono)");
		configInput(SATURATION_RIGHT_INPUT, "Saturation input right");
		configInput(BOTH_LEFT_INPUT, "Both stages input left (mono)");
		configInput(BOTH_RIGHT_INPUT, "Both stages input right");

		configOutput(COMPRESSOR_LEFT_OUTPUT, "Compressor output left");
		configOutput(COMPRESSOR_RIGHT_OUTPUT, "Compressor output right");
		configOutput(SATURATION_LEFT_OUTPUT, "Saturation output left");
		configOutput(SATURATION_RIGHT_OUTPUT, "Saturation output right");
		configOutput(BOTH_LEFT_OUTPUT, "Both stages output left");
		configOutput(BOTH_RIGHT_OUTPUT, "Both stages output right");
	}

	static void readStereo(Input& leftIn, Input& rightIn, float& left, float& right) {
		bool l = leftIn.isConnected();
		bool r = rightIn.isConnected();
		if (l && r) {
			left = leftIn.getVoltage();
			right = rightIn.getVoltage();
		}
		else if (l) {
			left = right = leftIn.getVoltage();
		}
		else if (r) {
			left = right = rightIn.getVoltage();
		}
		else {
			left = right = 0.f;
		}
		if (!std::isfinite(left)) left = 0.f;
		if (!std::isfinite(right)) right = 0.f;
	}

	static float processSaturation(float x, float sat) {
		sat = clampf(sat, 0.f, 1.f);
		if (sat <= 0.0001f) return x;
		// Same "big drums" saturation style as digi dream drums.
		// Drive in VCV voltage domain is scaled down/up for musical response.
		float y = x / 5.f;
		float drive = 1.f + sat * 10.f;
		float wet = std::tanh(y * drive);
		float norm = std::tanh(drive);
		if (norm > 0.0001f) wet /= norm;
		float wetMix = 0.4f + sat * 0.6f;
		y = y * (1.f - wetMix) + wet * wetMix;
		return y * 5.f;
	}

	static float processCompressor(float x, float comp) {
		comp = clampf(comp, 0.f, 1.f);
		if (comp <= 0.0001f) return x;
		// Same "big drums" one-knob compressor style as digi dream drums.
		float y = x / 5.f;
		float thresh = 1.2f - comp * 0.9f;
		float ratio = 1.f + comp * 10.f;
		float ax = std::fabs(y);
		if (ax <= thresh) {
			y = y * (1.f + comp * 0.8f);
		}
		else {
			float over = ax - thresh;
			float compressed = thresh + over / ratio;
			float makeup = 1.f + comp * 1.2f;
			y = (y < 0.f ? -1.f : 1.f) * compressed * makeup;
		}
		return clampf(y, -10.f, 10.f) * 5.f;
	}

	void onReset() override {
		Module::onReset();
	}

	static float dbToGain(float db) {
		if (db <= -60.f) return 0.f;
		return std::pow(10.f, db / 20.f);
	}

	void process(const ProcessArgs& args) override {
		(void) args;
		float inGain = dbToGain(params[INPUT_LEVEL_PARAM].getValue());
		float sat = params[SATURATION_PARAM].getValue();
		float comp = params[COMPRESSOR_PARAM].getValue();
		float outGain = dbToGain(params[OUTPUT_LEVEL_PARAM].getValue());
		bool bypass = params[BYPASS_PARAM].getValue() > 0.5f;

		// Saturation-only path
		float satL = 0.f, satR = 0.f;
		readStereo(inputs[SATURATION_LEFT_INPUT], inputs[SATURATION_RIGHT_INPUT], satL, satR);
		if (bypass) {
			outputs[SATURATION_LEFT_OUTPUT].setVoltage(clampf(satL, -10.f, 10.f));
			outputs[SATURATION_RIGHT_OUTPUT].setVoltage(clampf(satR, -10.f, 10.f));
		} else {
			satL *= inGain; satR *= inGain;
			outputs[SATURATION_LEFT_OUTPUT].setVoltage(clampf(processSaturation(satL, sat) * outGain, -10.f, 10.f));
			outputs[SATURATION_RIGHT_OUTPUT].setVoltage(clampf(processSaturation(satR, sat) * outGain, -10.f, 10.f));
		}

		// Compressor-only path
		float compL = 0.f, compR = 0.f;
		readStereo(inputs[COMPRESSOR_LEFT_INPUT], inputs[COMPRESSOR_RIGHT_INPUT], compL, compR);
		if (bypass) {
			outputs[COMPRESSOR_LEFT_OUTPUT].setVoltage(clampf(compL, -10.f, 10.f));
			outputs[COMPRESSOR_RIGHT_OUTPUT].setVoltage(clampf(compR, -10.f, 10.f));
		} else {
			compL *= inGain; compR *= inGain;
			outputs[COMPRESSOR_LEFT_OUTPUT].setVoltage(clampf(processCompressor(compL, comp) * outGain, -10.f, 10.f));
			outputs[COMPRESSOR_RIGHT_OUTPUT].setVoltage(clampf(processCompressor(compR, comp) * outGain, -10.f, 10.f));
		}

		// Both stages path: Saturation then Compressor
		float bothL = 0.f, bothR = 0.f;
		readStereo(inputs[BOTH_LEFT_INPUT], inputs[BOTH_RIGHT_INPUT], bothL, bothR);
		if (bypass) {
			outputs[BOTH_LEFT_OUTPUT].setVoltage(clampf(bothL, -10.f, 10.f));
			outputs[BOTH_RIGHT_OUTPUT].setVoltage(clampf(bothR, -10.f, 10.f));
		} else {
			bothL *= inGain; bothR *= inGain;
			bothL = processCompressor(processSaturation(bothL, sat), comp) * outGain;
			bothR = processCompressor(processSaturation(bothR, sat), comp) * outGain;
			outputs[BOTH_LEFT_OUTPUT].setVoltage(clampf(bothL, -10.f, 10.f));
			outputs[BOTH_RIGHT_OUTPUT].setVoltage(clampf(bothR, -10.f, 10.f));
		}
	}
};

struct WarrmmieWidget : ModuleWidget {
	void appendContextMenu(Menu* menu) override {
		Warrmmie* m = dynamic_cast<Warrmmie*>(module);
		if (!m) return;
		menu->addChild(new MenuSeparator);
		menu->addChild(createMenuLabel("warrmmie"));
		menu->addChild(createMenuItem("Reset controls", "", [=]() {
			m->params[Warrmmie::INPUT_LEVEL_PARAM].setValue(0.f);
			m->params[Warrmmie::SATURATION_PARAM].setValue(0.f);
			m->params[Warrmmie::COMPRESSOR_PARAM].setValue(0.f);
			m->params[Warrmmie::OUTPUT_LEVEL_PARAM].setValue(0.f);
			m->params[Warrmmie::BYPASS_PARAM].setValue(0.f);
		}));
	}

	WarrmmieWidget(Warrmmie* module) {
		setModule(module);
		setPanel(createPanel(asset::plugin(pluginInstance, "res/Warrmmie.svg")));

		addChild(createWidget<ScrewSilver>(Vec(RACK_GRID_WIDTH, 0)));
		addChild(createWidget<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, 0)));
		addChild(createWidget<ScrewSilver>(Vec(RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
		addChild(createWidget<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));

		float col1 = 20.f;
		float col2 = 50.f;

		// Controls (contiguous)
		addParam(createParamCentered<RoundBlackKnob>(Vec(col1, 45.f), module, Warrmmie::INPUT_LEVEL_PARAM));
		addParam(createParamCentered<RoundBlackKnob>(Vec(col2, 45.f), module, Warrmmie::SATURATION_PARAM));
		addParam(createParamCentered<RoundBlackKnob>(Vec(col1, 75.f), module, Warrmmie::COMPRESSOR_PARAM));
		addParam(createParamCentered<RoundBlackKnob>(Vec(col2, 75.f), module, Warrmmie::OUTPUT_LEVEL_PARAM));
		addParam(createParamCentered<CKSS>(Vec(45.f, 340.f), module, Warrmmie::BYPASS_PARAM));

		// Inputs (contiguous group)
		addInput(createInputCentered<PJ301MPort>(Vec(col1, 100.f), module, Warrmmie::SATURATION_LEFT_INPUT));
		addInput(createInputCentered<PJ301MPort>(Vec(col2, 100.f), module, Warrmmie::SATURATION_RIGHT_INPUT));
		addInput(createInputCentered<PJ301MPort>(Vec(col1, 140.f), module, Warrmmie::COMPRESSOR_LEFT_INPUT));
		addInput(createInputCentered<PJ301MPort>(Vec(col2, 140.f), module, Warrmmie::COMPRESSOR_RIGHT_INPUT));
		addInput(createInputCentered<PJ301MPort>(Vec(col1, 180.f), module, Warrmmie::BOTH_LEFT_INPUT));
		addInput(createInputCentered<PJ301MPort>(Vec(col2, 180.f), module, Warrmmie::BOTH_RIGHT_INPUT));

		// Outputs (contiguous group)
		addOutput(createOutputCentered<PJ301MPort>(Vec(col1, 230.f), module, Warrmmie::SATURATION_LEFT_OUTPUT));
		addOutput(createOutputCentered<PJ301MPort>(Vec(col2, 230.f), module, Warrmmie::SATURATION_RIGHT_OUTPUT));
		addOutput(createOutputCentered<PJ301MPort>(Vec(col1, 270.f), module, Warrmmie::COMPRESSOR_LEFT_OUTPUT));
		addOutput(createOutputCentered<PJ301MPort>(Vec(col2, 270.f), module, Warrmmie::COMPRESSOR_RIGHT_OUTPUT));
		addOutput(createOutputCentered<PJ301MPort>(Vec(col1, 310.f), module, Warrmmie::BOTH_LEFT_OUTPUT));
		addOutput(createOutputCentered<PJ301MPort>(Vec(col2, 310.f), module, Warrmmie::BOTH_RIGHT_OUTPUT));
	}
};

Model* modelWarrmmie = createModel<Warrmmie, WarrmmieWidget>("Warrmmie");
