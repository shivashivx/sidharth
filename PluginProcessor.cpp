#include "PluginProcessor.h"
#include "PluginEditor.h"

AERTHEREALAudioProcessor::AERTHEREALAudioProcessor()
    : apvts(*this, nullptr, "PARAMETERS", createParameters())
{
    loadFactoryPresets();
}

AERTHEREALAudioProcessor::~AERTHEREALAudioProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout AERTHEREALAudioProcessor::createParameters()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterFloat>("MIX", "Mix", 0.0f, 1.0f, 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("DECAY", "Decay", 0.1f, 10.0f, 3.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("SHIMMER", "Shimmer", 0.0f, 1.0f, 0.0f));

    return { params.begin(), params.end() };
}

void AERTHEREALAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::Reverb::Parameters reverbParams;
    reverbParams.damping = 0.5f;
    reverbParams.roomSize = 0.5f;
    reverb.setParameters(reverbParams);

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = 2; // stereo

    shimmerDelay = juce::dsp::DelayLine<float>(44100); // 1 sec buffer
    shimmerDelay.prepare(spec);
    shimmerDelay.setDelay(static_cast<float>(0.1f * sampleRate)); // 0.1 sec delay for shimmer

    shimmerPitch.initialise([](float x) { return std::sin(x); }, 128);
    shimmerPitch.setFrequency(1200.0f, sampleRate);
}

void AERTHEREALAudioProcessor::releaseResources()
{
    shimmerDelay.reset();
}

void AERTHEREALAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    auto mix = apvts.getRawParameterValue("MIX")->load();
    auto decay = apvts.getRawParameterValue("DECAY")->load();
    auto shimmerAmt = apvts.getRawParameterValue("SHIMMER")->load();

    juce::Reverb::Parameters reverbParams;
    reverbParams.roomSize = decay / 10.0f;
    reverbParams.wetLevel = mix;
    reverb.setParameters(reverbParams);

    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
    {
        float* channelData = buffer.getWritePointer(channel);
        reverb.processMono(channelData, buffer.getNumSamples());
    }

    // Simple shimmer: add pitched delay
    if (shimmerAmt > 0.0f)
    {
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        {
            auto* channelData = buffer.getWritePointer(channel);
            for (int i = 0; i < buffer.getNumSamples(); ++i)
            {
                float delayed = shimmerDelay.popSample(channel);
                float pitched = delayed * shimmerPitch.processSample(0.0f);
                shimmerDelay.pushSample(channel, channelData[i]);
                channelData[i] += pitched * shimmerAmt;
            }
        }
    }
}

// Presets
void AERTHEREALAudioProcessor::loadFactoryPresets()
{
    // Example presets (could be expanded)
    apvts.state = juce::ValueTree("AERTHEREAL_PRESETS");
}

void AERTHEREALAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // Save the state as XML
    auto state = apvts.copyState();
    juce::MemoryOutputStream stream(destData, true);
    state.writeToStream(stream);
}

void AERTHEREALAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // Restore the state from XML
    auto tree = juce::ValueTree::readFromData(data, sizeInBytes);
    if (tree.isValid())
        apvts.replaceState(tree);
    // No need to write to a stream here
}

bool AERTHEREALAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* AERTHEREALAudioProcessor::createEditor()
{
    return new AERTHEREALAudioProcessorEditor(*this);
}

int AERTHEREALAudioProcessor::getNumPrograms()
{
    return 1;
}

int AERTHEREALAudioProcessor::getCurrentProgram()
{
    return 0;
}

void AERTHEREALAudioProcessor::setCurrentProgram(int)
{
}

const juce::String AERTHEREALAudioProcessor::getProgramName(int)
{
    return {};
}

void AERTHEREALAudioProcessor::changeProgramName(int, const juce::String&)
{
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AERTHEREALAudioProcessor();
}