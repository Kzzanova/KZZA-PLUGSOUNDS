#include "PluginEditor.h"
namespace Colours = juce::Colours;
using juce::Colour; using J = juce::Justification;
static const Colour blue(0xff1684ff), panel(0xff11141b);
static const char* bankNames[] {"Keyboards","Strings","Brass","Pads","Percussion","SFX"};
static const char* catNames[] {"Pianos","Organs","Synths","Strings","Brass","Pads","Guitars","Bass","Percussion","SFX"};
static const char* knobNames[] {"Attack","Decay","Sustain","Release","Cutoff","Resonance","Reverb","Chorus","Volume"};

Canvas::Canvas(Processor& p) : proc(p), piano(p.keys, juce::MidiKeyboardComponent::horizontalKeyboard) {
  look.setColour(juce::TextButton::buttonColourId, panel);
  look.setColour(juce::TextButton::buttonOnColourId, blue);
  look.setColour(juce::Slider::rotarySliderFillColourId, blue);
  look.setColour(juce::Slider::thumbColourId, Colours::white);
  setLookAndFeel(&look);
  // Placeholder names from the mockup, NOT read from any DAT file.
  const char* pianos[] {"Soft Piano Pad","Grand Piano","Rhodes A","Electric Piano","Piano Bright","Piano Layer","Honky Tonk","Mellow Piano"};
  for (auto* n : pianos) all.add({n, "Pianos", 0});
  static const int catBank[] {0,0,0,1,2,3,0,0,4,5};
  for (int c = 1; c < 10; ++c) all.add({juce::String("Test ") + catNames[c], catNames[c], catBank[c]});
  for (int i = 0; i < 6; ++i) {
    auto* b = banks.add(new juce::TextButton("BANK " + juce::String(i + 1) + "\n" + bankNames[i]));
    b->setBounds(132 + i * 214, 230, 200, 70); b->setToggleState(i == 0, juce::dontSendNotification);
    b->onClick = [this, i] { category = {}; for (auto* c : cats) c->setToggleState(false, juce::dontSendNotification); showBank(i); };
    addAndMakeVisible(b);
  }
  for (int i = 0; i < 10; ++i) {
    auto* b = cats.add(new juce::TextButton(catNames[i]));
    b->setBounds(50, 365 + i * 33, 228, 30);
    b->onClick = [this, i] {
      bool off = category == catNames[i]; category = off ? juce::String() : juce::String(catNames[i]);
      for (int k = 0; k < 10; ++k) cats[k]->setToggleState(!off && k == i, juce::dontSendNotification);
      showBank(off ? bank : catBank[i]); }; // jump to the bank holding the category
    addAndMakeVisible(b);
  }
  search.setBounds(308, 332, 672, 34); search.setTextToShowWhenEmpty("Search Preset...", Colours::grey);
  search.onTextChange = [this] { refresh(); }; addAndMakeVisible(search);
  list.setBounds(308, 380, 345, 316); list.setRowHeight(38); list.setModel(this);
  list.setColour(juce::ListBox::backgroundColourId, panel); addAndMakeVisible(list);
  for (int i = 0; i < 9; ++i) {
    auto* s = knobs.add(new juce::Slider(juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow));
    if (i < 8) s->setBounds(1020 + (i % 4) * 121, 375 + (i / 4) * 188, 112, 130);
    else s->setBounds(55, 745, 130, 125);
    addAndMakeVisible(s);
    links.add(new juce::AudioProcessorValueTreeState::SliderAttachment(proc.state, knobNames[i], *s));
    s->textFromValueFunction = [i](double v) {
      const char* unit[] {" ms"," ms","%"," ms"," Hz","","%","%"," dB"};
      return juce::String(v, i == 5 || i == 8 ? 2 : 0) + unit[i]; };
    s->updateText();
  }
  piano.setBounds(16, 882, 1504, 128); piano.setAvailableRange(36, 96); piano.setKeyWidth(1504 / 36.0f);
  addAndMakeVisible(piano);
  syncPreset(); startTimerHz(30);
}
Canvas::~Canvas() { stopTimer(); list.setModel(nullptr); setLookAndFeel(nullptr); }
void Canvas::showBank(int b) {
  bank = b;
  for (int k = 0; k < 6; ++k) banks[k]->setToggleState(k == b, juce::dontSendNotification);
  refresh();
}
// Follows a preset set from outside the editor (project or state recall).
void Canvas::syncPreset() {
  lastPreset = proc.preset; category = {}; search.setText({}, false);
  for (auto* c : cats) c->setToggleState(false, juce::dontSendNotification);
  showBank(all[lastPreset].bank);
}
void Canvas::refresh() {
  shown.clear(); int sel = -1;
  for (int i = 0; i < all.size(); ++i) {
    auto& x = all.getReference(i);
    if (x.bank == bank && (category.isEmpty() || x.category == category) && x.name.containsIgnoreCase(search.getText())) {
      if (i == proc.preset) sel = shown.size();
      shown.add(i);
    }
  }
  list.deselectAllRows(); list.updateContent(); if (sel >= 0) list.selectRow(sel); list.repaint(); repaint();
}
void Canvas::paintListBoxItem(int row, juce::Graphics& g, int w, int h, bool on) {
  if (row >= shown.size()) return;
  if (on) g.fillAll(blue);
  g.setColour(Colours::white); g.setFont(20.0f);
  g.drawText(juce::String(row + 1).paddedLeft('0', 2) + "- " + all[shown[row]].name, 16, 0, w - 16, h, J::centredLeft);
}
void Canvas::selectedRowsChanged(int row) { if (row >= 0 && row < shown.size()) {
  if (proc.preset != shown[row]) {
    proc.preset = lastPreset = shown[row];
    proc.updateHostDisplay(juce::AudioProcessorListener::ChangeDetails().withNonParameterStateChanged(true));
  }
  repaint(); } }
void Canvas::timerCallback() {
  if (proc.preset != lastPreset) syncPreset();
  if (proc.midiHits != lastHits) { lastHits = proc.midiHits; led = 5; } else if (led > 0) --led;
  repaint(200, 735, 250, 130); repaint(1112, 746, 175, 112);
}
void Canvas::paint(juce::Graphics& g) {
  g.fillAll(Colour(0xff252a33));
  auto box = [&](juce::Rectangle<float> r) { g.setColour(panel); g.fillRoundedRectangle(r, 10); g.setColour(blue.withAlpha(0.6f)); g.drawRoundedRectangle(r, 10, 2); };
  auto text = [&](const juce::String& s, int x, int y, int w, int h, float size, Colour c = Colours::white, J j = J::centred) {
    g.setColour(c); g.setFont(juce::Font(juce::FontOptions(size, juce::Font::bold))); g.drawText(s, x, y, w, h, j); };
  g.setGradientFill({Colour(0xff06102a), 0, 0, Colour(0xff0a3a8c), 1536, 220, false}); g.fillRect(12, 45, 1512, 175);
  for (int i = 0; i < 5; ++i) { g.setColour(i % 2 ? Colours::white : Colour(0xff0033a0)); g.fillRect(14, 52 + i * 33, 260, 33); }
  juce::Path tri; tri.addTriangle(14, 52, 14, 217, 165, 134); g.setColour(Colour(0xffcf142b)); g.fillPath(tri);
  juce::Path star; star.addStar({65, 134}, 5, 14, 34); g.setColour(Colours::white); g.fillPath(star);
  text("KZZA", 380, 45, 780, 80, 84, Colour(0xffe8ecf2)); text("PLUGSOUNDS", 380, 120, 780, 80, 76, Colour(0xff8fc4ff));
  text("Letras Urbanas", 1150, 100, 360, 50, 40); text("Prod. By Kzzanova", 1150, 155, 360, 30, 20);
  text("KZZA PLUGSOUNDS v1.0", 50, 12, 400, 30, 19, Colours::white, J::centredLeft);
  text("The Ultimate Sound Bank Rompler", 1000, 12, 480, 30, 19, Colours::white, J::centredRight);
  box({35, 315, 255, 388}); text("CATEGORIES", 55, 325, 200, 30, 21);
  box({295, 318, 690, 385}); box({1008, 335, 500, 182}); box({1008, 525, 500, 180});
  for (int i = 0; i < 8; ++i) text(knobNames[i], 1020 + (i % 4) * 121, 346 + (i / 4) * 188, 112, 28, 19);
  if (proc.preset < all.size()) {
    auto x = all[proc.preset];
    text(x.name, 675, 580, 300, 30, 23, blue); text("Category: " + x.category, 675, 615, 300, 24, 18);
    text("Bank: " + juce::String(x.bank + 1) + " - " + bankNames[x.bank], 675, 640, 300, 24, 18);
    text("Sound: TEST TONE", 675, 665, 300, 24, 18, Colours::orange);
  }
  text("MASTER VOLUME", 30, 720, 200, 26, 19);
  box({232, 742, 188, 112});
  for (int c = 0; c < 2; ++c) {
    float lv = juce::jlimit(0.0f, 1.0f, (juce::Decibels::gainToDecibels(c ? proc.peakR.load() : proc.peakL.load()) + 48) / 48);
    for (int i = 0; i < 12; ++i) { g.setColour(i < lv * 12 ? (i > 8 ? Colours::yellow : Colours::limegreen) : Colour(0xff222831)); g.fillRect(280 + c * 60, 822 - i * 6, 30, 4); }
    text(c ? "R" : "L", 280 + c * 60, 828, 30, 20, 16);
  }
  box({560, 735, 420, 130}); text("KZZA", 560, 750, 420, 45, 46); text("PLUGSOUNDS", 560, 805, 420, 40, 36);
  box({1112, 746, 175, 112}); text("Voices: " + juce::String(proc.voices.load()) + " / 128", 1125, 756, 160, 30, 19);
  text("MIDI", 1125, 792, 60, 26, 19); g.setColour(led > 0 ? Colours::lime : Colour(0xff234023)); g.fillEllipse(1196, 796, 19, 19);
  text("Poly", 1112, 825, 175, 28, 19);
  box({1310, 746, 192, 108}); text("Cuban Sound", 1310, 764, 192, 34, 26); text("Forever", 1310, 800, 192, 34, 26);
}
Editor::Editor(Processor& p) : AudioProcessorEditor(p), canvas(p) {
  canvas.setSize(1536, 1024); addAndMakeVisible(canvas);
  setResizable(true, true); setResizeLimits(768, 512, 1536, 1024); getConstrainer()->setFixedAspectRatio(1.5); setSize(1152, 768);
}
void Editor::resized() { canvas.setTransform(juce::AffineTransform::scale(getWidth() / 1536.0f)); }
