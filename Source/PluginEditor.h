#pragma once
#include "PluginProcessor.h"
struct Preset { juce::String name, category; int bank; };
class Canvas : public juce::Component, juce::ListBoxModel, juce::Timer {
public:
  explicit Canvas(Processor&);
  ~Canvas() override;
  void paint(juce::Graphics&) override;
  int getNumRows() override { return shown.size(); }
  void paintListBoxItem(int, juce::Graphics&, int, int, bool) override;
  void selectedRowsChanged(int) override;
private:
  void timerCallback() override;
  void refresh();
  void showBank(int);
  void syncPreset();
  Processor& proc;
  juce::LookAndFeel_V4 look;
  juce::OwnedArray<juce::TextButton> banks, cats;
  juce::OwnedArray<juce::Slider> knobs;
  juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> links;
  juce::TextEditor search;
  juce::ListBox list;
  juce::MidiKeyboardComponent piano;
  juce::Array<Preset> all;
  juce::Array<int> shown;
  int lastPreset = -1, bank = 0, lastHits = 0, led = 0;
  juce::String category;
};
class Editor : public juce::AudioProcessorEditor {
public:
  explicit Editor(Processor&);
  void resized() override;
private:
  Canvas canvas;
};
