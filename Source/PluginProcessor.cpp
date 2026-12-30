#include "PluginProcessor.h"
#include "PluginEditor.h"

MyPluginAudioProcessor::MyPluginAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
}

const juce::String MyPluginAudioProcessor::getName() const { return JucePlugin_Name; }
bool MyPluginAudioProcessor::acceptsMidi() const { return false; }
bool MyPluginAudioProcessor::producesMidi() const { return false; }
bool MyPluginAudioProcessor::isMidiEffect() const { return false; }
double MyPluginAudioProcessor::getTailLengthSeconds() const { return 0.0; }

int MyPluginAudioProcessor::getNumPrograms() { return 1; }
int MyPluginAudioProcessor::getCurrentProgram() { return 0; }
void MyPluginAudioProcessor::setCurrentProgram (int) {}
const juce::String MyPluginAudioProcessor::getProgramName (int) { return {}; }
void MyPluginAudioProcessor::changeProgramName (int, const juce::String&) {}

void MyPluginAudioProcessor::prepareToPlay (double, int) {}
void MyPluginAudioProcessor::releaseResources() {}

bool MyPluginAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;

    return layouts.getMainInputChannelSet() == out;
}

void MyPluginAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    for (auto ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());
}

bool MyPluginAudioProcessor::hasEditor() const { return true; }

juce::AudioProcessorEditor* MyPluginAudioProcessor::createEditor()
{
    return new MyPluginAudioProcessorEditor (*this);
}

void MyPluginAudioProcessor::getStateInformation (juce::MemoryBlock&) {}
void MyPluginAudioProcessor::setStateInformation (const void*, int) {}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MyPluginAudioProcessor();
}
