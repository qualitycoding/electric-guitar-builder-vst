# GATE G-003: lessons and knowledge push (S-KNOW)

Raised 2026-12-03 by S-KNOW after S-RETRO (`RETROSPECTIVE.md`). Nothing has been pushed. The stores are written only after your answer (protocol 3.7.2).

## Proposed targets (A-021)
- Lessons: `qualitycoding/lessons` (layout: `lessons/<primary-tag>/L-*.md`, generated `lessons/INDEX.md`).
- Knowledge: `qualitycoding/knowledge` (layout: `knowledge/<subject>/K-*.md`, generated `knowledge/INDEX.md`).

## Source register
`K-20261119T120000Z-source-register-guitar-physics`: **29 sources**, **3 with no stated licence**, **7 with an unknown licence** (the plan's G-003 text said 19, 3 and 3; the register grew to 28 after R7 and to 29 at S-RETRO with the Zenodo record, whose licence was read from the Zenodo API).

## Lessons to push (24)

| ID | Title | Tags |
|---|---|---|
| L-20261104T014500Z-credentials-in-command-lines | User-supplied GitHub token was interpolated into a Git credential helper command | [applies:all, tech:github-actions, phase:intake, kind:security] |
| L-20261104T014600Z-spike-caught-filter-and-bandwidth-defects | Planning spikes caught a short-input filter failure and an under-bandwidth synthesis architecture | [domain:audio, phase:research, kind:verification-gap] |
| L-20261104T100000Z-reproduce-latent-parsers-standalone | A check that failed for reasons that did not add up hid a latent WAV parser bug until it was reproduced standalone | [tech:cpp, domain:audio, phase:implementation, kind:tooling] |
| L-20261104T101500Z-detached-jobs-survive-tool-timeouts | Long runs launched in the foreground were killed by tool timeouts and container recycling left truncated artefacts | [tech:shell, phase:implementation, kind:environment] |
| L-20261111T151000Z-fresh-clone-has-no-commit-identity | A fresh clone in a new container had no git identity, so the first checkpoint commit failed | [tech:git, phase:planning, kind:environment] |
| L-20261113T210500Z-comb-check-measured-standing-wave-ratio | Oracle self-checks used the wrong quantity (standing-wave ratio for a comb notch) and a too-tight Q bound | [domain:audio, tech:python, phase:research, kind:verification-gap] |
| L-20261119T130000Z-test-validity-asserted-before-prediction | A decision stated that a frozen test stays valid before its outcome was predicted under the new physics | [domain:audio, tech:cpp, phase:specification, kind:verification-gap] |
| L-20261119T130100Z-test-written-against-guessed-processor-api | A frozen state test was first written against a guessed processor API | [tech:cpp, tech:juce, phase:specification, kind:wrong-assumption] |
| L-20261119T150000Z-review-agents-assumed-available | Intake assumed fresh-context review agents would be available; they were rate-limited when the cold read started | [applies:all, phase:planning, kind:wrong-assumption] |
| L-20261119T160200Z-absence-of-evidence-without-targeted-search | A claim of 'no measured support' was recorded from one monograph's survey without a targeted search | [applies:all, domain:audio, phase:research, kind:verification-gap] |
| L-20261120T090000Z-oracle-premise-not-run-on-the-tests-actual-input | An oracle prediction assumed which string the engine would use instead of running the test's actual events through the engine's allocation rule | [domain:audio, tech:cpp, phase:specification, kind:verification-gap] |
| L-20261120T120000Z-v1-test-encoded-an-impossible-direction | A frozen threshold calibrated on an artefact asserted a physically impossible direction and passed for years of runs | [domain:audio, tech:cpp, phase:specification, kind:verification-gap] |
| L-20261120T150000Z-bilinear-prewarp-unguarded-near-nyquist | A bilinear transform prewarped at the analog resonance turned unstable once the resonance passed Nyquist, and no test sampled that regime | [domain:audio, tech:cpp, phase:implementation, kind:implementer-mistake] |
| L-20261203T101000Z-blind-pair-reference-sample-rate-mislabelled | The blind-pair builder wrote 48 kHz reference samples into 44.1 kHz files, so every reference played 1.47 semitones sharp and 8.8% fast | [domain:audio, tech:cpp, phase:implementation, kind:verification-gap] |
| L-20261203T101100Z-blind-pair-clip-cut-at-midi-time-not-onset | Blind-pair reference clips were cut at the MIDI note time, about 25 ms after the real onset, so the pick attack was missing in 8 of 12 clips | [domain:audio, tech:cpp, phase:implementation, kind:verification-gap] |
| L-20261203T101200Z-reference-sets-differ-in-recording-configuration | The two halves of a reference dataset were assumed to share one recording configuration; the held-out half was 11-20 dB darker above 2 kHz | [domain:audio, phase:implementation, kind:wrong-assumption] |
| L-20261203T101300Z-coarse-onset-metrics-hid-the-heard-cue | Onset metrics on a 100 Hz envelope (10-90% rise, peak time) matched the recordings while the listener still heard the attack; only a 1 ms profile showed the missing pick-contact precursor | [domain:audio, phase:implementation, kind:verification-gap] |
| L-20261203T101400Z-level-estimate-ignored-a-downstream-stage | A level estimate for the precursor ignored the pickup electrical stage and was 12 dB too loud in the default configuration | [domain:audio, tech:cpp, phase:implementation, kind:wrong-assumption] |
| L-20261203T101500Z-review-steps-run-by-the-implementing-session | Code review and adversarial review were run by the same session that implemented the code, against the plan's fresh-context rule | [phase:verification, kind:process] |
| L-20261203T101600Z-worktree-removal-followed-a-symlink | A convenience symlink in a temporary worktree was committed by 'git add -A' and removing the worktree deleted the real directory it pointed to | [tech:git, phase:implementation, kind:tooling] |
| L-20261203T101700Z-ci-run-must-be-matched-to-the-head-sha | CI status was read from the newest listed run, which was the previous commit's, because runs for new pushes register late | [tech:github-actions, phase:verification, kind:tooling] |
| L-20261203T101800Z-extension-granted-without-a-number | The owner extended the listening gate without giving a number of rounds and the implementer assumed two | [phase:implementation, kind:process] |
| L-20261203T101900Z-popen-breaks-the-windows-build | A demo tool used popen() and failed to compile on the Windows runner | [tech:cpp, tech:github-actions, phase:implementation, kind:tooling] |
| L-20261203T102000Z-frozen-tests-constrain-listening-iterations | Frozen spectral tests made the mechanisms that the listening rounds needed expensive or impossible, and the plan had not mapped them | [phase:planning, kind:protocol] |

## Knowledge items to push (34)

| ID | Statement (first 140 characters) | Tags |
|---|---|---|
| K-20261104T020000Z-guitar-techs-reference-separation | For synthesis validation against Guitar-TECHS v1 (Zenodo 14963133, CC BY 4.0), reserve P2 from fitting, use P1 for calibration and preserve ... | [subject:guitar-techs-dataset, domain:audio, phase:planning] |
| K-20261104T020100Z-modal-guitar-spike | A dual-polarisation modal/contact electric-guitar spike needs sufficient modal bandwidth and count and causal handling of short filtered inp... | [subject:modal-guitar-synthesis, domain:audio, phase:research] |
| K-20261104T102000Z-guitar-techs-p2-velocity-profile | The Guitar-TECHS P2 midi_allsinglenotes.mid has 137 note-ons and only six at velocity >= 100 (124, 115, 104, 103, 102, 101) while P1 has 138... | [subject:guitar-techs-dataset, domain:audio, phase:implementation] |
| K-20261119T110000Z-c-010-electric-guitar-pickup | A magnetic pickup's induced voltage follows string velocity, not displacement (for small excursions). | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110001Z-c-011-electric-guitar-pickup | Pickup plus load forms a second-order low-pass: L in series with R, shunted by coil capacitance and the load R//C; resonance 2-5 kHz, -12 dB... | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110002Z-c-012-electric-guitar-pickup | The pickup load is the volume and tone pots (fully open) in parallel with the amplifier input (about 1 MOhm, about 150 pF); cable about 100 ... | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110003Z-c-013-electric-guitar-pickup | The research document's aperture table (first null f0 L / w) is wrong by a factor of two; the first null of a rectangular width W is 2 L f_o... | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110004Z-c-014-electric-guitar-pickup | The research document's humbucker notch table (1405 Hz) is wrong by a factor of two and its printed S_hb formula divides by L twice; the not... | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110005Z-c-015-electric-guitar-pickup | The research document's load R_pot//R_amp (one pot) omits the tone pot; rejected in favour of C-012. | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110006Z-c-016-electric-guitar-pickup | Measured inductances: Strat-type single coils about 1.8-2.5 H, PAF humbuckers about 2.8-4.5 H, P-90s about 4.9-6.8 H; a 1970s Strat pickup 2... | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110007Z-c-017-electric-guitar-pickup | With the chosen coil values (2.2 H/6 kOhm/110 pF; 6.0 H/8 kOhm/130 pF; 4.2 H/8 kOhm/150 pF) and typical loads, loaded resonances fall at 3.6... | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110008Z-c-018-electric-guitar-pickup | Eddy currents lower the resonance peak, strongly on some humbuckers; a two-element model overstates humbucker Q. | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110009Z-c-019-electric-guitar-pickup | A humbucker samples the string at two poles 18-19 mm apart with coil sensitivities 2-3 dB apart, giving a comb whose deepest point is where ... | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110010Z-c-020-electric-guitar-pickup | Point-pickup response is sin(pi x_p f / (L f_open)) with x_p from the bridge; a finite window multiplies it by a sinc-like aperture term. | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110011Z-c-021-electric-guitar-pickup | For single-coil pickups the magnetic window has little influence within the ~5 kHz electrical band; the chosen 8 mm width costs 2.1 dB at 5 ... | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110012Z-c-033-electric-guitar-pickup | The research document's single-coil example reproduces under its own assumptions (3704 Hz, Q 2.51). | [subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110013Z-c-023-electric-guitar-structure | Energy lost per reflection at a bearing is about 4 W G (W string wave impedance, G conductance); with G = 0.001 s/kg an E2 string loses abou... | [subject:electric-guitar-structure, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110014Z-c-024-electric-guitar-structure | Guitar necks show bending modes near 200 Hz and 450 Hz (Les Paul 208/445 Hz; nodes at bridge and fret 10, and at bridge, frets 12 and 2); a ... | [subject:electric-guitar-structure, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110015Z-c-025-electric-guitar-structure | Measured bearing conductance stays mostly below 0.01 s/kg. | [subject:electric-guitar-structure, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110016Z-c-026-electric-guitar-structure | Below about 1 kHz neck resonances very selectively set string damping; above, bridge and string processes dominate and solid-body wood has p... | [subject:electric-guitar-structure, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110017Z-c-027-electric-guitar-structure | The research document's wood-specific neck modes (maple 245/480 Hz, mahogany 195/390 Hz) are not supported: measured modes vary by specimen ... | [subject:electric-guitar-structure, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110018Z-c-028-electric-guitar-structure | No measured support exists for a neck-joint effect on sustain or attack; one cited measurement found equal decay times for glued and bolt-on... | [subject:electric-guitar-structure, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110019Z-c-029-electric-guitar-structure | No measured support exists for fingerboard-material effects on electric-guitar sound; published statements contradict one another. | [subject:electric-guitar-structure, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110020Z-c-030-electric-guitar-structure | A solid-body bridge conductance of about 1e-4 s/kg has practically no effect on sustain; free-top semi-acoustic and hollow guitars have brid... | [subject:electric-guitar-structure, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T110021Z-c-022-plucked-string-excitation | Ideal pluck mode amplitude is 2h sin(m pi R)/(m^2 pi^2 R (1-R)), R the pluck point's fraction of the string. | [subject:plucked-string-excitation, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T120000Z-source-register-guitar-physics | Source register for the electric-guitar physics amendment (run 20261111T150746Z-guitar-physics-research): 29 external sources checked, 16 us... | [subject:electric-guitar-pickup, subject:electric-guitar-structure, domain:audio, phase:research, kind:source-register] |
| K-20261119T150100Z-subagent-review-capacity-rate-limited | In a long Claude Code cloud session, spawned subagents share the session's usage limit; when it is reached they terminate immediately with a... | [subject:claude-code-subagents, tech:claude-code, phase:planning] |
| K-20261119T160000Z-c-034-neck-joint-evidence | Neck-joint construction has measured but inconsistent effects on electric-guitar sustain: a single guitar converted neck-through -> bolt-on ... | [subject:electric-guitar-structure, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261119T160100Z-c-035-decay-from-neck-conductance | Solid-body electric-guitar decay times are predicted accurately from the string's intrinsic damping and the out-of-plane driving-point condu... | [subject:electric-guitar-structure, subject:electric-guitar-pickup, domain:audio, domain:musical-acoustics, phase:research] |
| K-20261203T100000Z-real-pluck-onset-has-a-pick-contact-precursor | In Guitar-TECHS direct-input notes the sound begins with a noise-like pick-contact lead-in at about -30 dB re the steady level for roughly 7... | [subject:electric-guitar-pluck-onset, domain:audio, phase:implementation] |
| K-20261203T100100Z-real-onset-precedes-midi-time-in-p2 | In the Guitar-TECHS P2 single-note set the audio onset found by scripts/analyse_reference.py precedes the MIDI note time by 23.5 to 27.6 ms ... | [subject:guitar-techs-dataset, domain:audio, phase:implementation] |
| K-20261203T100200Z-guitar-techs-p2-darker-than-p1 | At matched pitch the Guitar-TECHS P2 direct-input notes carry 11-20 dB less energy above 2 kHz than P1 (median share of energy above 2 kHz i... | [subject:guitar-techs-dataset, domain:audio, phase:implementation] |
| K-20261203T100300Z-real-string-partials-modulate-in-level | In P2 direct-input notes the level of harmonics 2 and 3 varies by about 0.6 dB (residual standard deviation after a quadratic detrend, 100 m... | [subject:electric-guitar-partial-modulation, domain:audio, phase:implementation] |
| K-20261203T100400Z-g-listen-2-rounds-and-mechanisms | Blind-listening results of G-LISTEN-2 on the amended engine: round 1 12/12, round 2 12/12, round 3 11/12, round 4 11/12, round 5 7/12 correc... | [subject:g-listen-2-results, domain:audio, phase:verification] |

## Checks
- Appendix C schema check over `lessons/` and `knowledge/`: exits 0 (all entries valid).
- No credential patterns in any entry (the schema check includes the secret scan).

## Your response
`push-to-proposed` (lessons to `qualitycoding/lessons`, knowledge to `qualitycoding/knowledge`); `push-to: <lesson-target> [knowledge-target]`; or `do-not-push` (the entries stay on this branch). If a push cannot complete, a `git bundle` of the affected store is written and its path reported.
