#pragma once
// VST3 / host processor (D-046): a juce::AudioProcessor around the shared engine. Compiled headless (no editor) in the
// contract build and with a generic editor in the plug-in build (EGB_WITH_EDITOR=1, plugin/CMakeLists.txt).
// Every ParameterSnapshot field is a host parameter with the descriptor id as its stable id; values are stored as exact
// doubles so a default-parameter render equals the headless render bit for bit. State uses the facade's XML (schema 2).
#include "egb/PluginProcessor.h"
#include <juce_audio_processors_headless/juce_audio_processors_headless.h>
#include <memory>

namespace egb {
class EgbVstProcessor : public juce::AudioProcessor {
public:
  EgbVstProcessor();
  ~EgbVstProcessor() override;

  const juce::String getName() const override;
  void prepareToPlay(double sampleRate, int samplesPerBlock) override;
  void releaseResources() override;
  bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
  using juce::AudioProcessor::processBlock;
  void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) override;

  juce::AudioProcessorEditor* createEditor() override;
  bool hasEditor() const override;
  bool acceptsMidi() const override;
  bool producesMidi() const override;
  bool isMidiEffect() const override;
  double getTailLengthSeconds() const override;

  int getNumPrograms() override;
  int getCurrentProgram() override;
  void setCurrentProgram(int index) override;
  const juce::String getProgramName(int index) override;
  void changeProgramName(int index, const juce::String& newName) override;

  void getStateInformation(juce::MemoryBlock& destData) override;
  void setStateInformation(const void* data, int sizeInBytes) override;

private:
  struct Impl;
  std::unique_ptr<Impl> impl;
};
} // namespace egb
