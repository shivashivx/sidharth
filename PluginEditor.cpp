#include "PluginEditor.h"

AERTHEREALAudioProcessorEditor::AERTHEREALAudioProcessorEditor (AERTHEREALAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setLookAndFeel(&customLook);

    // MIX
    mixSlider.setSliderStyle(juce::Slider::Rotary);
    mixSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    mixAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(processor.apvts, "MIX", mixSlider));
    addAndMakeVisible(mixSlider);
    mixLabel.setText("Mix", juce::dontSendNotification);
    addAndMakeVisible(mixLabel);

    // DECAY
    decaySlider.setSliderStyle(juce::Slider::Rotary);
    decaySlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    decayAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(processor.apvts, "DECAY", decaySlider));
    addAndMakeVisible(decaySlider);
    decayLabel.setText("Decay", juce::dontSendNotification);
    addAndMakeVisible(decayLabel);

    // SHIMMER
    shimmerSlider.setSliderStyle(juce::Slider::Rotary);
    shimmerSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    shimmerAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(processor.apvts, "SHIMMER", shimmerSlider));
    addAndMakeVisible(shimmerSlider);
    shimmerLabel.setText("Shimmer", juce::dontSendNotification);
    addAndMakeVisible(shimmerLabel);

    setSize (600, 400);
}

AERTHEREALAudioProcessorEditor::~AERTHEREALAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

void AERTHEREALAudioProcessorEditor::paint (juce::Graphics& g)
{
    customLook.drawCosmicBackground(g, getLocalBounds());

    g.setColour (juce::Colours::white);
    g.setFont (36.0f);
    g.drawFittedText ("AERTHEREAL", getLocalBounds().removeFromTop(60),
                      juce::Justification::centred, 1);
}

void AERTHEREALAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(40);
    auto knobArea = area.removeFromTop(300);

    mixSlider.setBounds(knobArea.removeFromLeft(200).reduced(20));
    decaySlider.setBounds(knobArea.removeFromLeft(200).reduced(20));
    shimmerSlider.setBounds(knobArea.removeFromLeft(200).reduced(20));

    mixLabel.setBounds(mixSlider.getX(), mixSlider.getBottom() + 5, mixSlider.getWidth(), 20);
    decayLabel.setBounds(decaySlider.getX(), decaySlider.getBottom() + 5, decaySlider.getWidth(), 20);
    shimmerLabel.setBounds(shimmerSlider.getX(), shimmerSlider.getBottom() + 5, shimmerSlider.getWidth(), 20);
}

void AERTHEREALAudioProcessorEditor::saveSettingsToFile()
{
    auto file = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                    .getChildFile("AERTHEREAL_Settings.xml");

    juce::ValueTree tree = processor.apvts.copyState();
    auto outStream = std::make_unique<juce::FileOutputStream>(file);

    if (outStream != nullptr && outStream->openedOk())
        tree.writeToStream(*outStream);
}