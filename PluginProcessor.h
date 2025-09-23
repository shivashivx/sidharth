#pragma once
#include <JuceHeader.h>

class AERTHEREALAudioProcessor  : public juce::AudioProcessor
{
public:
    AERTHEREALAudioProcessor();
    ~AERTHEREALAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    // Plugin info
    const juce::String getName() const override { return "AERTHEREAL"; }
    bool acceptsMidi() const override           { return false; }
    bool producesMidi() const override          { return false; }
    bool isMidiEffect() const override          { return false; }
    double getTailLengthSeconds() const override { return 5.0; }

    // State management
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Preset handling
    void loadFactoryPresets();

    // Expose parameters
    juce::AudioProcessorValueTreeState apvts;

    // Add these declarations
    bool hasEditor() const override;
    juce::AudioProcessorEditor* createEditor() override;
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

private:
    // DSP: main reverb + shimmer
    juce::Reverb reverb;
    juce::dsp::DelayLine<float> shimmerDelay;
    juce::dsp::Oscillator<float> shimmerPitch;

    juce::AudioProcessorValueTreeState::ParameterLayout createParameters();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AERTHEREALAudioProcessor)
};