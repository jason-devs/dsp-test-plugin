// audio_processor.cpp

#include "audio_processor.h"

//==============================================================
// Constructor
//==============================================================

DSPTestAudioProcessor::DSPTestAudioProcessor()
    : AudioProcessor(
          BusesProperties()
              .withInput("Input", juce::AudioChannelSet::stereo(), true)
              .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", create_parameter_layout()) {
  output_gain = parameters.getRawParameterValue("output_gain");
}

//==============================================================
// Parameters
//==============================================================

juce::AudioProcessorValueTreeState::ParameterLayout
DSPTestAudioProcessor::create_parameter_layout() {
  juce::AudioProcessorValueTreeState::ParameterLayout layout;

  layout.add(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"output_gain", 1}, "Output Gain",
      juce::NormalisableRange<float>{0.0f, 2.0f, 0.001f}, 1.0f));

  return layout;
}

//==============================================================
// Audio preparation
//==============================================================

void DSPTestAudioProcessor::prepareToPlay(double sample_rate,
                                          int maximum_block_size) {
  // DSP preparation will go here.
}

void DSPTestAudioProcessor::releaseResources() {
  // DSP resource cleanup will go here.
}

//==============================================================
// Bus layout
//==============================================================

bool DSPTestAudioProcessor::isBusesLayoutSupported(
    const BusesLayout &layouts) const {
  const auto input = layouts.getMainInputChannelSet();
  const auto output = layouts.getMainOutputChannelSet();

  if (input != output)
    return false;

  return input == juce::AudioChannelSet::mono() ||
         input == juce::AudioChannelSet::stereo();
}

//==============================================================
// Audio processing
//==============================================================

void DSPTestAudioProcessor::processBlock(juce::AudioBuffer<float> &buffer,
                                         juce::MidiBuffer &midi_messages) {
  juce::ScopedNoDenormals no_denormals;

  const int input_channels = getTotalNumInputChannels();
  const int output_channels = getTotalNumOutputChannels();

  // Clear any output channels without corresponding inputs.
  for (int channel = input_channels; channel < output_channels; ++channel) {
    buffer.clear(channel, 0, buffer.getNumSamples());
  }

  // Apply output gain.
  const float gain = output_gain->load();

  buffer.applyGain(gain);
}

//==============================================================
// Editor
//==============================================================

juce::AudioProcessorEditor *DSPTestAudioProcessor::createEditor() {
  return new juce::GenericAudioProcessorEditor(*this);
}

bool DSPTestAudioProcessor::hasEditor() const { return true; }

//==============================================================
// Plugin information
//==============================================================

const juce::String DSPTestAudioProcessor::getName() const { return "DSP Test"; }

bool DSPTestAudioProcessor::acceptsMidi() const { return false; }

bool DSPTestAudioProcessor::producesMidi() const { return false; }

bool DSPTestAudioProcessor::isMidiEffect() const { return false; }

double DSPTestAudioProcessor::getTailLengthSeconds() const { return 0.0; }

//==============================================================
// Programs
//==============================================================

int DSPTestAudioProcessor::getNumPrograms() { return 1; }

int DSPTestAudioProcessor::getCurrentProgram() { return 0; }

void DSPTestAudioProcessor::setCurrentProgram(int index) {}

const juce::String DSPTestAudioProcessor::getProgramName(int index) {
  return {};
}

void DSPTestAudioProcessor::changeProgramName(int index,
                                              const juce::String &new_name) {}

//==============================================================
// State
//==============================================================

void DSPTestAudioProcessor::getStateInformation(
    juce::MemoryBlock &destination_data) {
  auto state = parameters.copyState();

  if (auto xml = state.createXml()) {
    copyXmlToBinary(*xml, destination_data);
  }
}

void DSPTestAudioProcessor::setStateInformation(const void *data,
                                                int size_in_bytes) {
  if (auto xml = getXmlFromBinary(data, size_in_bytes)) {
    if (xml->hasTagName(parameters.state.getType())) {
      parameters.replaceState(juce::ValueTree::fromXml(*xml));
    }
  }
}

//==============================================================
// Plugin entry point
//==============================================================

juce::AudioProcessor *JUCE_CALLTYPE createPluginFilter() {
  return new DSPTestAudioProcessor();
}
