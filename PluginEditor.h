#pragma once
#include "PluginProcessor.h"
#include "CosmicLookAndFeel.h"

class AERTHEREALAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    AERTHEREALAudioProcessorEditor (AERTHEREALAudioProcessor&);
    ~AERTHEREALAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    AERTHEREALAudioProcessor& processor;

    // Knobs
    juce::Slider mixSlider, decaySlider, shimmerSlider;
    juce::Label mixLabel, decayLabel, shimmerLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> decayAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shimmerAttachment;

    CosmicLookAndFeel customLook;

    void saveSettingsToFile();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AERTHEREALAudioProcessorEditor)
};