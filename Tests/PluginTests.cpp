#include "../Source/PluginEditor.h"
#include <iostream>
static int fails = 0;
static void check(bool ok, const char* what) { std::cout << (ok ? "PASS " : "FAIL ") << what << "\n"; fails += !ok; }
int main() {
  juce::ScopedJuceInitialiser_GUI gui;
  Processor p; p.setPlayConfigDetails(0, 2, 44100, 128); p.prepareToPlay(44100, 128);
  juce::AudioBuffer<float> b(2, 4096); juce::MidiBuffer m; m.addEvent(juce::MidiMessage::noteOn(1, 60, 1.0f), 0);
  p.processBlock(b, m);
  check(b.getMagnitude(0, 4096) > 0.001f && p.voices == 1, "audio from oversized block");
  std::unique_ptr<juce::AudioProcessorEditor> ed(p.createEditor());
  juce::Array<juce::TextButton*> buttons; juce::Array<juce::Slider*> knobs; juce::ListBox* list = nullptr; juce::TextEditor* search = nullptr;
  for (auto* c : ed->getChildComponent(0)->getChildren()) {
    if (auto* x = dynamic_cast<juce::TextButton*>(c)) buttons.add(x);
    if (auto* x = dynamic_cast<juce::Slider*>(c)) knobs.add(x);
    if (auto* x = dynamic_cast<juce::ListBox*>(c)) list = x;
    if (auto* x = dynamic_cast<juce::TextEditor*>(c)) search = x;
  }
  check(buttons.size() == 16 && knobs.size() == 9 && list && search, "controls exist");
  if (fails) return 1;
  auto rows = [&] { return list->getListBoxModel()->getNumRows(); };
  buttons[1]->onClick(); check(rows() == 1, "bank button");
  buttons[6 + 4]->onClick(); check(rows() == 1 && buttons[2]->getToggleState(), "category switches bank");
  buttons[0]->onClick(); search->setText("rhodes", false); search->onTextChange();
  check(rows() == 1, "search"); list->selectRow(0); check(p.preset == 2, "preset selection");
  const char* ids[] {"Attack","Decay","Sustain","Release","Cutoff","Resonance","Reverb","Chorus","Volume"};
  bool linked = true;
  for (int i = 0; i < 9; ++i) {
    knobs[i]->setValue(knobs[i]->getMinimum(), juce::sendNotificationSync);
    linked &= p.state.getParameter(ids[i])->getValue() < 0.001f;
  }
  check(linked, "9 knobs drive parameters");
  juce::MemoryBlock mem; p.getStateInformation(mem); Processor q; q.setStateInformation(mem.getData(), (int) mem.getSize());
  check(q.preset == 2 && q.state.getRawParameterValue("Cutoff")->load() < 21.0f, "state recall");
  ed.reset(); return fails ? 1 : 0;
}
