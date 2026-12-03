#pragma once
// Read and write a ParameterSnapshot field by descriptor index (the order of ParameterSnapshot::descriptors()).
// Used by the VST3 wrapper (D-046). Values are doubles; Choice, Int and Bool fields are rounded to integers.
#include "egb/Engine.h"
#include <cstddef>

namespace egb {
double getParameterByIndex(const ParameterSnapshot& p, std::size_t index);
void setParameterByIndex(ParameterSnapshot& p, std::size_t index, double value);
// Accessor index for a descriptor id, or -1. Indices follow the accessor table, not necessarily the descriptor order.
int accessorIndexForId(const char* id);
} // namespace egb
