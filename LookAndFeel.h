#pragma once
#include <JuceHeader.h>

class CosmicLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CosmicLookAndFeel();
    ~CosmicLookAndFeel() override;

    // Custom rotary knob
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider& slider) override;

    // Custom labels
    void drawLabel (juce::Graphics& g, juce::Label& label) override;

    // 🎨 Background painter
    void drawCosmicBackground (juce::Graphics& g, juce::Rectangle<int> area);
};