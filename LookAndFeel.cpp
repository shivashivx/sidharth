#include "LookAndFeel.h"

CosmicLookAndFeel::CosmicLookAndFeel()
{
    setColour (juce::Slider::rotarySliderFillColourId, juce::Colours::aqua);
    setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colours::black);
    setColour (juce::Label::textColourId, juce::Colours::white);
}

CosmicLookAndFeel::~CosmicLookAndFeel() {}

// 🎨 Cosmic Background
void CosmicLookAndFeel::drawCosmicBackground (juce::Graphics& g, juce::Rectangle<int> area)
{
    // Gradient background (deep space blue to black)
    juce::ColourGradient backgroundGradient (
        juce::Colour::fromRGB(5, 10, 25), area.getTopLeft().toFloat(),
        juce::Colour::fromRGB(0, 0, 0), area.getBottomRight().toFloat(),
        true
    );
    g.setGradientFill(backgroundGradient);
    g.fillRect(area);

    // Nebula glow (soft radial gradient)
    for (int i = 0; i < 3; ++i)
    {
        juce::Point<float> centre (juce::Random::getSystemRandom().nextFloat() * area.getWidth(),
                                   juce::Random::getSystemRandom().nextFloat() * area.getHeight());
        float radius = juce::Random::getSystemRandom().nextFloat() * 300.0f + 150.0f;

        juce::Colour nebulaColour = juce::Colour::fromHSV(
            juce::Random::getSystemRandom().nextFloat(), 0.8f, 0.8f, 0.3f);

        juce::ColourGradient nebula (nebulaColour, centre,
                                     juce::Colours::transparentBlack, centre + juce::Point<float>(radius, radius),
                                     true);

        g.setGradientFill(nebula);
        g.fillEllipse(centre.x - radius, centre.y - radius, radius * 2, radius * 2);
    }

    // Stars
    g.setColour(juce::Colours::white.withAlpha(0.7f));
    for (int i = 0; i < 150; ++i)
    {
        float x = juce::Random::getSystemRandom().nextFloat() * area.getWidth();
        float y = juce::Random::getSystemRandom().nextFloat() * area.getHeight();
        float size = juce::Random::getSystemRandom().nextFloat() * 2.0f + 1.0f;
        g.fillEllipse(x, y, size, size);
    }
}

// (Knob + Label drawing code remains same as before…)