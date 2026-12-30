// audio_processor.h

#pragma once

#include <juce_audio_utils/juce_audio_utils.h>

class DSPTestAudioProcessor : public juce::AudioProcessor {
public:
  DSPTestAudioProcessor();
  ~DSPTestAudioProcessor() override = default;

  void prepareToPlay(double sample_rate, int maximum_block_size) override;
  void releaseResources() override;

  bool isBusesLayoutSupported(const BusesLayout &layouts) const override;

  void processBlock(juce::AudioBuffer<float> &buffer,
                    juce::MidiBuffer &midi_messages) override;

  juce::AudioProcessorEditor *createEditor() override;
  bool hasEditor() const override;

  const juce::String getName() const override;

  bool acceptsMidi() const override;
  bool producesMidi() const override;
  bool isMidiEffect() const override;

  double getTailLengthSeconds() const override;

  int getNumPrograms() override;
  int getCurrentProgram() override;
  void setCurrentProgram(int index) override;
  const juce::String getProgramName(int index) override;
  void changeProgramName(int index, const juce::String &new_name) override;

  void getStateInformation(juce::MemoryBlock &destination_data) override;
  void setStateInformation(const void *data, int size_in_bytes) override;

private:
  static juce::AudioProcessorValueTreeState::ParameterLayout
  create_parameter_layout();

  juce::AudioProcessorValueTreeState parameters;

  std::atomic<float> *output_gain = nullptr;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DSPTestAudioProcessor)
};
