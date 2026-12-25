#pragma once
#include "Look.h"
#include "PluginProcessor.h"
#include "UserPresets.h"

// The rocket's exhaust. It burns longer and hotter the harder the tubes are pushed.
class Flame : public juce::Component, public juce::SettableTooltipClient, private juce::Timer
{
public:
    explicit Flame (LindenProcessor&);
    void paint (juce::Graphics&) override;
    void pose (float h) { stopTimer(); heat = h; repaint(); }
    static constexpr int W = 190, H = 220;
private:
    void timerCallback() override;
    LindenProcessor& proc; float heat = 0.0f, flicker = 0.0f;
};

// The three amps as destinations.
class Tickets : public juce::Component
{
public:
    Tickets (juce::AudioProcessorValueTreeState&, float& scale);
    void resized() override;
private:
    struct Ticket : public juce::Button { Ticket (int i, float& s) : juce::Button ({}), index (i), scale (s) {} void paintButton (juce::Graphics&, bool, bool) override; int index; float& scale; };
    juce::OwnedArray<Ticket> tickets;
    juce::ParameterAttachment link;
};

// A row of buttons for one choice.
class Segments : public juce::Component
{
public:
    Segments (juce::AudioProcessorValueTreeState&, const juce::String& id, const juce::StringArray& tips);
    void resized() override;
    juce::OwnedArray<juce::TextButton> buttons;
private:
    juce::ParameterAttachment link;
};

class LindenEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit LindenEditor (LindenProcessor&);
    ~LindenEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    Flame flame;
private:
    struct Dial { juce::Slider s { juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow }; juce::Label name; std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> link; float x = 0, r = 0; };
    void timerCallback() override;
    int px (float v) const { return juce::roundToInt (v * scale); }
    static constexpr int baseW = 1000, baseH = 650; static constexpr float row = 322;
    float scale = 1.0f; int shown = -1;
    LindenProcessor& proc;
    look::RocketLook lnf;
    std::unique_ptr<ufx::PresetBar> presets;
    Dial input, volume, treble, bass, kick, output;
    Tickets tickets; Segments kicks;
    juce::TextButton high { "Ultra High" }, low { "Ultra Low" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> highA, lowA;
    juce::Path emblem; juce::Image cover;
    juce::TooltipWindow tips { this, 700 };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LindenEditor)
};
