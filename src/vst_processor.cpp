// VST3 / host processor around the shared engine (D-046).
#include "egb/VstProcessor.h"
#include "param_access.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>
#ifndef EGB_WITH_EDITOR
#define EGB_WITH_EDITOR 0  // 1 in the plug-in build (plugin/CMakeLists.txt): generic host-parameter editor
#endif
#if EGB_WITH_EDITOR
#include <juce_audio_processors/juce_audio_processors.h>
#endif

namespace egb {
namespace {

std::vector<juce::String> splitChoices(const char* csv) {
  std::vector<juce::String> out;
  if (csv == nullptr) return out;
  juce::StringArray parts;
  parts.addTokens(juce::String(csv), ",", "");
  for (auto& s : parts) out.push_back(s.trim());
  return out;
}

juce::String displayName(const char* id) {
  juce::String n(id);
  n = n.replaceCharacter('_', ' ');
  return n.substring(0, 1).toUpperCase() + n.substring(1);
}

// A host parameter holding its value as an exact double in an atomic. The host sees the normalised float value;
// state loading sets the exact double, so untouched parameters keep the engine's default doubles unchanged.
class EgbParameter : public juce::RangedAudioParameter {
public:
  EgbParameter(const ParameterDescriptor& d, int accessorIndex)
      : juce::RangedAudioParameter(juce::ParameterID{d.id, 1}, displayName(d.id)),
        desc(d), accessor(accessorIndex), choices(splitChoices(d.choices)),
        range((float)std::min(d.minValue, d.maxValue), (float)std::max(d.minValue, d.maxValue),
              d.type == ParamType::Float ? 0.0f : 1.0f),
        value(d.defaultValue) {}

  const juce::NormalisableRange<float>& getNormalisableRange() const override { return range; }
  double exact() const noexcept { return value.load(std::memory_order_relaxed); }
  int accessorIdx() const noexcept { return accessor; }
  void setExact(double v) noexcept { value.store(snap(v), std::memory_order_relaxed); }

  float getValue() const override { return range.convertTo0to1((float)exact()); }
  void setValue(float normalised) override { value.store(snap((double)range.convertFrom0to1(normalised)), std::memory_order_relaxed); }
  float getDefaultValue() const override { return range.convertTo0to1((float)desc.defaultValue); }
  int getNumSteps() const override { return discrete() ? (int)std::lround(desc.maxValue - desc.minValue) + 1 : 0x7fffffff; }
  bool isDiscrete() const override { return discrete(); }
  bool isBoolean() const override { return desc.type == ParamType::Bool; }
  juce::StringArray getAllValueStrings() const override {
    juce::StringArray s;
    if (desc.type == ParamType::Choice) for (auto& c : choices) s.add(c);
    return s;
  }
  juce::String getText(float normalised, int) const override {
    const double v = snap((double)range.convertFrom0to1(normalised));
    switch (desc.type) {
      case ParamType::Choice: { const size_t i = (size_t)std::lround(v); return i < choices.size() ? choices[i] : juce::String((int)i); }
      case ParamType::Bool: return v >= 0.5 ? "on" : "off";
      case ParamType::Int: return juce::String((int)std::lround(v));
      default: return juce::String(v, 3);
    }
  }
  float getValueForText(const juce::String& text) const override {
    if (desc.type == ParamType::Choice) {
      for (size_t i = 0; i < choices.size(); ++i) if (choices[i].equalsIgnoreCase(text.trim())) return range.convertTo0to1((float)i);
    } else if (desc.type == ParamType::Bool) {
      const auto t = text.trim().toLowerCase();
      return (t == "on" || t == "1" || t == "true") ? 1.0f : 0.0f;
    }
    return range.convertTo0to1((float)text.getDoubleValue());
  }

private:
  bool discrete() const noexcept { return desc.type != ParamType::Float; }
  double snap(double v) const noexcept {
    const double lo = std::min(desc.minValue, desc.maxValue), hi = std::max(desc.minValue, desc.maxValue);
    if (!std::isfinite(v)) return desc.defaultValue;
    if (discrete()) v = std::round(v);
    return std::clamp(v, lo, hi);
  }

  const ParameterDescriptor& desc;
  const int accessor;
  const std::vector<juce::String> choices;
  const juce::NormalisableRange<float> range;
  std::atomic<double> value;
};

} // namespace

struct EgbVstProcessor::Impl {
  EgbAudioProcessor core;     // the engine, driven from the audio thread only
  EgbAudioProcessor codec;    // parses and writes state on the message thread (its own engine, never rendered)
  std::vector<EgbParameter*> params; // owned by the juce::AudioProcessor
  ParameterSnapshot applied;  // the snapshot the engine runs with (audio thread)
  bool engineReady{false};

  ParameterSnapshot snapshotFromHost() const {
    ParameterSnapshot s;
    for (const auto* p : params) setParameterByIndex(s, (size_t)p->accessorIdx(), p->exact());
    return s;
  }
};

EgbVstProcessor::EgbVstProcessor()
    : juce::AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      impl(std::make_unique<Impl>()) {
  for (const auto& d : ParameterSnapshot::descriptors()) {
    const int a = accessorIndexForId(d.id);
    jassert(a >= 0);
    auto* p = new EgbParameter(d, a);
    impl->params.push_back(p);
    addParameter(p);
  }
  impl->applied = impl->snapshotFromHost();
  impl->core.currentParams = impl->applied;
  impl->core.engine.setParameters(impl->applied);
  impl->engineReady = true;
}

EgbVstProcessor::~EgbVstProcessor() = default;

const juce::String EgbVstProcessor::getName() const { return "Electric Guitar Builder"; }

void EgbVstProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
  try {
    impl->core.prepareToPlay(sampleRate, std::clamp(samplesPerBlock, 1, 8192));
    impl->engineReady = true;
  } catch (const std::exception&) {
    impl->engineReady = false; // unsupported sample rate: stay silent instead of throwing into the host
  }
}

void EgbVstProcessor::releaseResources() { impl->core.releaseResources(); }

bool EgbVstProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
  if (!layouts.inputBuses.isEmpty() && !layouts.getMainInputChannelSet().isDisabled()) return false;
  const auto out = layouts.getMainOutputChannelSet();
  return out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo();
}

void EgbVstProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) {
  // No allocation, locks or I/O here (D-005, T-014): parameters are atomics, the snapshot is a value type and
  // ParameterSnapshot::validate allocates nothing on success.
  if (buffer.getNumChannels() == 0 || buffer.getNumSamples() == 0) return;
  if (!impl->engineReady) { buffer.clear(); return; }
  const ParameterSnapshot s = impl->snapshotFromHost();
  if (!(s == impl->applied)) {
    if (ParameterSnapshot::validate(s).ok) {
      impl->core.engine.setParameters(s);
      impl->core.currentParams = s;
      impl->applied = s;
    }
  }
  impl->core.processBlock(buffer, midi);
}

juce::AudioProcessorEditor* EgbVstProcessor::createEditor() {
#if EGB_WITH_EDITOR
  return new juce::GenericAudioProcessorEditor(*this);
#else
  return nullptr;
#endif
}
bool EgbVstProcessor::hasEditor() const { return EGB_WITH_EDITOR != 0; }
bool EgbVstProcessor::acceptsMidi() const { return true; }
bool EgbVstProcessor::producesMidi() const { return false; }
bool EgbVstProcessor::isMidiEffect() const { return false; }
double EgbVstProcessor::getTailLengthSeconds() const { return 1.5; }

int EgbVstProcessor::getNumPrograms() { return 1; }
int EgbVstProcessor::getCurrentProgram() { return 0; }
void EgbVstProcessor::setCurrentProgram(int) {}
const juce::String EgbVstProcessor::getProgramName(int) { return "Default"; }
void EgbVstProcessor::changeProgramName(int, const juce::String&) {}

void EgbVstProcessor::getStateInformation(juce::MemoryBlock& destData) {
  impl->codec.currentParams = impl->snapshotFromHost();
  impl->codec.getStateInformation(destData);
}

void EgbVstProcessor::setStateInformation(const void* data, int sizeInBytes) {
  // The codec facade validates the whole state atomically (size limit, schema 1 or 2, exact id sets, ranges) and keeps
  // the current parameters when it rejects it. Its engine is never rendered, so nothing races with the audio thread.
  impl->codec.currentParams = impl->snapshotFromHost();
  impl->codec.setStateInformation(data, sizeInBytes);
  const ParameterSnapshot& s = impl->codec.currentParams;
  for (auto* p : impl->params) {
    const double v = getParameterByIndex(s, (size_t)p->accessorIdx());
    if (v != p->exact()) {
      p->setExact(v);
      p->sendValueChangedMessageToListeners(p->getValue());
    }
  }
}

} // namespace egb
