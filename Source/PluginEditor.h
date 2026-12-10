#pragma once
#include "PluginProcessor.h"
#include <memory>
#include <array>

class AlvisseLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    AlvisseLookAndFeel();
    void drawRotarySlider(juce::Graphics&, int, int, int, int, float, float, float, juce::Slider&) override;
    void drawToggleButton(juce::Graphics&, juce::ToggleButton&, bool, bool) override;
    void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour&,
                              bool, bool) override;
    void drawComboBox(juce::Graphics&, int, int, bool, int, int, int, int, juce::ComboBox&) override;
};

class AlvisseAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit AlvisseAudioProcessorEditor(AlvisseAudioProcessor&);
    ~AlvisseAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void selectPage(int page);
    void drawWaveform(juce::Graphics&, juce::Rectangle<float> area);

    AlvisseAudioProcessor& processor;
    AlvisseLookAndFeel alvisseLookAndFeel;

    juce::Slider input, output, gateThresh, hpf, compThresh, ratio, drive;
    juce::ToggleButton gateOn, eqOn, compOn, driveOn, limitOn, bypass;

    juce::ComboBox presetBox;
    juce::Label pageTitle;
    std::array<std::unique_ptr<juce::TextButton>, 12> navButtons;
    std::array<std::unique_ptr<juce::Label>, 7> controlLabels;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inAttach, outAttach,
        gateAttach, hpfAttach, compAttach, ratioAttach, driveAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> gateBtnAttach,
        eqBtnAttach, compBtnAttach, driveBtnAttach, limitBtnAttach, bypassAttach;

    int selectedPage = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AlvisseAudioProcessorEditor)
};
