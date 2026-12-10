#include "PluginEditor.h"

namespace
{
    const juce::Colour bg          (0xff030914);
    const juce::Colour panel       (0xff07172b);
    const juce::Colour panelInner  (0xff041020);
    const juce::Colour cyan        (0xff13caff);
    const juce::Colour blue        (0xff176dff);
    const juce::Colour pale        (0xffd8f2ff);
    const juce::Colour muted       (0xff7398bb);
    const juce::Colour edge        (0xff164d82);

    constexpr int editorW = 1440;
    constexpr int editorH = 810;

    void styleSlider(juce::Slider& s)
    {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 82, 22);
        s.setLookAndFeel(nullptr); // assigned by the editor after construction
        s.setColour(juce::Slider::textBoxTextColourId, pale);
        s.setColour(juce::Slider::textBoxBackgroundColourId, panelInner);
        s.setColour(juce::Slider::textBoxOutlineColourId, edge);
        s.setColour(juce::Slider::textBoxHighlightColourId, cyan);
    }

    void styleToggle(juce::ToggleButton& b)
    {
        b.setClickingTogglesState(true);
        b.setColour(juce::ToggleButton::textColourId, pale);
    }
}

AlvisseLookAndFeel::AlvisseLookAndFeel()
{
    setColour(juce::PopupMenu::backgroundColourId, panel);
    setColour(juce::PopupMenu::textColourId, pale);
    setColour(juce::ComboBox::textColourId, pale);
    setColour(juce::ComboBox::backgroundColourId, panelInner);
    setColour(juce::ComboBox::outlineColourId, edge);
    setColour(juce::TextButton::textColourOffId, pale);
    setColour(juce::TextButton::textColourOnId, cyan);
}

void AlvisseLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h,
                                          float sliderPos, float startAngle, float endAngle,
                                          juce::Slider& slider)
{
    const float size = (float)juce::jmin(w, h) - 17.0f;
    const float cx = (float)x + (float)w * 0.5f;
    const float cy = (float)y + (float)h * 0.46f;
    const float radius = size * 0.5f;
    const float angle = startAngle + sliderPos * (endAngle - startAngle);

    g.setColour(juce::Colour(0xff09213a));
    g.fillEllipse(cx - radius, cy - radius, size, size);
    g.setColour(juce::Colour(0xff1a4770));
    g.drawEllipse(cx - radius, cy - radius, size, size, 2.5f);

    juce::Path track;
    track.addCentredArc(cx, cy, radius - 5.0f, radius - 5.0f, 0.0f,
                        startAngle, endAngle, true);
    g.setColour(juce::Colour(0xff153858));
    g.strokePath(track, juce::PathStrokeType(5.0f, juce::PathStrokeType::curved,
                                             juce::PathStrokeType::rounded));

    juce::Path valueArc;
    valueArc.addCentredArc(cx, cy, radius - 5.0f, radius - 5.0f, 0.0f,
                           startAngle, angle, true);
    g.setColour(cyan);
    g.strokePath(valueArc, juce::PathStrokeType(5.0f, juce::PathStrokeType::curved,
                                                 juce::PathStrokeType::rounded));

    juce::ColourGradient knobGrad(juce::Colour(0xff315779), cx - radius * 0.6f, cy - radius * 0.7f,
                                  juce::Colour(0xff071321), cx + radius * 0.6f, cy + radius * 0.7f, false);
    g.setGradientFill(knobGrad);
    g.fillEllipse(cx - radius * 0.68f, cy - radius * 0.68f, radius * 1.36f, radius * 1.36f);
    g.setColour(juce::Colour(0xff4e83aa));
    g.drawEllipse(cx - radius * 0.68f, cy - radius * 0.68f,
                  radius * 1.36f, radius * 1.36f, 1.2f);

    juce::Path pointer;
    pointer.addRoundedRectangle(-1.8f, -radius * 0.56f, 3.6f, radius * 0.34f, 1.5f);
    g.setColour(pale);
    g.fillPath(pointer, juce::AffineTransform::rotation(angle).translated(cx, cy));

    if (slider.isMouseOverOrDragging())
    {
        g.setColour(cyan.withAlpha(0.14f));
        g.drawEllipse(cx - radius - 4.0f, cy - radius - 4.0f,
                      size + 8.0f, size + 8.0f, 2.0f);
    }
}

void AlvisseLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& b,
                                          bool highlighted, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced(1.0f);
    const bool on = b.getToggleState();
    auto fill = on ? juce::Colour(0xff092b49) : juce::Colour(0xff07172a);
    if (highlighted) fill = fill.brighter(0.16f);
    if (down) fill = fill.brighter(0.25f);

    g.setColour(fill);
    g.fillRoundedRectangle(r, 11.0f);
    g.setColour(on ? cyan : edge);
    g.drawRoundedRectangle(r, 11.0f, on ? 1.8f : 1.0f);

    const float cy = r.getCentreY();
    const float cx = r.getX() + 22.0f;
    g.setColour(on ? cyan : juce::Colour(0xff29445d));
    g.fillEllipse(cx - 7.0f, cy - 7.0f, 14.0f, 14.0f);
    g.setColour(on ? juce::Colours::white.withAlpha(0.8f) : muted);
    g.drawEllipse(cx - 7.0f, cy - 7.0f, 14.0f, 14.0f, 1.0f);

    g.setColour(on ? pale : muted);
    g.setFont(juce::Font(14.0f, juce::Font::bold));
    g.drawText(b.getButtonText(), r.withTrimmedLeft(43.0f).toNearestInt(),
               juce::Justification::centredLeft);
    g.setColour(cyan.withAlpha(0.85f));
    juce::Path chevron;
    const float ax = r.getRight() - 19.0f;
    chevron.startNewSubPath(ax - 4.0f, cy - 2.0f);
    chevron.lineTo(ax, cy + 2.0f);
    chevron.lineTo(ax + 4.0f, cy - 2.0f);
    g.strokePath(chevron, juce::PathStrokeType(1.5f));
}

void AlvisseLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& b,
                                              const juce::Colour& background,
                                              bool highlighted, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced(1.0f);
    auto c = background;
    if (down) c = c.brighter(0.25f);
    else if (highlighted) c = c.brighter(0.12f);
    g.setColour(c);
    g.fillRoundedRectangle(r, 9.0f);
    g.setColour((highlighted || down) ? cyan : edge);
    g.drawRoundedRectangle(r, 9.0f, 1.2f);
}

void AlvisseLookAndFeel::drawComboBox(juce::Graphics& g, int w, int h, bool,
                                      int, int, int, int, juce::ComboBox& box)
{
    auto r = juce::Rectangle<float>(0.5f, 0.5f, (float)w - 1.0f, (float)h - 1.0f);
    g.setColour(panelInner);
    g.fillRoundedRectangle(r, 9.0f);
    g.setColour(box.hasKeyboardFocus(true) ? cyan : edge);
    g.drawRoundedRectangle(r, 9.0f, 1.2f);
    const float cx = (float)w - 19.0f;
    const float cy = (float)h * 0.5f;
    juce::Path arrow;
    arrow.startNewSubPath(cx - 4.0f, cy - 2.0f);
    arrow.lineTo(cx, cy + 2.0f);
    arrow.lineTo(cx + 4.0f, cy - 2.0f);
    g.setColour(cyan);
    g.strokePath(arrow, juce::PathStrokeType(1.7f));
}

AlvisseAudioProcessorEditor::AlvisseAudioProcessorEditor(AlvisseAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    const juce::StringArray navNames { "HOME", "TUNE", "GATE", "EQ", "COMP", "DRIVE",
                                       "DE-ESS", "DOUBLE", "CHORUS", "DELAY", "VERB", "LIMIT" };
    for (int i = 0; i < (int)navButtons.size(); ++i)
    {
        navButtons[(size_t)i] = std::make_unique<juce::TextButton>(navNames[i]);
        auto& b = *navButtons[(size_t)i];
        b.setLookAndFeel(&alvisseLookAndFeel);
        b.setColour(juce::TextButton::buttonColourId, panelInner);
        b.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff063b62));
        b.setClickingTogglesState(false);
        b.onClick = [this, i] { selectPage(i); };
        addAndMakeVisible(b);
    }

    presetBox.addItem("INIT / DEFAULT", 1);
    presetBox.addItem("VOCAL CLEAN", 2);
    presetBox.addItem("URBAN LEAD", 3);
    presetBox.addItem("AIR + EDGE", 4);
    presetBox.setSelectedId(1, juce::dontSendNotification);
    presetBox.setLookAndFeel(&alvisseLookAndFeel);
    addAndMakeVisible(presetBox);

    pageTitle.setText("HOME  /  SIGNAL OVERVIEW", juce::dontSendNotification);
    pageTitle.setFont(juce::Font(15.0f, juce::Font::bold));
    pageTitle.setColour(juce::Label::textColourId, pale);
    pageTitle.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(pageTitle);

    for (auto* s : { &input, &output, &gateThresh, &hpf, &compThresh, &ratio, &drive })
    {
        styleSlider(*s);
        s->setLookAndFeel(&alvisseLookAndFeel);
        addAndMakeVisible(*s);
    }

    input.setName("INPUT");
    output.setName("OUTPUT");
    gateThresh.setName("GATE THRESH");
    hpf.setName("HPF");
    compThresh.setName("COMP THRESH");
    ratio.setName("RATIO");
    drive.setName("DRIVE");

    const juce::StringArray labels { "INPUT", "OUTPUT", "GATE THRESH", "HPF", "COMP THRESH", "RATIO", "DRIVE" };
    for (int i = 0; i < (int)controlLabels.size(); ++i)
    {
        controlLabels[(size_t)i] = std::make_unique<juce::Label>();
        controlLabels[(size_t)i]->setText(labels[i], juce::dontSendNotification);
        controlLabels[(size_t)i]->setFont(juce::Font(13.0f, juce::Font::bold));
        controlLabels[(size_t)i]->setColour(juce::Label::textColourId, cyan);
        controlLabels[(size_t)i]->setJustificationType(juce::Justification::centred);
        addAndMakeVisible(*controlLabels[(size_t)i]);
    }

    for (auto* b : { &gateOn, &eqOn, &compOn, &driveOn, &limitOn, &bypass })
    {
        styleToggle(*b);
        b->setLookAndFeel(&alvisseLookAndFeel);
        addAndMakeVisible(*b);
    }

    gateOn.setButtonText("GATE");
    eqOn.setButtonText("EQ");
    compOn.setButtonText("COMP");
    driveOn.setButtonText("DRIVE");
    limitOn.setButtonText("LIMIT");
    bypass.setButtonText("MASTER BYPASS");

    auto& a = processor.apvts;
    inAttach      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(a, "IN", input);
    outAttach     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(a, "OUT", output);
    gateAttach    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(a, "THRESH", gateThresh);
    hpfAttach     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(a, "HPF", hpf);
    compAttach    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(a, "COMPTH", compThresh);
    ratioAttach   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(a, "RATIO", ratio);
    driveAttach   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(a, "DRIVEAMT", drive);

    gateBtnAttach  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(a, "GATE", gateOn);
    eqBtnAttach    = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(a, "EQ", eqOn);
    compBtnAttach  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(a, "COMP", compOn);
    driveBtnAttach = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(a, "DRIVE", driveOn);
    limitBtnAttach = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(a, "LIMIT", limitOn);
    bypassAttach   = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(a, "BYPASS", bypass);

    setResizable(true, true);
    setResizeLimits(1120, 630, 1920, 1080);
    setSize(editorW, editorH); // Call resized() only after every child component exists.

    startTimerHz(30);
}

AlvisseAudioProcessorEditor::~AlvisseAudioProcessorEditor()
{
    stopTimer();
    for (auto& b : navButtons) if (b) b->setLookAndFeel(nullptr);
    for (auto* s : { &input, &output, &gateThresh, &hpf, &compThresh, &ratio, &drive }) s->setLookAndFeel(nullptr);
    for (auto* b : { &gateOn, &eqOn, &compOn, &driveOn, &limitOn, &bypass }) b->setLookAndFeel(nullptr);
    presetBox.setLookAndFeel(nullptr);
}

void AlvisseAudioProcessorEditor::selectPage(int page)
{
    selectedPage = juce::jlimit(0, 11, page);
    static const char* titles[] = {
        "HOME  /  SIGNAL OVERVIEW", "TUNE  /  PITCH CONTROL", "GATE  /  NOISE CONTROL",
        "EQ  /  FILTER SECTION", "COMP  /  DYNAMIC CONTROL", "DRIVE  /  HARMONICS",
        "DE-ESS  /  SIBILANCE", "DOUBLE  /  VOICE LAYER", "CHORUS  /  MODULATION",
        "DELAY  /  ECHO", "VERB  /  REVERB", "LIMIT  /  PEAK CONTROL"
    };
    pageTitle.setText(titles[selectedPage], juce::dontSendNotification);
    repaint();
}

void AlvisseAudioProcessorEditor::drawWaveform(juce::Graphics& g, juce::Rectangle<float> area)
{
    juce::Graphics::ScopedSaveState savedState(g);
    g.reduceClipRegion(area.toNearestInt());
    const float mid = area.getCentreY();
    for (int i = 0; i < 170; ++i)
    {
        const float x = area.getX() + 8.0f + (area.getWidth() - 16.0f) * (float)i / 169.0f;
        const float env = 0.25f + 0.75f * std::sin(juce::MathConstants<float>::pi * (float)i / 169.0f);
        const float wave = (0.18f + 0.82f * std::abs(std::sin((float)i * 1.71f) *
                           std::cos((float)i * 0.23f))) * env;
        const float hh = 9.0f + wave * area.getHeight() * 0.35f;
        g.setColour(cyan.withAlpha(0.35f + 0.55f * wave));
        g.drawLine(x, mid - hh, x, mid + hh, 2.0f);
    }
}

void AlvisseAudioProcessorEditor::paint(juce::Graphics& g)
{
    const float sx = (float)getWidth() / (float)editorW;
    const float sy = (float)getHeight() / (float)editorH;
    g.fillAll(bg);

    juce::ColourGradient background(juce::Colour(0xff0b2340), 0.0f, 0.0f,
                                    bg, (float)getWidth(), (float)getHeight(), false);
    g.setGradientFill(background);
    g.fillAll();

    auto glow = [&](juce::Rectangle<float> r, float radius)
    {
        g.setColour(blue.withAlpha(0.13f));
        g.drawRoundedRectangle(r.expanded(3.0f), radius + 3.0f, 5.0f);
        g.setColour(cyan.withAlpha(0.65f));
        g.drawRoundedRectangle(r, radius, 1.5f);
    };

    const auto top = juce::Rectangle<float>(14*sx, 12*sy, getWidth()-28*sx, 104*sy);
    const auto hero = juce::Rectangle<float>(14*sx, 128*sy, getWidth()-350*sx, 490*sy);
    const auto chain = juce::Rectangle<float>(getWidth()-320*sx, 128*sy, 306*sx, 490*sy);
    const auto deck = juce::Rectangle<float>(14*sx, 632*sy, getWidth()-350*sx, 164*sy);
    const auto bypassPanel = juce::Rectangle<float>(getWidth()-320*sx, 632*sy, 306*sx, 164*sy);

    g.setColour(panel);
    g.fillRoundedRectangle(top, 18.0f);
    g.fillRoundedRectangle(hero, 22.0f);
    g.fillRoundedRectangle(chain, 22.0f);
    g.fillRoundedRectangle(deck, 20.0f);
    g.fillRoundedRectangle(bypassPanel, 20.0f);

    glow(top, 18.0f); glow(hero, 22.0f); glow(chain, 22.0f); glow(deck, 20.0f); glow(bypassPanel, 20.0f);

    // Header identity and separator.
    g.setColour(pale);
    g.setFont(juce::Font(33.0f * sx, juce::Font::bold));
    g.drawText("ALVISSE", 36*sx, 24*sy, 300*sx, 44*sy, juce::Justification::centredLeft);
    g.setColour(cyan);
    g.setFont(juce::Font(12.0f * sx, juce::Font::bold));
    g.drawText("V O C A L   S U I T E", 42*sx, 66*sy, 300*sx, 22*sy, juce::Justification::centredLeft);
    g.setColour(cyan.withAlpha(0.75f));
    g.drawLine(34*sx, 108*sy, getWidth()-34*sx, 108*sy, 1.5f);

    // Hero display.
    g.setColour(cyan.withAlpha(0.12f));
    g.fillRoundedRectangle(hero.reduced(18*sx, 18*sy), 16.0f);
    g.setColour(pale);
    g.setFont(juce::Font(16.0f * sx, juce::Font::bold));
    g.drawText("NOW PROCESSING   /   INIT", hero.getX()+25*sx, hero.getY()+18*sy,
               hero.getWidth()-50*sx, 30*sy, juce::Justification::centred);
    auto waveArea = hero.reduced(34*sx, 92*sy).withHeight(220*sy).translated(0, 25*sy);
    drawWaveform(g, waveArea);

    g.setColour(juce::Colour(0xffb9eaff));
    g.setFont(juce::Font(76.0f * sx, juce::Font::bold));
    g.drawText("ALVISSE", hero.getX()+40*sx, hero.getCentreY()-38*sy,
               hero.getWidth()-80*sx, 86*sy, juce::Justification::centred);
    g.setColour(cyan);
    g.setFont(juce::Font(20.0f * sx, juce::Font::bold));
    g.drawText("V O C A L   S U I T E", hero.getX()+40*sx, hero.getCentreY()+47*sy,
               hero.getWidth()-80*sx, 34*sy, juce::Justification::centred);

    g.setColour(edge);
    g.drawLine(hero.getX()+28*sx, hero.getBottom()-67*sy,
               hero.getRight()-28*sx, hero.getBottom()-67*sy, 1.0f);
    g.setColour(cyan);
    g.setFont(juce::Font(13.0f * sx, juce::Font::bold));
    g.drawText("INPUT", hero.getX()+45*sx, hero.getBottom()-53*sy, 110*sx, 28*sy,
               juce::Justification::centredLeft);
    g.drawText("A", hero.getCentreX()-32*sx, hero.getBottom()-53*sy, 32*sx, 28*sy,
               juce::Justification::centred);
    g.drawText("B", hero.getCentreX()+5*sx, hero.getBottom()-53*sy, 32*sx, 28*sy,
               juce::Justification::centred);
    g.drawText("OUTPUT", hero.getRight()-155*sx, hero.getBottom()-53*sy, 110*sx, 28*sy,
               juce::Justification::centredRight);

    // Right-side chain title and labels.
    g.setColour(cyan);
    g.setFont(juce::Font(16.0f * sx, juce::Font::bold));
    g.drawText("✦  CHAIN", chain.getX()+22*sx, chain.getY()+15*sy, chain.getWidth()-44*sx, 28*sy,
               juce::Justification::centredLeft);

    // Lower deck.
    g.setColour(cyan);
    g.setFont(juce::Font(14.0f * sx, juce::Font::bold));
    g.drawText("CONTROL DECK", deck.getX()+18*sx, deck.getY()+8*sy, deck.getWidth()-36*sx, 22*sy,
               juce::Justification::centred);
    g.setColour(pale);
    g.setFont(juce::Font(12.0f * sx));
    g.drawText("PROCESSING PARAMETERS", deck.getX()+20*sx, deck.getBottom()-23*sy,
               deck.getWidth()-40*sx, 18*sy, juce::Justification::centred);

    // Master bypass visual frame.
    g.setColour(cyan.withAlpha(bypass.getToggleState() ? 0.9f : 0.25f));
    g.drawEllipse(bypassPanel.getCentreX()-43*sx, bypassPanel.getY()+17*sy,
                  86*sx, 86*sy, 3.0f);
    g.setColour(pale);
    g.setFont(juce::Font(12.0f * sx, juce::Font::bold));
    g.drawText("MASTER", bypassPanel.getX()+15*sx, bypassPanel.getBottom()-28*sy,
               bypassPanel.getWidth()-30*sx, 18*sy, juce::Justification::centred);
}

void AlvisseAudioProcessorEditor::resized()
{
    const float sx = (float)getWidth() / (float)editorW;
    const float sy = (float)getHeight() / (float)editorH;
    auto px = [sx](float v) { return juce::roundToInt(v * sx); };
    auto py = [sy](float v) { return juce::roundToInt(v * sy); };

    const int navX = px(390), navY = py(44), navW = px(69), navH = py(40);
    for (int i = 0; i < (int)navButtons.size(); ++i)
    {
        navButtons[(size_t)i]->setBounds(navX + i * navW, navY, navW - px(3), navH);
    }
    presetBox.setBounds(getWidth()-px(205), py(39), px(170), py(42));

    // Module chain: the five implemented switches are real APVTS controls.
    const int chainX = getWidth()-px(294);
    const int chainY = py(177);
    const int rowH = py(49);
    gateOn.setBounds(chainX, chainY, px(260), py(38));
    eqOn.setBounds(chainX, chainY+rowH, px(260), py(38));
    compOn.setBounds(chainX, chainY+rowH*2, px(260), py(38));
    driveOn.setBounds(chainX, chainY+rowH*3, px(260), py(38));
    limitOn.setBounds(chainX, chainY+rowH*4, px(260), py(38));

    bypass.setBounds(getWidth()-px(284), py(736), px(230), py(38));

    // Seven controls across the lower deck.
    juce::Slider* sliders[] = { &input, &output, &gateThresh, &hpf, &compThresh, &ratio, &drive };
    const int deckStart = px(38);
    const int deckWidth = getWidth()-px(390);
    const int cell = deckWidth / 7;
    for (int i = 0; i < 7; ++i)
    {
        const int x = deckStart + i * cell;
        controlLabels[(size_t)i]->setBounds(x, py(650), cell, py(22));
        sliders[i]->setBounds(x + px(7), py(670), cell - px(14), py(119));
    }
}

void AlvisseAudioProcessorEditor::timerCallback()
{
    repaint();
}
