# FROZEN — DO NOT MODIFY (amendment 03, plan/DECISIONS.md D-020..D-030)
"""Amendment 03 contract tests T-040..T-052 (T-053 added by D-042, T-054 by D-044, T-055 by D-045, T-056..T-061 by D-046). Case logic: tests/physics/physics_cases.cpp
(frozen with this file). Expected values: research/spikes/physics_expected.json from
research/spikes/physics_oracle.py."""
import os, subprocess, unittest
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
BIN = Path(os.environ.get('EGB_CONTRACT_BIN', ROOT / 'build/egb_contract'))


class Physics(unittest.TestCase):
    maxDiff = None

    def run_case(self, case):
        self.assertTrue(BIN.is_file(), f'contract binary missing: {BIN}')
        p = subprocess.run([str(BIN), case], cwd=ROOT, text=True, capture_output=True, timeout=180)
        self.assertEqual(p.returncode, 0, f'{case} failed: {p.stdout}{p.stderr}')

    def test_040(self):
        """T-040 — Unit: D-025/C-011/C-012 analogue RLC coefficients and load model vs oracle, 1e-12 relative."""
        self.run_case("T-040")

    def test_041(self):
        """T-041 — Unit: D-025 prewarped digital biquad coefficients vs oracle at 44.1/48/88.2/96 kHz, 1e-10; stability."""
        self.run_case("T-041")

    def test_042(self):
        """T-042 — Unit: D-021/C-019/C-020 position, aperture and humbucker two-pole sampling vs oracle, 1e-12."""
        self.run_case("T-042")

    def test_043(self):
        """T-043 — Unit: D-027/C-022 pluck amplitude law vs oracle, 1e-12; node at R = 1/5; D-026 velocity gain."""
        self.run_case("T-043")

    def test_044(self):
        """T-044 — Unit: D-022/D-023/D-028/C-023 neck and bridge conductance and structural decay vs oracle, 1e-12; dead spot."""
        self.run_case("T-044")

    def test_045(self):
        """T-045 — Integration: D-025 rendered spectrum follows cable, pot and amplifier load (>= half the predicted dB change)."""
        self.run_case("T-045")

    def test_046(self):
        """T-046 — Integration: D-026/D-027 engine mode table composition (1e-9) and audible pluck node (>= 12 dB)."""
        self.run_case("T-046")

    def test_047(self):
        """T-047 — Unit: measurement helpers on synthetic signals (decay within 2 %, band level within 1.5 dB)."""
        self.run_case("T-047")

    def test_048(self):
        """T-048 — Integration: D-028 hollow body adds >= half the predicted fundamental decay versus solid."""
        self.run_case("T-048")

    def test_049(self):
        """T-049 — Unit: D-029 parameter contract v2, 42 descriptors (supersedes T-001 per D-030)."""
        self.run_case("T-049")

    def test_050(self):
        """T-050 — Unit: D-029 state schemaVersion 2 round trip and v1 migration (supersedes T-011 per D-030)."""
        self.run_case("T-050")

    def test_051(self):
        """T-051 — Guard: worst-case electrical and structural load stays finite and <= 1 after the safety stage."""
        self.run_case("T-051")

    def test_052(self):
        """T-052 — Integration: D-039 MIDI channels 1-6 select a string only when the fret is 0..24; otherwise first-fit allocation."""
        self.run_case("T-052")

    def test_053(self):
        """T-053 — Integration: D-042 upper partials beat inside a one-second note (median residual level modulation of harmonics 2 and 3 between 0.3 and 2.5 dB) while the fundamental stays steady (<= 0.15 dB)."""
        self.run_case("T-053")

    def test_054(self):
        """T-054 — Integration: D-044 the 10-90% rise of the 100 Hz envelope of the first 0.3 s of default-parameter notes (MIDI 45, 52, 59 at velocity 100) has a median between 4.0 and 8.5 ms (recordings: 6.3 ms)."""
        self.run_case("T-054")

    def test_055(self):
        """T-055 — Integration: D-045 a low pick-contact precursor (median -36..-24 dB re the steady level in 1-6 ms) precedes the string release, whose body has arrived by 14 ms."""
        self.run_case("T-055")

    def test_056(self):
        """T-056 — Unit: D-046 the VST3 processor exposes one host parameter per descriptor (42) with the descriptor id, range, default, type and choice names."""
        self.run_case("T-056")

    def test_057(self):
        """T-057 — Integration: D-046 the VST3 processor's default-parameter output is bit-identical to the headless render at block sizes 512, 37 and 4096, in stereo and mono."""
        self.run_case("T-057")

    def test_058(self):
        """T-058 — Integration: D-046 host parameter changes, before the first block and between blocks, reach the engine exactly as ParameterSnapshot changes through setParameters."""
        self.run_case("T-058")

    def test_059(self):
        """T-059 — Integration: D-046 state round trip through the VST3 processor, schema-1 migration, interchange with the facade, atomic rejection of corrupt, truncated, oversized and unknown-id state."""
        self.run_case("T-059")

    def test_060(self):
        """T-060 — Integration: D-046 host contract (instrument flags, bus layouts, tail), unusual sample rates and block sizes, an unsupported rate without an exception, and 26 parameter combinations."""
        self.run_case("T-060")

    def test_061(self):
        """T-061 — Integration: D-046 plugin/CMakeLists.txt (juce_add_plugin VST3 instrument), the entry point, no orphaned Desktop.cmake, and the three vst3 CI jobs with pluginval and an uploaded .vst3."""
        self.run_case("T-061")


if __name__ == '__main__':
    unittest.main()
