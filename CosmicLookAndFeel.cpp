#include "CosmicLookAndFeel.h"

CosmicLookAndFeel::CosmicLookAndFeel() = default;

CosmicLookAndFeel::~CosmicLookAndFeel() = default;

void CosmicLookAndFeel::drawCosmicBackground(juce::Graphics& g, juce::Rectangle<int> bounds)
{
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(20, 20, 40),
        bounds.getTopLeft().toFloat(),
        juce::Colour(10, 10, 20),
        bounds.getBottomRight().toFloat(),
        false));
    
    g.fillRect(bounds);
}