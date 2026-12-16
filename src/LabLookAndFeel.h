// Copyright (c) Johan Plus Kei, Kazufumi Nishida
#pragma once
// Lab series look: colours, font and control styling (copied from Pan & Width Lab / Cleanup Lab; those products keep their own copy).
#include <juce_audio_utils/juce_audio_utils.h>

namespace ui
{
const juce::Colour kBg      (0xff15171b);
const juce::Colour kPanel   (0xff1d2026);
const juce::Colour kLine    (0xff2c3038);
const juce::Colour kText    (0xffe6e8ec);
const juce::Colour kMuted   (0xff8b919c);
const juce::Colour kAccent  (0xff5fd1c4);   // yours
const juce::Colour kDirty   (0xffe5785a);   // problem
const juce::Colour kClean   (0xff9aa3b5);   // reference
const juce::Colour kWarn    (0xff6fa0ff);
const juce::Colour kPass    (0xff7bd88f);
const juce::Colour kGold    (0xffe8c15a);
const juce::Colour kHint    (0xff9fd8ff);

constexpr float kTextScale = 1.20f;   // same as Cleanup Lab
constexpr int kBrandW = 330;          // header title "Mix Study Note 065 ..." + byline (same as Cleanup)
inline juce::Font uiFont (float s, bool bold = false)
{
   #if JUCE_MAC
    return juce::Font (juce::FontOptions ("Hiragino Sans", s * kTextScale, bold ? juce::Font::bold : juce::Font::plain));
   #else
    return juce::Font (juce::FontOptions (s * kTextScale, bold ? juce::Font::bold : juce::Font::plain));
   #endif
}
}

/** Lab series control styling (from Cleanup Lab). Knobs with the "bipolar" property draw from 12 o'clock and show a centre mark. */
class LabLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    LabLookAndFeel();
    void drawRotarySlider (juce::Graphics&, int, int, int, int, float, float, float, juce::Slider&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool, bool) override;
    void drawComboBox (juce::Graphics&, int, int, bool, int, int, int, int, juce::ComboBox&) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool, bool) override;
    juce::Font getTextButtonFont (juce::TextButton&, int) override { return ui::uiFont (11.0f, true); }
    juce::Font getComboBoxFont (juce::ComboBox&) override { return ui::uiFont (11.0f); }
    juce::Font getPopupMenuFont() override { return ui::uiFont (11.5f); }
    juce::Label* createSliderTextBox (juce::Slider&) override;
};

inline LabLookAndFeel::LabLookAndFeel()
{
    setColour (juce::Slider::textBoxTextColourId, ui::kText);
    setColour (juce::Slider::textBoxOutlineColourId, ui::kLine.brighter (0.3f));
    setColour (juce::Slider::textBoxBackgroundColourId, ui::kBg);
    setColour (juce::TextButton::textColourOffId, ui::kText);
    setColour (juce::TextButton::textColourOnId, ui::kAccent);
    setColour (juce::ComboBox::textColourId, ui::kText);
    setColour (juce::PopupMenu::backgroundColourId, ui::kPanel);
    setColour (juce::PopupMenu::textColourId, ui::kText);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, ui::kAccent.withAlpha (0.25f));
    setColour (juce::Label::textColourId, ui::kText);
}

inline juce::Label* LabLookAndFeel::createSliderTextBox (juce::Slider& s)
{
    auto* l = LookAndFeel_V4::createSliderTextBox (s);
    l->setFont (ui::uiFont (11.0f, true));
    l->setJustificationType (juce::Justification::centred);
    return l;
}

inline void LabLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height, float pos, float start, float end, juce::Slider& s)
{
    const float side = (float) juce::jmin (width, height) - 17.0f;
    const float radius = juce::jmax (9.0f, side * 0.5f);
    const float cx = x + width * 0.5f, cy = y + height * 0.5f - 3.0f;
    const float angle = start + pos * (end - start);
    const bool bipolar = (bool) s.getProperties().getWithDefault ("bipolar", false);
    const float mid = 0.5f * (start + end);

    g.setColour (ui::kLine.brighter (0.25f)); g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    g.setColour (ui::kBg); g.drawEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.2f);

    juce::Path track; track.addCentredArc (cx, cy, radius - 3.0f, radius - 3.0f, 0.0f, start, end, true);
    g.setColour (ui::kLine.brighter (0.45f));
    g.strokePath (track, juce::PathStrokeType (3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::Path value; value.addCentredArc (cx, cy, radius - 3.0f, radius - 3.0f, 0.0f, bipolar ? mid : start, angle, true);
    g.setColour (ui::kAccent);
    g.strokePath (value, juce::PathStrokeType (3.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    if (bipolar)   // centre mark at 12 o'clock, outside the knob
    {
        const bool atCentre = std::abs (pos - 0.5f) < 0.006f;
        g.setColour (atCentre ? ui::kAccent : ui::kMuted);
        g.drawLine (cx, cy - radius - 7.0f, cx, cy - radius + 1.0f, 2.0f);
    }

    const float pointer = radius - 8.0f;
    juce::Path needle;
    needle.startNewSubPath (cx + std::sin (angle) * 4.0f, cy - std::cos (angle) * 4.0f);
    needle.lineTo (cx + std::sin (angle) * pointer, cy - std::cos (angle) * pointer);
    g.setColour (ui::kText);
    g.strokePath (needle, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour (ui::kAccent); g.fillEllipse (cx - 2.5f, cy - 2.5f, 5.0f, 5.0f);
}

inline void LabLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&, bool over, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (1.0f);
    const bool active = b.getToggleState();
    const auto fill = active ? ui::kAccent.withAlpha (0.19f) : (down ? ui::kLine.brighter (0.35f) : ui::kPanel.brighter (over ? 0.16f : 0.04f));
    g.setColour (fill); g.fillRoundedRectangle (r, 6.0f);
    g.setColour (active ? ui::kAccent.withAlpha (0.85f) : ui::kLine.brighter (0.3f));
    g.drawRoundedRectangle (r, 6.0f, active ? 1.3f : 0.9f);
}

inline void LabLookAndFeel::drawComboBox (juce::Graphics& g, int width, int height, bool down, int, int, int, int, juce::ComboBox&)
{
    auto r = juce::Rectangle<float> (0.5f, 0.5f, (float) width - 1.0f, (float) height - 1.0f);
    g.setColour (ui::kPanel.brighter (0.05f)); g.fillRoundedRectangle (r, 6.0f);
    g.setColour (down ? ui::kAccent : ui::kLine.brighter (0.35f)); g.drawRoundedRectangle (r, 6.0f, 1.0f);
    juce::Path arrow; const float cx = width - 15.0f, cy = height * 0.5f;
    arrow.startNewSubPath (cx - 4.0f, cy - 2.0f); arrow.lineTo (cx, cy + 2.5f); arrow.lineTo (cx + 4.0f, cy - 2.0f);
    g.setColour (ui::kMuted);
    g.strokePath (arrow, juce::PathStrokeType (1.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

inline void LabLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool over, bool down)
{
    auto box = juce::Rectangle<float> (2.0f, (float) b.getHeight() * 0.5f - 7.0f, 14.0f, 14.0f);
    const bool on = b.getToggleState();
    g.setColour (on ? ui::kAccent : ui::kLine.brighter (0.35f)); g.fillRoundedRectangle (box, 3.0f);
    g.setColour (on ? ui::kAccent : ui::kMuted.withAlpha (0.65f)); g.drawRoundedRectangle (box, 3.0f, 1.0f);
    if (on)
    {
        juce::Path tick;
        tick.startNewSubPath (box.getX() + 3.0f, box.getCentreY()); tick.lineTo (box.getX() + 6.0f, box.getBottom() - 3.0f); tick.lineTo (box.getRight() - 2.5f, box.getY() + 3.0f);
        g.setColour (ui::kBg); g.strokePath (tick, juce::PathStrokeType (1.7f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }
    g.setColour (on ? ui::kAccent : ui::kText.withAlpha (over || down ? 1.0f : 0.82f));
    g.setFont (ui::uiFont (11.0f, on));
    g.drawText (b.getButtonText(), 22, 0, b.getWidth() - 24, b.getHeight(), juce::Justification::centredLeft);
}


