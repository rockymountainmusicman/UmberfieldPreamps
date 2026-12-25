#pragma once
#include <LindenData.h>
#include <juce_gui_basics/juce_gui_basics.h>

// A 1930s pulp magazine rocket over a night city: the hull is the control panel, and the knobs are its portholes.
namespace look
{
const juce::Colour ink { 0xff14172a }, night { 0xff18234a }, paper { 0xfff6ead0 }, skin { 0xfffff8e6 }, hull { 0xffc3ccd0 }, red { 0xffd2382a }, blue { 0xff2b5f8e }, gold { 0xfff5b83d }, glass { 0xff223a63 };

#define UMBERFIELD_FONT(fn, res) inline juce::Font fn (float h) { static auto t = juce::Typeface::createSystemTypefaceFor (LindenData::res, LindenData::res##Size); return juce::Font (juce::FontOptions (t).withHeight (h)); }
UMBERFIELD_FONT (pulp, PassionOne_ttf)
UMBERFIELD_FONT (sans, JosefinSansSemiBold_ttf)
UMBERFIELD_FONT (sansBold, JosefinSansBold_ttf)
#undef UMBERFIELD_FONT

// engraver's shading inside a shape: level lines that swell towards the right
inline void hatch (juce::Graphics& g, const juce::Path& shape, juce::Colour c, float step, float from, float to, float weight = 0.6f)
{
    juce::Graphics::ScopedSaveState save (g); g.reduceClipRegion (shape); const auto b = shape.getBounds(); g.setColour (c);
    for (float y = b.getY(); y < b.getBottom(); y += step)
    {
        juce::Path wedge; const float x0 = b.getX() + b.getWidth() * from, x1 = b.getX() + b.getWidth() * to, t = step * weight;
        wedge.addTriangle (x0, y + t * 0.5f, x1, y, x1, y + t); g.fillPath (wedge);
    }
}

class RocketLook : public juce::LookAndFeel_V4
{
public:
    float scale = 1.0f;

    RocketLook()
    {
        using namespace juce;
        setColour (ResizableWindow::backgroundColourId, paper);
        setColour (ComboBox::backgroundColourId, skin); setColour (ComboBox::outlineColourId, ink); setColour (ComboBox::textColourId, ink); setColour (ComboBox::arrowColourId, ink);
        setColour (PopupMenu::backgroundColourId, skin); setColour (PopupMenu::textColourId, ink); setColour (PopupMenu::headerTextColourId, ink.withAlpha (0.7f));
        setColour (PopupMenu::highlightedBackgroundColourId, ink); setColour (PopupMenu::highlightedTextColourId, skin);
        setColour (TextButton::buttonColourId, skin); setColour (TextButton::buttonOnColourId, red); setColour (TextButton::textColourOffId, ink); setColour (TextButton::textColourOnId, skin);
        setColour (Label::textColourId, ink);
        setColour (Slider::textBoxTextColourId, ink); setColour (Slider::textBoxOutlineColourId, Colours::transparentBlack); setColour (Slider::textBoxBackgroundColourId, Colours::transparentBlack); setColour (Slider::textBoxHighlightColourId, red.withAlpha (0.4f));
        setColour (TextEditor::textColourId, ink); setColour (TextEditor::backgroundColourId, skin); setColour (TextEditor::outlineColourId, ink); setColour (TextEditor::focusedOutlineColourId, red); setColour (TextEditor::highlightColourId, red.withAlpha (0.4f)); setColour (TextEditor::highlightedTextColourId, ink); setColour (CaretComponent::caretColourId, ink);
        setColour (AlertWindow::backgroundColourId, skin); setColour (AlertWindow::textColourId, ink); setColour (AlertWindow::outlineColourId, ink);
        setColour (TooltipWindow::backgroundColourId, ink); setColour (TooltipWindow::textColourId, skin); setColour (TooltipWindow::outlineColourId, ink);
        setDefaultSansSerifTypeface (sans (15.0f).getTypefacePtr());
    }

    juce::Font getLabelFont (juce::Label&) override { return sansBold (16.0f * scale); }
    juce::Font getComboBoxFont (juce::ComboBox&) override { return sans (15.5f * scale); }
    juce::Font getPopupMenuFont() override { return sans (16.0f * scale); }
    juce::Font getTextButtonFont (juce::TextButton&, int) override { return sansBold (15.0f * scale); }

    void drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&, bool over, bool down) override
    {
        const auto r = b.getLocalBounds().toFloat().reduced (1.0f);
        g.setColour (b.getToggleState() ? red : skin.darker (down ? 0.2f : over ? 0.08f : 0.0f)); g.fillRoundedRectangle (r, 4.0f * scale);
        g.setColour (ink.withAlpha (b.isEnabled() ? 1.0f : 0.4f)); g.drawRoundedRectangle (r, 4.0f * scale, 1.6f * scale);
    }

    void drawComboBox (juce::Graphics& g, int w, int h, bool, int, int, int, int, juce::ComboBox&) override
    {
        const auto r = juce::Rectangle<float> (0, 0, (float) w, (float) h).reduced (1.0f);
        g.setColour (skin); g.fillRoundedRectangle (r, 4.0f * scale); g.setColour (ink); g.drawRoundedRectangle (r, 4.0f * scale, 1.6f * scale);
        juce::Path p; const float x = (float) w - 14.0f * scale, y = (float) h * 0.5f, s = 4.5f * scale;
        p.addTriangle (x - s, y - s * 0.6f, x + s, y - s * 0.6f, x, y + s * 0.8f); g.fillPath (p);
    }

    // a porthole in the hull: the ring turns with the knob, and the little rocket behind the glass points at the number
    void drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, juce::Slider& s) override
    {
        const auto area = juce::Rectangle<int> (x, y, w, h).toFloat(); const auto c = area.getCentre(); using juce::MathConstants;
        const float R = juce::jmin (area.getWidth(), area.getHeight()) * 0.5f, ring = R * 0.70f, in = ring * 0.74f, ang = a0 + pos * (a1 - a0); const bool on = s.isEnabled();
        const int marks = (int) s.getProperties().getWithDefault ("marks", 10); const bool numbers = marks == 10;
        const auto dim = [on] (juce::Colour k) { return on ? k : k.withMultipliedSaturation (0.3f).interpolatedWith (hull, 0.66f); };
        g.setFont (sansBold (juce::jmax (11.0f * scale, R * 0.24f)));
        for (int i = 0; i <= marks; ++i)
        {
            const float a = a0 + (a1 - a0) * (float) i / (float) marks; g.setColour (dim (ink));
            g.drawLine ({ c.getPointOnCircumference (ring * 1.06f, a), c.getPointOnCircumference (ring * 1.14f, a) }, 1.8f * scale);
            if (numbers) { const auto q = c.getPointOnCircumference (R * 0.925f, a).translated (0, 1.5f * scale); g.drawText (juce::String (i), juce::Rectangle<float> (R * 0.4f, R * 0.26f).withCentre (q), juce::Justification::centred, false); }
        }
        const auto disc = [&] (float r, juce::Colour k, float dx = 0, float dy = 0) { g.setColour (k); g.fillEllipse (c.x - r + dx, c.y - r + dy, r * 2, r * 2); };
        disc (ring, ink.withAlpha (on ? 0.4f : 0.12f), 2.5f * scale, 4.0f * scale); disc (ring, dim (ink)); disc (ring - 2.0f * scale, dim (gold));
        { juce::Path p; const float r = ring - 2.0f * scale; p.addEllipse (c.x - r, c.y - r, r * 2, r * 2); hatch (g, p, dim (juce::Colour (0xffa86a18)), 3.4f * scale, 0.5f, 1.0f, on ? 0.6f : 0.2f); }
        for (int i = 0; i < 8; ++i) { const auto q = c.getPointOnCircumference ((ring + in) * 0.5f, ang + 0.3927f + MathConstants<float>::twoPi * (float) i / 8.0f); const float r = ring * 0.065f; g.setColour (dim (ink)); g.fillEllipse (q.x - r * 1.35f, q.y - r * 1.35f, r * 2.7f, r * 2.7f); g.setColour (dim (paper)); g.fillEllipse (q.x - r * 0.8f, q.y - r * 0.8f, r * 1.6f, r * 1.6f); }
        disc (in + 1.6f * scale, dim (ink)); disc (in, dim (glass));
        for (auto q : { juce::Point<float> (-0.55f, -0.35f), { 0.5f, -0.5f }, { 0.62f, 0.3f }, { -0.35f, 0.62f }, { 0.12f, 0.75f }, { -0.7f, 0.2f } }) { g.setColour (dim (paper)); g.fillEllipse (c.x + q.x * in - scale, c.y + q.y * in - scale, 2 * scale, 2 * scale); }
        const auto turn = juce::AffineTransform::scale (in).rotated (ang).translated (c); auto part = [&] (juce::Path p, juce::Colour k) { p.applyTransform (turn); g.setColour (dim (ink)); g.strokePath (p, juce::PathStrokeType (2.4f * scale, juce::PathStrokeType::curved)); g.setColour (dim (k)); g.fillPath (p); };
        juce::Path flame; flame.startNewSubPath (-0.12f, 0.5f); flame.quadraticTo (-0.12f, 0.75f, 0, 0.88f); flame.quadraticTo (0.12f, 0.75f, 0.12f, 0.5f); flame.closeSubPath(); part (flame, gold);
        juce::Path fins; fins.startNewSubPath (-0.12f, 0.12f); fins.quadraticTo (-0.42f, 0.3f, -0.4f, 0.62f); fins.lineTo (-0.1f, 0.48f); fins.lineTo (0.1f, 0.48f); fins.lineTo (0.4f, 0.62f); fins.quadraticTo (0.42f, 0.3f, 0.12f, 0.12f); fins.closeSubPath(); part (fins, red);
        juce::Path body; body.startNewSubPath (0, -0.94f); body.quadraticTo (0.3f, -0.45f, 0.15f, 0.52f); body.lineTo (-0.15f, 0.52f); body.quadraticTo (-0.3f, -0.45f, 0, -0.94f); body.closeSubPath(); part (body, paper);
        juce::Path nose; nose.startNewSubPath (0, -0.94f); nose.quadraticTo (0.17f, -0.66f, 0.18f, -0.44f); nose.lineTo (-0.18f, -0.44f); nose.quadraticTo (-0.17f, -0.66f, 0, -0.94f); nose.closeSubPath(); part (nose, red);
        { juce::Path glare; glare.addCentredArc (c.x, c.y, in * 0.86f, in * 0.86f, 0, -1.2f, -0.35f, true); g.setColour (juce::Colours::white.withAlpha (on ? 0.55f : 0.2f)); g.strokePath (glare, juce::PathStrokeType (2.6f * scale, juce::PathStrokeType::curved, juce::PathStrokeType::rounded)); }
        if (s.hasKeyboardFocus (true)) { g.setColour (red); g.drawRoundedRectangle (area.reduced (1.0f), 4.0f, 1.5f); }
    }
};
}
