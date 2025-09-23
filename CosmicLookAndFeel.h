#pragma once
#include <JuceHeader.h>

class CosmicLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CosmicLookAndFeel();
    ~CosmicLookAndFeel() override;
    
    void drawCosmicBackground(juce::Graphics& g, juce::Rectangle<int> bounds);
};