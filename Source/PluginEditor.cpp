#include "PluginEditor.h"

static juce::Colour bg(0xff07111f);
static juce::Colour panel(0xff0b1d32);
static juce::Colour cyan(0xff13bfff);
static juce::Colour blue(0xff2878ff);
static juce::Colour pale(0xffc8eaff);

static void styleSlider(juce::Slider& s)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 68, 20);

    s.setColour(juce::Slider::rotarySliderFillColourId, cyan);
    s.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff183c60));
    s.setColour(juce::Slider::thumbColourId, pale);
    s.setColour(juce::Slider::textBoxTextColourId, pale);
    s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff183c60));
    s.setColour(juce::Slider::textBoxBackgroundColourId, bg);
}

static void styleToggle(juce::ToggleButton& b)
{
    b.setColour(juce::ToggleButton::textColourId, pale);
    b.setColour(juce::ToggleButton::tickColourId, cyan);
    b.setColour(juce::ToggleButton::tickDisabledColourId, juce::Colour(0xff34465c));
}

AlvisseAudioProcessorEditor::AlvisseAudioProcessorEditor(AlvisseAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(1120, 690);

    logo.setText("ALVISSE   /   VOCAL SUITE", juce::dontSendNotification);
    logo.setFont(juce::Font(28.0f, juce::Font::bold));
    logo.setColour(juce::Label::textColourId, pale);
    addAndMakeVisible(logo);

    tagline.setText("SIGNAL PROCESSING SYSTEM     //     VST3", juce::dontSendNotification);
    tagline.setColour(juce::Label::textColourId, cyan);
    addAndMakeVisible(tagline);

    presetBox.addItem("INIT  /  DEFAULT", 1);
    presetBox.addItem("VOCAL CLEAN", 2);
    presetBox.addItem("URBAN LEAD", 3);
    presetBox.addItem("AIR + EDGE", 4);

    presetBox.setColour(juce::ComboBox::backgroundColourId, panel);
    presetBox.setColour(juce::ComboBox::textColourId, pale);
    addAndMakeVisible(presetBox);

    for (auto* s : { &input, &output, &gateThresh, &hpf, &compThresh, &ratio, &drive })
    {
        styleSlider(*s);
        addAndMakeVisible(*s);
    }

    input.setName("INPUT");
    output.setName("OUTPUT");
    gateThresh.setName("GATE THRESH");
    hpf.setName("HPF");
    compThresh.setName("COMP THRESH");
    ratio.setName("RATIO");
    drive.setName("DRIVE");

    for (auto* b : { &gateOn, &eqOn, &compOn, &driveOn, &limitOn, &bypass })
    {
        styleToggle(*b);
        addAndMakeVisible(*b);
    }

    gateOn.setButtonText("GATE");
    eqOn.setButtonText("EQ");
    compOn.setButtonText("COMP");
    driveOn.setButtonText("DRIVE");
    limitOn.setButtonText("LIMIT");
    bypass.setButtonText("MASTER BYPASS");

    auto& a = processor.apvts;

    inAttach = new juce::AudioProcessorValueTreeState::SliderAttachment(a, "IN", input);
    outAttach = new juce::AudioProcessorValueTreeState::SliderAttachment(a, "OUT", output);
    gateAttach = new juce::AudioProcessorValueTreeState::SliderAttachment(a, "THRESH", gateThresh);
    hpfAttach = new juce::AudioProcessorValueTreeState::SliderAttachment(a, "HPF", hpf);
    compAttach = new juce::AudioProcessorValueTreeState::SliderAttachment(a, "COMPTH", compThresh);
    ratioAttach = new juce::AudioProcessorValueTreeState::SliderAttachment(a, "RATIO", ratio);
    driveAttach = new juce::AudioProcessorValueTreeState::SliderAttachment(a, "DRIVEAMT", drive);

    gateBtnAttach = new juce::AudioProcessorValueTreeState::ButtonAttachment(a, "GATE", gateOn);
    eqBtnAttach = new juce::AudioProcessorValueTreeState::ButtonAttachment(a, "EQ", eqOn);
    compBtnAttach = new juce::AudioProcessorValueTreeState::ButtonAttachment(a, "COMP", compOn);
    driveBtnAttach = new juce::AudioProcessorValueTreeState::ButtonAttachment(a, "DRIVE", driveOn);
    limitBtnAttach = new juce::AudioProcessorValueTreeState::ButtonAttachment(a, "LIMIT", limitOn);
    bypassAttach = new juce::AudioProcessorValueTreeState::ButtonAttachment(a, "BYPASS", bypass);

    startTimerHz(30);
}

AlvisseAudioProcessorEditor::~AlvisseAudioProcessorEditor() {}

void AlvisseAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(bg);

    g.setGradientFill(
        juce::ColourGradient(
            juce::Colour(0xff102e50), 0.0f, 0.0f,
            juce::Colour(0xff06101e),
            (float)getWidth(), (float)getHeight(), false
        )
    );
    g.fillAll(bg);

    g.setColour(juce::Colour(0xff102e50));
    g.fillRoundedRectangle(16, 80, (float)getWidth() - 32, 390, 18);

    g.setColour(juce::Colour(0xff0c2540));
    g.fillRoundedRectangle(16, 490, (float)getWidth() - 32, 180, 18);

    g.setColour(blue);
    g.drawRoundedRectangle(16, 80, (float)getWidth() - 32, 390, 18, 1.5f);
    g.drawRoundedRectangle(16, 490, (float)getWidth() - 32, 180, 18, 1.5f);

    g.setColour(cyan);
    g.drawLine(30, 76, (float)getWidth() - 30, 76, 2);

    g.setColour(pale);
    g.setFont(15);
    g.drawText("NOW PROCESSING   /   INIT", 30, 100, getWidth() - 60, 26, juce::Justification::centred);

    g.setColour(juce::Colour(0xff0b4d8e));
    g.fillRoundedRectangle(38, 142, (float)getWidth() - 340, 270, 12);

    // Decorative waveform bars
    g.setColour(cyan);

    for (int i = 0; i < 100; i++)
    {
        float x = 52 + i * ((getWidth() - 390) / 100.0f);
        float h = 8.0f + (float)((i * 37) % 65);
        g.drawLine(x, 278 - h, x, 278 + h, 1.5f);
    }

    g.setColour(juce::Colour(0xffb7e7ff));
    g.setFont(juce::Font(42.0f, juce::Font::bold));
    g.drawText("ALVISSE", 50, 215, getWidth() - 390, 70, juce::Justification::centred);

    g.setColour(cyan);
    g.setFont(18);
    g.drawText("VOCAL  /  SIGNAL SUITE", 50, 286, getWidth() - 390, 32, juce::Justification::centred);

    g.setColour(pale);
    g.setFont(14);
    g.drawText("CHAIN  /  MODULES", getWidth() - 300, 103, 250, 24, juce::Justification::centred);
    g.drawText("CONTROL DECK", 30, 505, getWidth() - 60, 24, juce::Justification::centred);
}

void AlvisseAudioProcessorEditor::resized()
{
    logo.setBounds(28, 15, 410, 45);
    tagline.setBounds(30, 52, 360, 20);
    presetBox.setBounds(getWidth() - 230, 25, 200, 32);

    const int chainX = getWidth() - 290;

    gateOn.setBounds(chainX, 135, 250, 30);
    eqOn.setBounds(chainX, 180, 250, 30);
    compOn.setBounds(chainX, 225, 250, 30);
    driveOn.setBounds(chainX, 270, 250, 30);
    limitOn.setBounds(chainX, 315, 250, 30);
    bypass.setBounds(chainX, 365, 250, 40);

    input.setBounds(35, 535, 150, 125);
    output.setBounds(190, 535, 150, 125);
    gateThresh.setBounds(370, 535, 150, 125);
    hpf.setBounds(530, 535, 150, 125);
    compThresh.setBounds(690, 535, 150, 125);
    ratio.setBounds(850, 535, 150, 125);
    drive.setBounds(990, 535, 110, 125);
}

void AlvisseAudioProcessorEditor::timerCallback()
{
    repaint();
}
