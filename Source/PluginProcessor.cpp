#include "PluginEditor.h"
static juce::AudioProcessorValueTreeState::ParameterLayout layout() {
  juce::AudioProcessorValueTreeState::ParameterLayout l;
  auto add = [&](const char* id, float lo, float hi, float def, float skew = 1.0f) {
    l.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{id, 1}, id,
      juce::NormalisableRange<float>(lo, hi, 0.0f, skew), def));
  };
  add("Attack", 0, 5000, 0, 0.3f); add("Decay", 1, 5000, 250, 0.3f);
  add("Sustain", 0, 100, 100);     add("Release", 1, 8000, 600, 0.3f);
  add("Cutoff", 20, 20000, 12000, 0.25f); add("Resonance", 0.3f, 5, 0.7f);
  add("Reverb", 0, 100, 40); add("Chorus", 0, 100, 25); add("Volume", -60, 6, 0);
  return l;
}
Processor::Processor()
  : AudioProcessor(BusesProperties().withOutput("Out", juce::AudioChannelSet::stereo(), true)),
    state(*this, nullptr, "KZZA", layout()) {
  synth.addSound(new TestSound());
  for (int i = 0; i < 128; ++i) synth.addVoice(new TestVoice());
}
void Processor::prepareToPlay(double sr, int n) {
  synth.setCurrentPlaybackSampleRate(sr); maxBlock = juce::jmax(1, n);
  juce::dsp::ProcessSpec spec {sr, (juce::uint32) n, 2};
  filter.prepare(spec); chorus.prepare(spec); reverb.setSampleRate(sr); reverb.reset();
}
void Processor::processBlock(juce::AudioBuffer<float>& b, juce::MidiBuffer& midi) {
  juce::ScopedNoDenormals nd; b.clear();
  auto v = [&](const char* id) { return state.getRawParameterValue(id)->load(); };
  keys.processNextMidiBuffer(midi, 0, b.getNumSamples(), true);
  if (!midi.isEmpty()) ++midiHits;
  int active = 0;
  for (int i = 0; i < synth.getNumVoices(); ++i) {
    auto* t = static_cast<TestVoice*>(synth.getVoice(i));
    t->p = {v("Attack") / 1000, v("Decay") / 1000, v("Sustain") / 100, v("Release") / 1000};
    t->shape = preset % 3;
  }
  synth.renderNextBlock(b, midi, 0, b.getNumSamples());
  for (int i = 0; i < synth.getNumVoices(); ++i) active += synth.getVoice(i)->isVoiceActive();
  voices = active;
  filter.setCutoffFrequency(juce::jmin(v("Cutoff"), (float) getSampleRate() * 0.45f));
  filter.setResonance(v("Resonance")); chorus.setMix(v("Chorus") / 100);
  // Hosts may send more samples than announced; the chorus buffer must not overflow.
  juce::dsp::AudioBlock<float> block(b);
  for (size_t pos = 0; pos < block.getNumSamples(); pos += (size_t) maxBlock) {
    auto part = block.getSubBlock(pos, juce::jmin((size_t) maxBlock, block.getNumSamples() - pos));
    juce::dsp::ProcessContextReplacing<float> ctx(part); filter.process(ctx); chorus.process(ctx);
  }
  auto r = reverb.getParameters(); r.wetLevel = v("Reverb") / 300; r.dryLevel = 0.5f; reverb.setParameters(r);
  reverb.processStereo(b.getWritePointer(0), b.getWritePointer(1), b.getNumSamples());
  b.applyGain(juce::Decibels::decibelsToGain(v("Volume"), -60.0f));
  peakL = b.getMagnitude(0, 0, b.getNumSamples()); peakR = b.getMagnitude(1, 0, b.getNumSamples());
}
void Processor::getStateInformation(juce::MemoryBlock& m) {
  auto s = state.copyState(); s.setProperty("preset", preset.load(), nullptr);
  if (auto x = s.createXml()) copyXmlToBinary(*x, m);
}
void Processor::setStateInformation(const void* d, int n) {
  if (auto x = getXmlFromBinary(d, n)) {
    auto s = juce::ValueTree::fromXml(*x); preset = juce::jlimit(0, 16, (int) s.getProperty("preset", 0)); state.replaceState(s);
  }
}
juce::AudioProcessorEditor* Processor::createEditor() { return new Editor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Processor(); }
