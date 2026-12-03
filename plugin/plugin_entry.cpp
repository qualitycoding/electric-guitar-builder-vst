// VST3 entry point (D-046): the host creates the processor through this function.
#include "egb/VstProcessor.h"

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new egb::EgbVstProcessor(); }
