// T-056..T-061 (D-046): the VST3 / host processor egb::EgbVstProcessor and the plug-in build files.
// Included at the end of src/contract_main.cpp (uses its check, repo, readFile, renderFile helpers).
#include "egb/VstProcessor.h"
#include "../../src/param_access.h"
#include <functional>
#include <random>

namespace {

juce::RangedAudioParameter* vstParam(egb::EgbVstProcessor& p, const std::string& id) {
  for (auto* q : p.getParameters())
    if (auto* r = dynamic_cast<juce::RangedAudioParameter*>(q))
      if (r->getParameterID().toStdString() == id) return r;
  return nullptr;
}

// Sets a host parameter through its normalised value, as a host would; returns the effective value.
double vstSetHost(egb::EgbVstProcessor& proc, const std::string& id, double value) {
  auto* p = vstParam(proc, id);
  if (!p) return std::nan("");
  const float n = p->convertTo0to1((float)value);
  p->setValueNotifyingHost(n);
  return (double)p->convertFrom0to1(n);
}

double vstHostValue(egb::EgbVstProcessor& proc, const std::string& id) {
  auto* p = vstParam(proc, id);
  return p ? (double)p->convertFrom0to1(p->getValue()) : std::nan("");
}

void vstSetField(egb::ParameterSnapshot& s, const std::string& id, double v) {
  egb::setParameterByIndex(s, (size_t)egb::accessorIndexForId(id.c_str()), v);
}

std::vector<egb::Event> vstEvents(const char* path) {
  std::vector<egb::Event> events; std::uint64_t seed; std::string err;
  egb::EventFile::parse(readFile(repo(path)), events, seed, err);
  return events;
}

using VstProcess = std::function<void(juce::AudioBuffer<float>&, juce::MidiBuffer&)>;

// Drives `process` over the event list in blocks of `block` samples; `hook(blockIndex)` runs before each block.
std::vector<std::vector<float>> vstRun(const VstProcess& process, const std::vector<egb::Event>& events, double fs, int block,
                                       int total, int channels, const std::function<void(int)>& hook = {}) {
  std::vector<std::vector<float>> out((size_t)channels, std::vector<float>((size_t)total));
  int pos = 0, bi = 0; size_t idx = 0;
  while (pos < total) {
    const int n = std::min(block, total - pos);
    if (hook) hook(bi);
    juce::MidiBuffer mb;
    while (idx < events.size() && events[idx].timeSeconds * fs < pos + n) {
      const auto& ev = events[idx];
      const int s = std::clamp((int)(ev.timeSeconds * fs) - pos, 0, n - 1);
      if (ev.type == egb::Event::Type::NoteOn) mb.addEvent(juce::MidiMessage::noteOn(ev.channel, ev.midiNote, (juce::uint8)ev.velocity), s);
      else if (ev.type == egb::Event::Type::NoteOff) mb.addEvent(juce::MidiMessage::noteOff(ev.channel, ev.midiNote), s);
      ++idx;
    }
    juce::AudioBuffer<float> buf(channels, n);
    buf.clear();
    process(buf, mb);
    for (int c = 0; c < channels; ++c) for (int i = 0; i < n; ++i) out[(size_t)c][(size_t)(pos + i)] = buf.getSample(c, i);
    pos += n; ++bi;
  }
  return out;
}

bool vstSame(const std::vector<float>& a, const std::vector<float>& b) { return a.size() == b.size() && a == b; }
bool vstFinite(const std::vector<float>& a, double limit = 1.0001) {
  for (float v : a) if (!std::isfinite(v) || std::abs(v) > limit) return false;
  return true;
}
double vstPeak(const std::vector<float>& a) { double p = 0; for (float v : a) p = std::max(p, (double)std::abs(v)); return p; }

std::vector<std::string> vstSplit(const char* csv) {
  std::vector<std::string> out; std::string cur;
  for (const char* c = csv ? csv : ""; ; ++c) {
    if (*c == ',' || *c == 0) { while (!cur.empty() && cur.front() == ' ') cur.erase(cur.begin()); out.push_back(cur); cur.clear(); if (!*c) break; }
    else cur.push_back(*c);
  }
  if (out.size() == 1 && out[0].empty()) out.clear();
  return out;
}

} // namespace

// T-056: one host parameter per descriptor, with the descriptor id, range, default, type and choice names.
int t056() {
  std::cout << "T-056 host parameters mirror the 42 descriptors (D-046)\n";
  egb::EgbVstProcessor proc;
  const auto& d = egb::ParameterSnapshot::descriptors();
  check(d.size() == 42, "42 descriptors");
  check((size_t)proc.getParameters().size() == d.size(), "one host parameter per descriptor");
  for (const auto& desc : d) {
    const std::string id = desc.id;
    auto* p = vstParam(proc, id);
    check(p != nullptr, "parameter present: " + id);
    if (!p) continue;
    const auto range = p->getNormalisableRange();
    const double lo = std::min(desc.minValue, desc.maxValue), hi = std::max(desc.minValue, desc.maxValue);
    check(std::abs(range.start - lo) <= 1e-6 * std::max(1.0, std::abs(lo)) && std::abs(range.end - hi) <= 1e-6 * std::max(1.0, std::abs(hi)), "range of " + id);
    const double def = (double)p->convertFrom0to1(p->getDefaultValue());
    check(std::abs(def - desc.defaultValue) <= 1e-4 * std::max(1.0, std::abs(desc.defaultValue)), "default of " + id);
    check(std::abs(vstHostValue(proc, id) - desc.defaultValue) <= 1e-4 * std::max(1.0, std::abs(desc.defaultValue)), "initial value of " + id);
    check(p->getName(64).isNotEmpty(), "display name of " + id);
    const bool discrete = desc.type != egb::ParamType::Float;
    check(p->isDiscrete() == discrete, "discreteness of " + id);
    check(p->isBoolean() == (desc.type == egb::ParamType::Bool), "boolean flag of " + id);
    if (desc.type == egb::ParamType::Choice) {
      const auto want = vstSplit(desc.choices);
      const auto got = p->getAllValueStrings();
      bool same = (size_t)got.size() == want.size();
      for (size_t i = 0; same && i < want.size(); ++i) same = got[(int)i].toStdString() == want[i];
      check(same, "choice names of " + id);
    }
  }
  return failures ? 1 : 0;
}

// T-057: default-parameter audio equals the headless render bit for bit, for several host block sizes and channel counts.
int t057() {
  std::cout << "T-057 processor output equals the headless render for any block size (D-046)\n";
  const double fs = 48000;
  const auto headless = renderFile("tests/fixtures/basic.events", egb::ParameterSnapshot{}, fs);
  check(headless.status == "ok", "headless render ok");
  const auto events = vstEvents("tests/fixtures/basic.events");
  const int total = (int)headless.monoPcm.size();
  for (int block : {512, 37, 4096}) {
    egb::EgbVstProcessor proc;
    proc.prepareToPlay(fs, block);
    const auto out = vstRun([&](auto& b, auto& m) { proc.processBlock(b, m); }, events, fs, block, total, 2);
    check(vstSame(out[0], headless.monoPcm), "channel 0 bit-identical to the headless render at block " + std::to_string(block));
    check(vstSame(out[0], out[1]), "channel 1 equals channel 0 at block " + std::to_string(block));
  }
  {
    egb::EgbVstProcessor proc;
    proc.prepareToPlay(fs, 512);
    const auto out = vstRun([&](auto& b, auto& m) { proc.processBlock(b, m); }, events, fs, 512, total, 1);
    check(vstSame(out[0], headless.monoPcm), "mono output bit-identical to the headless render");
  }
  return failures ? 1 : 0;
}

// T-058: host parameter changes reach the engine, before the first block and between blocks, exactly as setParameters would.
int t058() {
  std::cout << "T-058 host parameter changes reach the engine (D-046)\n";
  const double fs = 48000;
  const auto events = vstEvents("tests/fixtures/basic.events");
  const auto base = renderFile("tests/fixtures/basic.events", egb::ParameterSnapshot{}, fs);
  const int total = (int)base.monoPcm.size();
  {
    egb::EgbVstProcessor proc;
    egb::ParameterSnapshot ref;
    vstSetField(ref, "body_type", vstSetHost(proc, "body_type", 2));
    vstSetField(ref, "pluck_position", vstSetHost(proc, "pluck_position", 0.3));
    vstSetField(ref, "pickup_pot_kohm", vstSetHost(proc, "pickup_pot_kohm", 1));
    vstSetField(ref, "pickup_2_enabled", vstSetHost(proc, "pickup_2_enabled", 0));
    const auto want = renderFile("tests/fixtures/basic.events", ref, fs);
    proc.prepareToPlay(fs, 512);
    const auto out = vstRun([&](auto& b, auto& m) { proc.processBlock(b, m); }, events, fs, 512, total, 2);
    check(vstSame(out[0], want.monoPcm), "parameters set before the first block equal a render with the same snapshot");
    check(!vstSame(out[0], base.monoPcm), "the changed parameters change the audio");
  }
  {
    // Automation between blocks: change at block 40 on the processor and, identically, on the facade.
    egb::EgbVstProcessor proc;
    proc.prepareToPlay(fs, 512);
    egb::EgbAudioProcessor facade;
    facade.prepareToPlay(fs, 512);
    egb::ParameterSnapshot ref;
    bool changed = false;
    const auto hostHook = [&](int bi) {
      if (bi == 40) {
        vstSetField(ref, "neck_joint", vstSetHost(proc, "neck_joint", 2));
        vstSetField(ref, "master_gain_db", vstSetHost(proc, "master_gain_db", -12.0));
        changed = true;
      }
    };
    const auto viaHost = vstRun([&](auto& b, auto& m) { proc.processBlock(b, m); }, events, fs, 512, total, 2, hostHook);
    egb::ParameterSnapshot ref2;
    vstSetField(ref2, "neck_joint", 2); vstSetField(ref2, "master_gain_db", (double)(float)-12.0);
    const auto viaFacade = vstRun([&](auto& b, auto& m) { facade.processBlock(b, m); }, events, fs, 512, total, 2,
                                  [&](int bi) { if (bi == 40) { facade.engine.setParameters(ref2); facade.currentParams = ref2; } });
    check(changed, "automation hook ran");
    check(vstSame(viaHost[0], viaFacade[0]), "automation at block 40 equals the facade's setParameters at block 40");
    std::vector<float> head(viaHost[0].begin(), viaHost[0].begin() + 40 * 512);
    std::vector<float> headBase(base.monoPcm.begin(), base.monoPcm.begin() + 40 * 512);
    check(head == headBase, "audio before the automation equals the unautomated render");
  }
  return failures ? 1 : 0;
}

// T-059: state round trip, v1 migration, interchange with the facade, atomic rejection of bad state.
int t059() {
  std::cout << "T-059 state save and load through the host processor (D-046)\n";
  egb::EgbVstProcessor a;
  const std::vector<std::pair<std::string, double>> sets = {{"body_type", 1}, {"cable_capacitance_pf", 1234.5}, {"pickup_2_enabled", 0},
      {"string_gauge_3_in", 0.020}, {"tuning_offset_2_semitones", -2}, {"pickup_1_type", 2}, {"palm_mute", 0.4}, {"fingerboard_material", 2}};
  for (const auto& s : sets) vstSetHost(a, s.first, s.second);
  juce::MemoryBlock blob;
  a.getStateInformation(blob);
  check(blob.getSize() > 8 && blob.getSize() < 256 * 1024, "state blob has a plausible size");

  egb::EgbVstProcessor b;
  b.setStateInformation(blob.getData(), (int)blob.getSize());
  bool same = true;
  for (const auto& desc : egb::ParameterSnapshot::descriptors()) same = same && std::abs(vstHostValue(a, desc.id) - vstHostValue(b, desc.id)) <= 1e-6 * std::max(1.0, std::abs(vstHostValue(a, desc.id)));
  check(same, "all 42 parameters equal after a round trip");
  juce::MemoryBlock blob2;
  b.getStateInformation(blob2);
  check(blob2 == blob, "the state of the restored processor is byte-identical");

  // interchange with the facade (same wire format)
  egb::EgbAudioProcessor facade;
  facade.setStateInformation(blob.getData(), (int)blob.getSize());
  check(std::abs(facade.currentParams.cableCapacitancePf - 1234.5) < 1e-9 && facade.currentParams.bodyType == 1, "the facade reads the processor's state");
  facade.currentParams.masterGainDb = -9.0;
  juce::MemoryBlock fb;
  facade.getStateInformation(fb);
  egb::EgbVstProcessor c;
  c.setStateInformation(fb.getData(), (int)fb.getSize());
  check(std::abs(vstHostValue(c, "master_gain_db") + 9.0) < 1e-6 && std::abs(vstHostValue(c, "cable_capacitance_pf") - 1234.5) < 1e-3, "the processor reads the facade's state");

  // schema version 1 (35 ids): new parameters take their defaults
  {
    std::unique_ptr<juce::XmlElement> xml(egb::EgbAudioProcessor::getXmlFromBinary(fb.getData(), (int)fb.getSize()));
    check(xml != nullptr, "facade state parses");
    if (xml) {
      xml->setAttribute("schemaVersion", 1);
      for (const char* id : {"pickup_pot_kohm", "cable_capacitance_pf", "amp_input_impedance_mohm", "neck_joint", "body_type", "fingerboard_material", "pluck_position"})
        xml->removeAttribute(id);
      juce::MemoryBlock v1;
      egb::EgbAudioProcessor::copyXmlToBinary(*xml, v1);
      egb::EgbVstProcessor d;
      vstSetHost(d, "body_type", 2);
      d.setStateInformation(v1.getData(), (int)v1.getSize());
      check(std::abs(vstHostValue(d, "master_gain_db") + 9.0) < 1e-6, "schema 1: stored v1 parameter restored");
      check(vstHostValue(d, "body_type") == 0.0 && std::abs(vstHostValue(d, "cable_capacitance_pf") - 600.0) < 1e-3 && std::abs(vstHostValue(d, "pluck_position") - 0.18) < 1e-6,
            "schema 1: parameters new in v2 take their defaults");
    }
  }

  // rejected states leave every parameter unchanged
  {
    egb::EgbVstProcessor e;
    vstSetHost(e, "body_type", 1); vstSetHost(e, "palm_mute", 0.25);
    const double before = vstHostValue(e, "palm_mute");
    std::vector<char> junk(100, (char)0xff);
    e.setStateInformation(junk.data(), (int)junk.size());
    e.setStateInformation(blob.getData(), 5);
    e.setStateInformation(nullptr, 0);
    std::vector<char> big(300 * 1024, 'x');
    e.setStateInformation(big.data(), (int)big.size());
    std::unique_ptr<juce::XmlElement> xml(egb::EgbAudioProcessor::getXmlFromBinary(blob.getData(), (int)blob.getSize()));
    if (xml) {
      xml->setAttribute("not_a_parameter", 1);
      juce::MemoryBlock unknown; egb::EgbAudioProcessor::copyXmlToBinary(*xml, unknown);
      e.setStateInformation(unknown.getData(), (int)unknown.getSize());
    }
    check(vstHostValue(e, "body_type") == 1.0 && vstHostValue(e, "palm_mute") == before, "corrupt, truncated, oversized and unknown-id states are rejected without changing parameters");
  }

  // the restored processor sounds like the saved one
  {
    const double fs = 48000;
    const auto events = vstEvents("tests/fixtures/basic.events");
    const int total = 48000;
    a.prepareToPlay(fs, 512); b.prepareToPlay(fs, 512);
    const auto oa = vstRun([&](auto& x, auto& m) { a.processBlock(x, m); }, events, fs, 512, total, 2);
    const auto ob = vstRun([&](auto& x, auto& m) { b.processBlock(x, m); }, events, fs, 512, total, 2);
    check(vstSame(oa[0], ob[0]), "restored processor renders the same audio as the saved one");
  }
  return failures ? 1 : 0;
}

// T-060: host contract, robustness to unusual host settings and to every parameter combination.
int t060() {
  std::cout << "T-060 host contract and robustness of the processor (D-046)\n";
  egb::EgbVstProcessor proc;
  check(proc.getName() == "Electric Guitar Builder", "plug-in name");
  check(proc.acceptsMidi() && !proc.producesMidi() && !proc.isMidiEffect(), "instrument: accepts MIDI, produces none, not a MIDI effect");
  check(proc.getTailLengthSeconds() >= 1.0, "tail length covers the release");
  check(proc.getTotalNumInputChannels() == 0 && proc.getTotalNumOutputChannels() == 2, "no input, stereo output by default");
  check(proc.getNumPrograms() >= 1 && proc.getCurrentProgram() == 0, "at least one program");
  {
    juce::AudioProcessor::BusesLayout l;
    l.outputBuses.add(juce::AudioChannelSet::stereo());
    check(proc.isBusesLayoutSupported(l), "stereo output supported");
    l.outputBuses.set(0, juce::AudioChannelSet::mono());
    check(proc.isBusesLayoutSupported(l), "mono output supported");
    l.outputBuses.set(0, juce::AudioChannelSet::create5point1());
    check(!proc.isBusesLayoutSupported(l), "5.1 output rejected");
    juce::AudioProcessor::BusesLayout withInput;
    withInput.inputBuses.add(juce::AudioChannelSet::stereo()); withInput.outputBuses.add(juce::AudioChannelSet::stereo());
    check(!proc.isBusesLayoutSupported(withInput), "an input bus is rejected");
  }
  const std::string noteText = "0.000000 note_on 52 100 1\n0.5 note_off 52 0 1\n";
  const auto noteEvents = [&] {
    std::vector<egb::Event> e; std::uint64_t seed; std::string err;
    egb::EventFile::parse(noteText, e, seed, err); return e;
  }();
  for (double fs : {44100.0, 48000.0, 96000.0, 192000.0}) {
    for (int block : {1, 64, 2048, 8192, 16384}) {
      egb::EgbVstProcessor p;
      bool ok = true;
      try {
        p.prepareToPlay(fs, block);
        const int total = std::min(block * 3, 20000);
        const auto out = vstRun([&](auto& b, auto& m) { p.processBlock(b, m); }, noteEvents, fs, block, total, 2);
        ok = vstFinite(out[0]) && vstFinite(out[1]) && (block < 64 || vstPeak(out[0]) > 0.0);
      } catch (...) { ok = false; }
      check(ok, "finite output at " + std::to_string((int)fs) + " Hz, block " + std::to_string(block));
    }
  }
  {
    egb::EgbVstProcessor p;
    bool threw = false;
    std::vector<std::vector<float>> out;
    try {
      p.prepareToPlay(1000.0, 512);
      out = vstRun([&](auto& b, auto& m) { p.processBlock(b, m); }, noteEvents, 1000.0, 512, 1024, 2);
    } catch (...) { threw = true; }
    check(!threw, "an unsupported sample rate does not throw into the host");
    check(!out.empty() && vstPeak(out[0]) == 0.0, "an unsupported sample rate gives silence");
    p.prepareToPlay(48000.0, 512);
    const auto again = vstRun([&](auto& b, auto& m) { p.processBlock(b, m); }, noteEvents, 48000.0, 512, 4096, 2);
    check(vstPeak(again[0]) > 0.0, "a later valid prepareToPlay recovers");
  }
  {
    egb::EgbVstProcessor p;
    p.prepareToPlay(48000.0, 512);
    juce::MidiBuffer m;
    juce::AudioBuffer<float> empty(2, 0);
    p.processBlock(empty, m);
    juce::AudioBuffer<float> noChannels(0, 64);
    p.processBlock(noChannels, m);
    check(true, "empty and channel-less buffers are accepted");
  }
  {
    // every parameter at its minimum, at its maximum, and 24 seeded random combinations
    std::mt19937 rng(20261204);
    std::uniform_real_distribution<float> u(0.0f, 1.0f);
    const auto& d = egb::ParameterSnapshot::descriptors();
    for (int trial = 0; trial < 26; ++trial) {
      egb::EgbVstProcessor p;
      p.prepareToPlay(48000.0, 256);
      for (const auto& desc : d) {
        auto* q = vstParam(p, desc.id);
        q->setValueNotifyingHost(trial == 0 ? 0.0f : trial == 1 ? 1.0f : u(rng));
      }
      bool ok = true;
      try {
        const auto out = vstRun([&](auto& b, auto& mm) { p.processBlock(b, mm); }, noteEvents, 48000.0, 256, 2048, 2);
        ok = vstFinite(out[0]);
      } catch (...) { ok = false; }
      check(ok, "finite output and no exception for parameter combination " + std::to_string(trial));
    }
  }
  return failures ? 1 : 0;
}

// T-061: the plug-in build project, its entry point and the CI jobs that build, validate and upload the VST3.
int t061() {
  std::cout << "T-061 VST3 plug-in project and CI jobs exist (D-046)\n";
  bool ok;
  const auto cmake = readFile(repo("plugin/CMakeLists.txt"), &ok);
  check(ok, "plugin/CMakeLists.txt exists");
  if (ok) {
    check(cmake.find("juce_add_plugin(") != std::string::npos, "juce_add_plugin target");
    check(cmake.find("FORMATS VST3") != std::string::npos, "VST3 format");
    check(cmake.find("IS_SYNTH TRUE") != std::string::npos && cmake.find("NEEDS_MIDI_INPUT TRUE") != std::string::npos, "instrument with MIDI input");
    check(cmake.find("EGB_WITH_EDITOR=1") != std::string::npos, "editor enabled in the plug-in build");
    check(cmake.find("vst_processor.cpp") != std::string::npos && cmake.find("engine.cpp") != std::string::npos, "the shared engine and the wrapper are compiled in");
    check(cmake.find("-ffp-contract=off") != std::string::npos || cmake.find("clang:-ffp-contract=off") != std::string::npos, "same floating-point contraction setting as the engine build");
  }
  const auto entry = readFile(repo("plugin/plugin_entry.cpp"), &ok);
  check(ok && entry.find("createPluginFilter") != std::string::npos && entry.find("EgbVstProcessor") != std::string::npos, "plug-in entry point creates the processor");
  readFile(repo("cmake/Desktop.cmake"), &ok);
  check(!ok, "the orphaned cmake/Desktop.cmake is gone");
  const auto yml = readFile(repo(".github/workflows/ci.yml"), &ok);
  check(ok, "ci.yml exists");
  for (const char* job : {"vst3-linux-x64:", "vst3-windows-x64:", "vst3-macos-arm64:"})
    check(yml.find(job) != std::string::npos, std::string(job) + " job present");
  size_t configures = 0, pos = 0;
  while ((pos = yml.find("-S plugin", pos)) != std::string::npos) { ++configures; pos += 9; }
  check(configures >= 3, "each VST3 job configures the plugin project");
  check(yml.find("pluginval") != std::string::npos && yml.find("--strictness-level") != std::string::npos, "pluginval runs on the built plug-in");
  check(yml.find(".vst3") != std::string::npos, "the .vst3 is uploaded");
  check(yml.find("|| true") == std::string::npos && yml.find("continue-on-error: true") == std::string::npos, "no failure-swallowing idiom");
  return failures ? 1 : 0;
}
