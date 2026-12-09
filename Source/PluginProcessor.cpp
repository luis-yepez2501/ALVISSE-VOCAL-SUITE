#include "PluginProcessor.h"
#include "PluginEditor.h"

AlvisseAudioProcessor::AlvisseAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                     .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout AlvisseAudioProcessor::createParameterLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout p;
    p.add(std::make_unique<AudioParameterBool>("BYPASS", "Bypass", false));
    p.add(std::make_unique<AudioParameterBool>("GATE", "Gate", true));
    p.add(std::make_unique<AudioParameterBool>("EQ", "EQ", true));
    p.add(std::make_unique<AudioParameterBool>("COMP", "Comp", true));
    p.add(std::make_unique<AudioParameterBool>("DRIVE", "Drive", false));
    p.add(std::make_unique<AudioParameterBool>("LIMIT", "Limit", true));
    p.add(std::make_unique<AudioParameterFloat>("IN", "Input", NormalisableRange<float>(-24.f, 24.f, .1f), 0.f));
    p.add(std::make_unique<AudioParameterFloat>("OUT", "Output", NormalisableRange<float>(-24.f, 24.f, .1f), 0.f));
    p.add(std::make_unique<AudioParameterFloat>("THRESH", "Gate Threshold", NormalisableRange<float>(-80.f, 0.f, .1f), -45.f));
    p.add(std::make_unique<AudioParameterFloat>("HPF", "Highpass", NormalisableRange<float>(20.f, 1000.f, 1.f), 80.f));
    p.add(std::make_unique<AudioParameterFloat>("COMPTH", "Comp Threshold", NormalisableRange<float>(-60.f, 0.f, .1f), -18.f));
    p.add(std::make_unique<AudioParameterFloat>("RATIO", "Ratio", NormalisableRange<float>(1.f, 20.f, .1f), 3.f));
    p.add(std::make_unique<AudioParameterFloat>("DRIVEAMT", "Drive Amount", NormalisableRange<float>(0.f, 1.f, .01f), .25f));
    p.add(std::make_unique<AudioParameterFloat>("MIX", "Mix", NormalisableRange<float>(0.f, 1.f, .01f), 1.f));
    return p;
}

bool AlvisseAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    auto in = layouts.getMainInputChannelSet();
    auto out = layouts.getMainOutputChannelSet();
    return (in == out) && (in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo());
}

void AlvisseAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    spec.sampleRate = sampleRate; spec.maximumBlockSize = (juce::uint32)samplesPerBlock;
    spec.numChannels = (juce::uint32)getTotalNumOutputChannels();
    gate.prepare(spec); compressor.prepare(spec); limiter.prepare(spec);
    gate.setAttack(5.0f); gate.setRelease(100.0f);
    compressor.setAttack(10.0f); compressor.setRelease(100.0f);
    limiter.setThreshold(-1.0f); limiter.setRelease(80.0f);
    for (int ch=0; ch<2; ++ch) {
        highpass[ch].reset(); lowpass[ch].reset();
    }
    dryBuffer.setSize((int)spec.numChannels, samplesPerBlock);
}

void AlvisseAudioProcessor::releaseResources() {}

void AlvisseAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = buffer.getNumChannels();
    const int samples = buffer.getNumSamples();
    if (dryBuffer.getNumSamples() < samples) dryBuffer.setSize(channels, samples, false, false, true);
    dryBuffer.makeCopyOf(buffer);
    auto* bypass = apvts.getRawParameterValue("BYPASS");
    if (bypass && bypass->load() > .5f) return;

    const float inDb = apvts.getRawParameterValue("IN")->load();
    buffer.applyGain(juce::Decibels::decibelsToGain(inDb));

    if (apvts.getRawParameterValue("GATE")->load() > .5f) {
        gate.setThreshold(apvts.getRawParameterValue("THRESH")->load());
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> ctx(block);
        gate.process(ctx);
    }

    if (apvts.getRawParameterValue("EQ")->load() > .5f) {
        auto hp = juce::dsp::IIR::Coefficients<float>::makeHighPass(spec.sampleRate,
                         apvts.getRawParameterValue("HPF")->load(), .707f);
        for (int ch=0; ch<channels; ++ch) highpass[ch].coefficients = hp;
        for (int ch=0; ch<channels; ++ch) {
            juce::dsp::AudioBlock<float> block(buffer);
            auto channelBlock = block.getSingleChannelBlock((size_t)ch);
            juce::dsp::ProcessContextReplacing<float> ctx(channelBlock);
            highpass[ch].process(ctx);
        }
    }

    if (apvts.getRawParameterValue("COMP")->load() > .5f) {
        compressor.setThreshold(apvts.getRawParameterValue("COMPTH")->load());
        compressor.setRatio(apvts.getRawParameterValue("RATIO")->load());
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> ctx(block);
        compressor.process(ctx);
    }

    if (apvts.getRawParameterValue("DRIVE")->load() > .5f) {
        const float amount = apvts.getRawParameterValue("DRIVEAMT")->load();
        for (int ch=0; ch<channels; ++ch) {
            auto* data = buffer.getWritePointer(ch);
            for (int i=0; i<samples; ++i)
                data[i] = std::tanh(data[i] * (1.0f + amount * 12.0f)) / std::tanh(1.0f + amount * 12.0f);
        }
    }

    if (apvts.getRawParameterValue("LIMIT")->load() > .5f) {
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> ctx(block);
        limiter.process(ctx);
    }

    const float outDb = apvts.getRawParameterValue("OUT")->load();
    buffer.applyGain(juce::Decibels::decibelsToGain(outDb));
}

void AlvisseAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, dest);
}
void AlvisseAudioProcessor::setStateInformation(const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size));
    if (xml && xml->hasTagName(apvts.state.getType())) apvts.replaceState(juce::ValueTree::fromXml(*xml));
}
juce::AudioProcessorEditor* AlvisseAudioProcessor::createEditor() { return new AlvisseAudioProcessorEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new AlvisseAudioProcessor(); }
