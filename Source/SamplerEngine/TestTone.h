#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
// TEST TONE ONLY. Not Plugsound audio. Phase 2 replaces this with sample playback.
struct TestSound : juce::SynthesiserSound {
  bool appliesToNote(int) override { return true; }
  bool appliesToChannel(int) override { return true; }
};
struct TestVoice : juce::SynthesiserVoice {
  juce::ADSR env; juce::ADSR::Parameters p; int shape = 0;
  double phase = 0, delta = 0; float gain = 0;
  bool canPlaySound(juce::SynthesiserSound* s) override { return dynamic_cast<TestSound*>(s) != nullptr; }
  void startNote(int n, float v, juce::SynthesiserSound*, int) override {
    phase = 0; gain = v * 0.15f;
    delta = juce::MidiMessage::getMidiNoteInHertz(n) / getSampleRate();
    env.setSampleRate(getSampleRate()); env.setParameters(p); env.noteOn();
  }
  void stopNote(float, bool tail) override { if (tail) env.noteOff(); else { env.reset(); clearCurrentNote(); } }
  void pitchWheelMoved(int) override {}
  void controllerMoved(int, int) override {}
  void renderNextBlock(juce::AudioBuffer<float>& b, int start, int num) override {
    if (!isVoiceActive()) return;
    env.setParameters(p); // knob changes reach held notes
    for (int i = start; i < start + num; ++i) {
      float s = (float) std::sin(phase * juce::MathConstants<double>::twoPi);
      if (shape == 1) s = (float) (2.0 * phase - 1.0) * 0.6f;
      if (shape == 2) s = (float) (1.0 - 4.0 * std::abs(phase - 0.5));
      s *= gain * env.getNextSample();
      for (int c = 0; c < b.getNumChannels(); ++c) b.addSample(c, i, s);
      phase += delta; phase -= std::floor(phase);
      if (!env.isActive()) { clearCurrentNote(); break; }
    }
  }
};
