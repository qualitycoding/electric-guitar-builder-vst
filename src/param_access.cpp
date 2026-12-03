#include "param_access.h"
#include <cmath>
#include <cstring>
#include <vector>

namespace egb {
namespace {
struct Accessor {
  const char* id;
  double (*get)(const ParameterSnapshot&);
  void (*set)(ParameterSnapshot&, double);
};
#define EGB_D(id, field) {id, [](const ParameterSnapshot& p) { return (double)p.field; }, [](ParameterSnapshot& p, double v) { p.field = v; }}
#define EGB_I(id, field) {id, [](const ParameterSnapshot& p) { return (double)p.field; }, [](ParameterSnapshot& p, double v) { p.field = (int)std::lround(v); }}
#define EGB_B(id, field) {id, [](const ParameterSnapshot& p) { return p.field ? 1.0 : 0.0; }, [](ParameterSnapshot& p, double v) { p.field = v >= 0.5; }}
const std::vector<Accessor>& accessors() {
  static const std::vector<Accessor> a = {
    EGB_D("scale_length_mm", scaleLengthMm), EGB_D("fret_crown_height_mm", fretCrownHeightMm), EGB_D("fret_crown_width_mm", fretCrownWidthMm),
    EGB_I("neck_material", neckMaterial), EGB_I("body_material", bodyMaterial), EGB_I("string_material", stringMaterial),
    EGB_D("string_gauge_1_in", stringGaugeIn[0]), EGB_D("string_gauge_2_in", stringGaugeIn[1]), EGB_D("string_gauge_3_in", stringGaugeIn[2]),
    EGB_D("string_gauge_4_in", stringGaugeIn[3]), EGB_D("string_gauge_5_in", stringGaugeIn[4]), EGB_D("string_gauge_6_in", stringGaugeIn[5]),
    EGB_I("tuning_offset_1_semitones", tuningOffsetSemitones[0]), EGB_I("tuning_offset_2_semitones", tuningOffsetSemitones[1]),
    EGB_I("tuning_offset_3_semitones", tuningOffsetSemitones[2]), EGB_I("tuning_offset_4_semitones", tuningOffsetSemitones[3]),
    EGB_I("tuning_offset_5_semitones", tuningOffsetSemitones[4]), EGB_I("tuning_offset_6_semitones", tuningOffsetSemitones[5]),
    EGB_I("pickup_1_type", pickupType[0]), EGB_I("pickup_2_type", pickupType[1]), EGB_I("pickup_3_type", pickupType[2]),
    EGB_D("pickup_1_from_bridge_mm", pickupFromBridgeMm[0]), EGB_D("pickup_2_from_bridge_mm", pickupFromBridgeMm[1]), EGB_D("pickup_3_from_bridge_mm", pickupFromBridgeMm[2]),
    EGB_B("pickup_1_enabled", pickupEnabled[0]), EGB_B("pickup_2_enabled", pickupEnabled[1]), EGB_B("pickup_3_enabled", pickupEnabled[2]),
    EGB_B("pickup_1_phase_inverted", pickupPhaseInverted[0]), EGB_B("pickup_2_phase_inverted", pickupPhaseInverted[1]), EGB_B("pickup_3_phase_inverted", pickupPhaseInverted[2]),
    EGB_I("pickup_combination", pickupCombination), EGB_D("pick_angle_deg", pickAngleDeg), EGB_D("pick_depth_mm", pickDepthMm),
    EGB_D("palm_mute", palmMute), EGB_D("master_gain_db", masterGainDb),
    EGB_I("pickup_pot_kohm", pickupPotIndex), EGB_D("cable_capacitance_pf", cableCapacitancePf), EGB_D("amp_input_impedance_mohm", ampInputImpedanceMohm),
    EGB_I("neck_joint", neckJoint), EGB_I("body_type", bodyType), EGB_I("fingerboard_material", fingerboardMaterial), EGB_D("pluck_position", pluckPosition)};
  return a;
}
} // namespace

double getParameterByIndex(const ParameterSnapshot& p, std::size_t index) { return accessors()[index].get(p); }
void setParameterByIndex(ParameterSnapshot& p, std::size_t index, double value) { accessors()[index].set(p, value); }

int accessorIndexForId(const char* id) {
  const auto& a = accessors();
  for (std::size_t i = 0; i < a.size(); ++i) if (std::strcmp(a[i].id, id) == 0) return (int)i;
  return -1;
}

} // namespace egb
