#include "../Source/SamplerEngine/TestTone.h"
#include "../Source/BankParser/DatInspector.h"
#include <iostream>
int main() {
  juce::Synthesiser s; s.addSound(new TestSound()); auto* v = new TestVoice(); v->p = {0, 0.1f, 1, 0.01f};
  s.addVoice(v); s.setCurrentPlaybackSampleRate(44100);
  juce::AudioBuffer<float> b(2, 4410); juce::MidiBuffer m;
  b.clear(); s.noteOn(1, 60, 1.0f); s.renderNextBlock(b, m, 0, 4410);
  bool sounds = b.getMagnitude(0, 4410) > 0.05f;
  s.noteOff(1, 60, 1.0f, true); b.clear(); s.renderNextBlock(b, m, 0, 4410);
  bool released = !v->isVoiceActive();
  { std::ofstream("t.dat", std::ios::binary) << "ABC"; }
  bool probe = inspectDat("t.dat").find("size=3\n41 42 43") == 0; std::remove("t.dat");
  std::cout << "sound " << sounds << " release " << released << " probe " << probe << "\n";
  return sounds && released && probe ? 0 : 1;
}
