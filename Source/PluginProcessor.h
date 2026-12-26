#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include "SamplerEngine/TestTone.h"
class Processor : public juce::AudioProcessor {
public:
  Processor();
  void prepareToPlay(double, int) override;
  void releaseResources() override {}
  void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
  juce::AudioProcessorEditor* createEditor() override;
  bool hasEditor() const override { return true; }
  const juce::String getName() const override { return "KZZA PLUGSOUNDS"; }
  bool acceptsMidi() const override { return true; }
  bool producesMidi() const override { return false; }
  double getTailLengthSeconds() const override { return 5.0; }
  int getNumPrograms() override { return 1; }
  int getCurrentProgram() override { return 0; }
  void setCurrentProgram(int) override {}
  const juce::String getProgramName(int) override { return {}; }
  void changeProgramName(int, const juce::String&) override {}
  void getStateInformation(juce::MemoryBlock&) override;
  void setStateInformation(const void*, int) override;
  bool isBusesLayoutSupported(const BusesLayout& l) const override { return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo(); }

  juce::AudioProcessorValueTreeState state;
  juce::MidiKeyboardState keys;
  std::atomic<int> preset {0}, voices {0}, midiHits {0};
  std::atomic<float> peakL {0}, peakR {0};
private:
  juce::Synthesiser synth;
  juce::dsp::StateVariableTPTFilter<float> filter;
  juce::dsp::Chorus<float> chorus;
  juce::Reverb reverb;
  int maxBlock = 512;
};
