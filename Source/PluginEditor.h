#pragma once
#include "PluginProcessor.h"

class AlvisseAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit AlvisseAudioProcessorEditor(AlvisseAudioProcessor&);
    ~AlvisseAudioProcessorEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    void timerCallback() override;
    AlvisseAudioProcessor& processor;
    juce::Slider input, output, gateThresh, hpf, compThresh, ratio, drive;
    juce::ToggleButton gateOn, eqOn, compOn, driveOn, limitOn, bypass;
    juce::Label logo, tagline;
    juce::ComboBox presetBox;
    juce::AudioProcessorValueTreeState::SliderAttachment *inAttach{}, *outAttach{}, *gateAttach{}, *hpfAttach{}, *compAttach{}, *ratioAttach{}, *driveAttach{};
    juce::AudioProcessorValueTreeState::ButtonAttachment *gateBtnAttach{}, *eqBtnAttach{}, *compBtnAttach{}, *driveBtnAttach{}, *limitBtnAttach{}, *bypassAttach{};
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AlvisseAudioProcessorEditor)
};
