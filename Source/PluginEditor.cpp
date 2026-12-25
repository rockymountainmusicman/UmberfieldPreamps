#include "PluginEditor.h"
#include "Emblem.h"
using namespace look;

namespace
{
struct Stop { const char* name; const char* note; const char* tip; };
const Stop stops[] { { "WOODSIDE '61", "Small combo, one Tone knob", "Woodside '61: a small guitar combo on old octal tubes. Soft, warm and slow to break up" },
    { "LINDEN '68", "The space age combo", "Linden '68: the big guitar combo. Clean and wide, then a firm crunch" },
    { "FLIP TOP '62", "The bass amp in a box", "Flip Top '62: the bass amp whose works fold into its own cabinet. Round, clean and deep" } };
void outline (juce::Graphics& g, const juce::Path& p, juce::Colour fill, float line = 3.0f) { g.setColour (fill); g.fillPath (p); g.setColour (ink); g.strokePath (p, juce::PathStrokeType (line, juce::PathStrokeType::curved)); }
// pulp cover lettering: tall on the left, racing away to the right, with a solid side
void comet (juce::Graphics& g, const juce::String& text, juce::Rectangle<float> box, float shrink, float deep, juce::Colour face, juce::Colour side)
{
    juce::GlyphArrangement a; a.addLineOfText (pulp (100), text, 0, 0); juce::Path raw, p; a.createPath (raw); raw.applyTransform (raw.getTransformToScaleToFit (juce::Rectangle<float> (0, 0, 1, 1), false));
    auto bend = [&] (float x, float y) { const float k = 1.0f - shrink * x; return juce::Point<float> (box.getX() + box.getWidth() * x * (1.0f + 0.16f * (1.0f - x)), box.getY() + box.getHeight() * (0.5f * shrink * x * 0.9f + y * k)); };
    juce::PathFlatteningIterator it (raw, {}, 0.0015f); while (it.next()) { if (it.subPathIndex == 0) p.startNewSubPath (bend (it.x1, it.y1)); const int n = juce::jmax (1, (int) std::ceil (std::abs (it.x2 - it.x1) * 40)); for (int i = 1; i <= n; ++i) { const float t = (float) i / (float) n; p.lineTo (bend (it.x1 + (it.x2 - it.x1) * t, it.y1 + (it.y2 - it.y1) * t)); } if (it.closesSubPath) p.closeSubPath(); }
    const juce::PathStrokeType edge (7, juce::PathStrokeType::curved); for (float d = deep; d >= 0; d -= 1.0f) { auto q = p; q.applyTransform (juce::AffineTransform::translation (d * 0.7f, d)); g.setColour (ink); g.strokePath (q, edge); }
    for (float d = deep; d >= 1; d -= 1.0f) { auto q = p; q.applyTransform (juce::AffineTransform::translation (d * 0.7f, d)); g.setColour (side); g.fillPath (q); } g.setColour (ink); g.strokePath (p, juce::PathStrokeType (3.0f)); g.setColour (face); g.fillPath (p);
}
}

//==============================================================================
Flame::Flame (LindenProcessor& p) : proc (p) { setTooltip ("The harder you push the amp, the longer the rocket burns. A full flame means a tube has run out of room and is clipping"); startTimerHz (30); }

void Flame::timerCallback()
{
    const float s = proc.heat.exchange (0.0f), goal = juce::jlimit (0.0f, 1.0f, s * 0.8f), was = heat; heat += (goal - heat) * (goal > heat ? 0.6f : 0.12f); if (heat < 0.003f) heat = 0.0f;
    if (heat > 0.0f || was > 0.0f) { flicker = std::fmod (flicker + 0.9f, 1000.0f); repaint(); }
}

void Flame::paint (juce::Graphics& g)
{
    g.addTransform (juce::AffineTransform::scale ((float) getWidth() / W, (float) getHeight() / H)); const float root = 188, mid = 108;
    auto tongue = [&] (float len, float half, float sway) { juce::Path p; p.startNewSubPath (root, mid - half); const float tip = root - len; p.cubicTo (root - len * 0.3f, mid - half * 1.35f, root - len * 0.5f, mid - half * 0.7f, tip + len * 0.12f, mid - half * 0.85f + sway); p.quadraticTo (root - len * 0.62f, mid - half * 0.3f, tip, mid + sway * 0.5f); p.quadraticTo (root - len * 0.62f, mid + half * 0.3f, tip + len * 0.2f, mid + half * 0.9f - sway); p.cubicTo (root - len * 0.5f, mid + half * 0.7f, root - len * 0.3f, mid + half * 1.35f, root, mid + half); p.closeSubPath(); return p; };
    const float wave = std::sin (flicker) * 5.0f * heat, len = 34 + 148 * heat + 6 * heat * std::sin (flicker * 1.7f), fat = 34 + 28 * heat;
    const auto outer = tongue (len, fat, wave); outline (g, outer, red.interpolatedWith (gold, 0.15f)); hatch (g, outer, ink, 5.0f, 0.55f, 1.0f, 0.32f);
    outline (g, tongue (len * 0.68f, fat * 0.66f, -wave), gold, 2.0f); outline (g, tongue (len * 0.38f, fat * 0.34f, wave), skin, 1.5f);
}

//==============================================================================
Tickets::Tickets (juce::AudioProcessorValueTreeState& v, float& scale)
    : link (*v.getParameter ("model"), [this] (float x) { for (int i = 0; i < tickets.size(); ++i) tickets[i]->setToggleState (i == juce::roundToInt (x), juce::dontSendNotification); }, v.undoManager)
{
    for (int i = 0; i < linden::Models; ++i) { auto* c = tickets.add (new Ticket (i, scale)); c->setTitle (stops[i].name); c->setTooltip (stops[i].tip); addAndMakeVisible (c); c->onClick = [this, i] { link.setValueAsCompleteGesture ((float) i); }; }
    link.sendInitialUpdate();
}
void Tickets::resized() { const int n = tickets.size(), gap = getWidth() / 50; for (int i = 0; i < n; ++i) { const int a = (getWidth() + gap) * i / n, b = (getWidth() + gap) * (i + 1) / n - gap; tickets[i]->setBounds (a, 0, b - a, getHeight()); } }

void Tickets::Ticket::paintButton (juce::Graphics& g, bool over, bool down)
{
    const bool on = getToggleState(); const auto r = getLocalBounds().toFloat().reduced (2 * scale); const float n = 9 * scale;
    g.setColour (ink); g.fillRect (r); juce::Path shape; shape.startNewSubPath (r.getTopLeft()); shape.lineTo (r.getTopRight()); shape.lineTo (r.getRight(), r.getCentreY() - n); shape.addArc (r.getRight() - n, r.getCentreY() - n, n * 2, n * 2, juce::MathConstants<float>::twoPi, juce::MathConstants<float>::pi); shape.lineTo (r.getBottomRight()); shape.lineTo (r.getBottomLeft()); shape.lineTo (r.getX(), r.getCentreY() + n); shape.addArc (r.getX() - n, r.getCentreY() - n, n * 2, n * 2, juce::MathConstants<float>::pi, 0.0f); shape.closeSubPath();
    g.setColour (on ? gold : paper.darker (down ? 0.2f : over ? 0.08f : 0.0f)); g.fillPath (shape); g.setColour (hasKeyboardFocus (true) ? red : ink); g.strokePath (shape, juce::PathStrokeType ((on ? 3.2f : 2.0f) * scale));
    g.setColour (ink); g.setFont (pulp (29 * scale)); g.drawText (stops[index].name, r.withTrimmedTop (5 * scale).withHeight (28 * scale), juce::Justification::centred, false); g.setFont (sans (14.5f * scale)); g.drawText (stops[index].note, r.withTrimmedTop (34 * scale).withHeight (18 * scale), juce::Justification::centred, false);
}

//==============================================================================
Segments::Segments (juce::AudioProcessorValueTreeState& v, const juce::String& id, const juce::StringArray& tipText)
    : link (*v.getParameter (id), [this] (float x) { for (int i = 0; i < buttons.size(); ++i) buttons[i]->setToggleState (i == juce::roundToInt (x), juce::dontSendNotification); }, v.undoManager)
{
    const auto names = v.getParameter (id)->getAllValueStrings();
    for (int i = 0; i < names.size(); ++i)
    {
        auto* b = buttons.add (new juce::TextButton (names[i])); b->setTooltip (tipText[i]); addAndMakeVisible (b); b->onClick = [this, i] { link.setValueAsCompleteGesture ((float) i); };
        b->setConnectedEdges ((i > 0 ? juce::Button::ConnectedOnLeft : 0) | (i < names.size() - 1 ? juce::Button::ConnectedOnRight : 0));
    }
    link.sendInitialUpdate();
}
void Segments::resized() { const int n = buttons.size(); for (int i = 0; i < n; ++i) { const int a = getWidth() * i / n, b = getWidth() * (i + 1) / n; buttons[i]->setBounds (a, 0, b - a + (i < n - 1 ? 1 : 0), getHeight()); } }

//==============================================================================
LindenEditor::LindenEditor (LindenProcessor& p)
    : AudioProcessorEditor (p), flame (p), proc (p), tickets (p.apvts, lnf.scale),
      kicks (p.apvts, "kick", { "No kick", "Louder, after the amp: a clean lift for solos", "Harder, into the amp: pushes it into distortion" })
{
    setLookAndFeel (&lnf); addAndMakeVisible (flame); addAndMakeVisible (tickets); addAndMakeVisible (kicks);
    presets = std::make_unique<ufx::PresetBar> (proc, "Classic Linden", LindenProcessor::factoryNames(), [this] (int i) { proc.applyFactory (i); }); addAndMakeVisible (*presets);
    struct Row { Dial* d; const char* id; const char* name; const char* tip; float x, r; double start; };
    for (const auto& q : std::initializer_list<Row> {
             { &input, "input", "Input", "How hot the guitar or bass comes in. 0 dB suits an instrument plugged straight into an interface", 262, 47, 0.0 },
             { &volume, "volume", "Volume", "The amp's own Volume", 385, 61, 5.0 }, { &treble, "treble", "Treble", "Treble", 517, 61, 5.0 }, { &bass, "bass", "Bass", "Bass", 645, 61, 5.0 },
             { &kick, "kickdb", "Kick", "How much Boost or Push", 776, 48, 10.0 }, { &output, "output", "Output", "Output level", 872, 45, 0.0 } })
    {
        auto& d = *q.d; d.x = q.x; d.r = q.r; d.s.setTitle (q.name); d.s.setTooltip (q.tip); d.s.setDoubleClickReturnValue (true, q.start);
        d.name.setText (q.name, juce::dontSendNotification); d.name.setJustificationType (juce::Justification::centred); d.name.setInterceptsMouseClicks (false, false);
        d.s.setRotaryParameters (juce::MathConstants<float>::pi * 1.2f, juce::MathConstants<float>::pi * 2.8f, true); if (q.r < 50) d.s.getProperties().set ("marks", 12);
        addAndMakeVisible (d.s); addAndMakeVisible (d.name); d.link = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, q.id, d.s);
    }
    for (auto* b : { &high, &low }) { b->setClickingTogglesState (true); addAndMakeVisible (b); }
    highA = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, "high", high); lowA = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, "low", low);
    emblem = juce::Drawable::parseSVGPath (emblemPath);
    timerCallback(); startTimerHz (15);
    const int open = juce::jlimit (baseW * 7 / 10, baseW * 2, (int) proc.apvts.state.getProperty ("width", baseW));
    setResizable (true, true); setResizeLimits (baseW * 7 / 10, baseH * 7 / 10, baseW * 2, baseH * 2); getConstrainer()->setFixedAspectRatio ((double) baseW / baseH);
    setSize (open, juce::roundToInt ((float) open * (float) baseH / (float) baseW));
}

LindenEditor::~LindenEditor() { setLookAndFeel (nullptr); }

void LindenEditor::timerCallback()                                              // each amp shows only the controls it really has
{
    auto on = [] (Dial& d, bool v) { if (d.s.isEnabled() != v) { d.s.setEnabled (v); d.name.setAlpha (v ? 1.0f : 0.45f); } }; on (kick, proc.apvts.getRawParameterValue ("kick")->load() > 0.5f);
    const int m = juce::roundToInt (proc.apvts.getRawParameterValue ("model")->load()); if (m == shown) return; shown = m; using namespace linden; const bool one = m == Woodside61;
    treble.name.setText (one ? "Tone" : "Treble", juce::dontSendNotification); treble.s.setTitle (one ? "Tone" : "Treble"); treble.s.setTooltip (one ? "One Tone knob. Up: highs hop over the Volume control. Down: they bleed away" : "Treble");
    on (bass, ! one); bass.s.setTooltip (one ? "This amp has only a Tone knob" : "Bass"); high.setEnabled (! one); low.setEnabled (m == FlipTop62);
    high.setTooltip (one ? "This amp has no Ultra High switch" : "Lets highs hop over the Volume control. You hear it most with Volume low"); low.setTooltip (m == FlipTop62 ? "Takes the middle and highs down, for a deep, round bass" : "Only the Flip Top has this switch");
    for (auto* b : { &high, &low }) b->setAlpha (b->isEnabled() ? 1.0f : 0.5f);
}

void LindenEditor::resized()
{
    scale = (float) getWidth() / (float) baseW; lnf.scale = scale; cover = {}; proc.apvts.state.setProperty ("width", getWidth(), nullptr);
    flame.setBounds (px (2), px (row - 108), px (Flame::W), px (Flame::H)); tickets.setBounds (px (36), px (476), px (928), px (62)); presets->setBounds (px (560), px (18), px (420), px (30));
    for (auto* d : { &input, &volume, &treble, &bass, &kick, &output })
    {
        d->s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, px (84), px (20)); const float top = row - d->r;
        d->s.setBounds (px (d->x - d->r), px (top), px (d->r * 2), px (d->r * 2 + 20)); d->name.setBounds (px (d->x - 62), px (top - 20), px (124), px (22));
    }
    const int y = px (582), h = px (34); high.setBounds (px (36), y, px (130), h); low.setBounds (px (176), y, px (130), h); kicks.setBounds (px (352), y, px (252), h);
}

void LindenEditor::paint (juce::Graphics& g)
{
    if (cover.isNull())                                                         // the magazine cover, drawn once for each window size
    {
        cover = juce::Image (juce::Image::RGB, getWidth(), getHeight(), true); juce::Graphics q (cover); q.addTransform (juce::AffineTransform::scale (scale)); juce::Random dice (1938);
        static const juce::uint32 bands[] { 0xff101836, 0xff16214a, 0xff1d2c5e, 0xff27407a, 0xff3a5c93, 0xff6a83a6, 0xffc48f78, 0xffee9b4e }; for (int i = 0; i < 8; ++i) { q.setColour (juce::Colour (bands[i])); q.fillRect (0.0f, (float) i * 66, 1000.0f, 67.0f); if (i) { q.setColour (juce::Colour (bands[i - 1])); for (int k = 0; k < 5; ++k) q.fillRect (0.0f, (float) i * 66 + (float) k * 7, 1000.0f, 5.0f - (float) k); } }
        for (int i = 0; i < 150; ++i) { const float x = dice.nextFloat() * 1000, y = dice.nextFloat() * 300, r = 0.7f + dice.nextFloat() * 1.5f; q.setColour (skin.withAlpha (0.5f + 0.5f * dice.nextFloat())); q.fillEllipse (x - r, y - r, r * 2, r * 2); if (i % 19 == 0) { q.drawLine (x - 7, y, x + 7, y, 1.2f); q.drawLine (x, y - 7, x, y + 7, 1.2f); } }
        {   // the ringed planet
            const juce::Point<float> c (838, 126); juce::Path back, ball, front; back.addCentredArc (c.x, c.y, 112, 24, -0.3f, -1.5708f, 1.5708f, true); front.addCentredArc (c.x, c.y, 112, 24, -0.3f, 1.5708f, 4.7124f, true); const juce::PathStrokeType fat (12), thin (6);
            q.setColour (ink); q.strokePath (back, fat); q.setColour (gold); q.strokePath (back, thin); ball.addEllipse (c.x - 58, c.y - 58, 116, 116); outline (q, ball, juce::Colour (0xffd9694a)); hatch (q, ball, ink, 5.5f, 0.4f, 1.0f, 0.55f);
            q.setColour (skin.withAlpha (0.5f)); juce::Path glow; glow.addCentredArc (c.x, c.y, 47, 47, 0, -1.9f, -0.6f, true); q.strokePath (glow, juce::PathStrokeType (4)); q.setColour (ink); q.strokePath (front, fat); q.setColour (gold); q.strokePath (front, thin);
        }
        for (int layer = 0; layer < 2; ++layer)                                 // the city below, with its lights on
        {
            float x = -20; const juce::Colour wall (layer ? 0xff14172a : 0xff33406b);
            while (x < 1010) { const float w = 34 + dice.nextFloat() * 44, h = (layer ? 60.0f : 105.0f) + dice.nextFloat() * 70, top = 545 - h; q.setColour (wall); q.fillRect (x, top, w, 120.0f); q.fillRect (x + w * 0.2f, top - 12, w * 0.6f, 14.0f); if (dice.nextInt (3) == 0) { q.fillRect (x + w * 0.35f, top - 24, w * 0.3f, 14.0f); q.fillRect (x + w * 0.5f - 1, top - 50, 2.0f, 30.0f); }
                for (float yy = top + 8; yy < 545; yy += 10) for (float xx = x + 6; xx < x + w - 7; xx += 9) if (dice.nextInt (layer ? 3 : 4) == 0) { q.setColour (gold.withAlpha (layer ? 0.95f : 0.6f)); q.fillRect (xx, yy, 4.0f, 5.0f); } x += w + (layer ? 3.0f : -4.0f); }
        }
        q.setColour (ink); q.fillRect (0, 538, 1000, 112); q.setColour (gold); q.fillRect (0, 550, 1000, 3); q.fillRect (0, 556, 1000, 1);

        const float t = row - 108, bt = row + 108;                              // the rocket
        for (int s = -1; s < 2; s += 2) { const float m = row, d = (float) s; juce::Path f; f.startNewSubPath (214, m + d * 70); f.cubicTo (190, m + d * 116, 160, m + d * 136, 112, m + d * 142); f.quadraticTo (150, m + d * 116, 150, m + d * 78); f.lineTo (180, m + d * 52); f.closeSubPath(); f.startNewSubPath (200, m + d * 80); f.lineTo (400, m + d * 104); f.cubicTo (320, m + d * 118, 270, m + d * 140, 120, m + d * 144); f.quadraticTo (180, m + d * 118, 200, m + d * 80); f.closeSubPath(); f.setUsingNonZeroWinding (true); outline (q, f, red, 3.5f); hatch (q, f, ink, 5.0f, 0.5f, 1.0f, 0.4f); }
        juce::Path bell; bell.startNewSubPath (206, row - 58); bell.lineTo (184, row - 66); bell.quadraticTo (194, row, 184, row + 66); bell.lineTo (206, row + 58); bell.closeSubPath(); outline (q, bell, juce::Colour (0xff7d868c)); hatch (q, bell, ink, 5.0f, 0.0f, 1.0f, 0.4f);
        juce::Path hullP; hullP.startNewSubPath (206, row - 80); hullP.cubicTo (320, t - 4, 640, t - 10, 820, row - 88); hullP.cubicTo (910, row - 72, 965, row - 36, 990, row); hullP.cubicTo (965, row + 36, 910, row + 72, 820, row + 88); hullP.cubicTo (640, bt + 10, 320, bt + 4, 206, row + 80); hullP.quadraticTo (196, row, 206, row - 80); hullP.closeSubPath();
        auto shade = hullP; shade.applyTransform (juce::AffineTransform::translation (0, 9)); q.setColour (ink.withAlpha (0.4f)); q.fillPath (shade); outline (q, hullP, hull, 4.0f);
        { juce::Graphics::ScopedSaveState save (q); q.reduceClipRegion (hullP); q.setColour (juce::Colours::white.withAlpha (0.5f)); q.fillRect (200.0f, t + 6, 800.0f, 9.0f); for (int i = 0; i < 9; ++i) { q.setColour (ink.withAlpha (0.55f)); q.fillRect (200.0f, bt - 2 - (float) i * 5.0f, 800.0f, 3.4f - (float) i * 0.36f); }
          juce::Path cone; cone.startNewSubPath (922, 180); cone.quadraticTo (936, row, 922, 460); cone.lineTo (1010, 460); cone.lineTo (1010, 180); cone.closeSubPath(); outline (q, cone, red, 3.0f); hatch (q, cone, ink, 5.0f, 0.1f, 1.0f, 0.4f);
          q.setColour (ink); for (float x : { 212.0f, 316.0f, 718.0f }) { juce::Path seam; seam.startNewSubPath (x, 200); seam.quadraticTo (x - 8, row, x, 444); q.strokePath (seam, juce::PathStrokeType (1.3f)); for (float yy = 236; yy < 420; yy += 14) { const float u = (yy - row) / 122.0f; q.fillEllipse (x - 4 * (1 - u * u) + 5, yy - 1.4f, 2.8f, 2.8f); } } }
        comet (q, "LINDEN", { 34, 62, 640, 128 }, 0.42f, 11, gold, red); comet (q, "CLASSIC", { 38, 16, 300, 38 }, 0.22f, 3, skin, blue);
        q.setColour (paper); q.setFont (sansBold (14).withExtraKerningFactor (0.1f)); q.drawText ("SPACE AGE PREAMPS", juce::Rectangle<float> (352, 26, 200, 20), juce::Justification::centredLeft, false);
        q.setFont (sansBold (15)); q.drawText ("Switches", juce::Rectangle<float> (36, 562, 270, 18), juce::Justification::centred, false); q.drawText ("Kick", juce::Rectangle<float> (352, 562, 252, 18), juce::Justification::centred, false);
        q.fillPath (emblem, emblem.getTransformToScaleToFit ({ 862, 568, 32, 54 }, true)); q.setFont (sansBold (14)); q.drawText ("Umberfield", juce::Rectangle<float> (898, 580, 90, 16), juce::Justification::centredLeft, false); q.setFont (sans (13)); q.drawText ("Audio", juce::Rectangle<float> (898, 596, 60, 14), juce::Justification::centredLeft, false);
    }
    g.drawImageAt (cover, 0, 0);
}
