# Retrospective: amendment 03, electric-guitar-builder-vst (run 20261111T150746Z-guitar-physics-research)

Written at S-RETRO on 2026-12-03 from the records only (`EXECUTION_LOG.md`, `DEVIATIONS.md`, gate records, commits, CI history, lessons, knowledge). It was written by the session that implemented the work, not by a fresh-context agent. Work is **not on the default branch**: it is on `ccr-8c6ea14a-9nm7iz` (pushes were restricted to that branch) and the plan has no `S-INTEGRATE` step (finding 2.3).

## Implementation results
- **Code review (S-REVIEW, `reviews/CODE_REVIEW_A03.md`):** Critical 0, High 1 (fixed in `5c63014`, lesson L-20261203T101500Z family and L-20261120T150000Z-bilinear-prewarp-unguarded-near-nyquist), Low 2 accepted (F-02, F-03), Info 2. Reduced independence (same session).
- **Adversarial review (S-ADVERSARIAL, `reviews/ADVERSARIAL_REVIEW_A03.md`):** 415 attacks, 1 break (B-01, Low, accepted: lenient integer parse of state attributes). No Critical or High open.
- **Mutation testing:** not part of this amendment's plan; no score.
- **Frozen tests:** release suite 52/52 (49 at the S-106 close plus T-053, T-054, T-055) with the reference cache present; ASan and UBSan 50 tests each, 0 findings; CI green on every job at the final head (`4c16bd7`, run 47096660631).
- **Listening gate (G-LISTEN-2):** five rounds, scores 12, 12, 11, 11, 7 of 12 correct (limit 8); owner response `proceed` after round 5.

## Addendum (2026-12-04): the retrospective missed the largest finding
After the merge to the default branch the owner opened the Windows CI artefact and found an `.exe` where a VST was expected. **No VST3 plug-in existed in v1 or in this amendment**: the build had a facade class, a test binary and a demo tool, an orphaned `cmake/Desktop.cmake`, and CI artefacts that were copies of the committed `reports/` folder. This retrospective did not find it, and the "implementation is complete" claim at S-KNOW was wrong. It is corrected by D-046 (a real wrapper, a `plugin/` project, three VST3 CI jobs with pluginval, tests T-056 to T-061; results in `reports/a08_pluginval.md`) and recorded as `L-20261204T100000Z-plan-deliverable-never-built-and-never-checked` (recurrence of `L-20261004T102010Z-plan-controls-not-traced-to-delivery`, which the plan lists as applied at S-RETRO). The question the retrospective did not ask: for each deliverable the plan names, which CI artefact contains it?

## 1. What went wrong, and what was corrected (each with its lesson)
| # | Problem | Correction | Lesson |
|---|---|---|---|
| 1.1 | Pickup filter unstable at sample rates <= 11.025 kHz (prewarp above Nyquist) | S-REVIEW F-01, prewarp clamp | L-20261120T150000Z-bilinear-prewarp-unguarded-near-nyquist |
| 1.2 | T-027 wrote 48 kHz reference samples into 44.1 kHz files (D-040) | resampling plus correlation check | L-20261203T101000Z-blind-pair-reference-sample-rate-mislabelled |
| 1.3 | Reference clips cut at the MIDI time, 25 ms after the real onset (D-043) | onset-aligned cut plus check | L-20261203T101100Z-blind-pair-clip-cut-at-midi-time-not-onset |
| 1.4 | P1 and P2 assumed to share a tone; P2 11-20 dB darker (D-043) | fit on non-pair notes | L-20261203T101200Z-reference-sets-differ-in-recording-configuration |
| 1.5 | Coarse onset metrics matched while the listener heard the attack (D-045) | 1 ms profile, precursor | L-20261203T101300Z-coarse-onset-metrics-hid-the-heard-cue |
| 1.6 | Precursor level estimate 12 dB off in the default configuration | coherent path estimate | L-20261203T101400Z-level-estimate-ignored-a-downstream-stage |
| 1.7 | Four frozen tests were wrong or unsatisfiable (T-022, T-048, T-021, T-027): `TEST_CHALLENGE.md` raised and resolved by planner amendments D-036, D-037, D-038, D-040 | planner amendments | L-20261120T090000Z-oracle-premise-not-run-on-the-tests-actual-input, L-20261120T120000Z-v1-test-encoded-an-impossible-direction, L-20261119T130000Z-test-validity-asserted-before-prediction |
| 1.8 | Review steps run by the implementing session | recorded in `DEVIATIONS.md` at S-RETRO | L-20261203T101500Z-review-steps-run-by-the-implementing-session |
| 1.9 | Symlink committed by `git add -A`; worktree removal emptied `.tools` | removed, reinstalled | L-20261203T101600Z-worktree-removal-followed-a-symlink |
| 1.10 | Newest CI run was the previous commit's | wait filtered on head SHA | L-20261203T101700Z-ci-run-must-be-matched-to-the-head-sha |
| 1.11 | `popen` broke the Windows build | portable code | L-20261203T101900Z-popen-breaks-the-windows-build |
| 1.12 | Extension granted without a number | assumption recorded | L-20261203T101800Z-extension-granted-without-a-number |
| 1.13 | The VST3 deliverable was never built; CI artefacts were copies of the committed reports (found by the owner after the merge) | D-046, `plugin/`, three VST3 CI jobs, T-056..T-061; ci artefact step rewritten (PR #3) | L-20261204T100000Z-plan-deliverable-never-built-and-never-checked |

**1a. Log and deviations.** `EXECUTION_LOG.md` has one row per step attempt for Amendment 03 (S-000 to S-112), and each gate result and each merge has a row. `DEVIATIONS.md` lacked rows for the review-step tier change, the pluginval and per-runner T-017 limits, the owner extension, the D-041 scripts and the missing `S-INTEGRATE`; they were added at S-RETRO (this is itself a `kind:process` finding, lesson 1.8). The diff of workflows and manifests against `plan/ENVIRONMENT.md`: `.github/workflows/ci.yml` gained the planned `frozen-manifest` job only; `CMakeLists.txt` gained the planned `egb_demo` target; `requirements-lock.txt` and every pin are unchanged; the JUCE provisioning substitution (codeload 403) was logged at S-000. No unexplained difference.

## 2. What was overlooked
2.1 **A time-resolved onset check and an end-to-end bundle check before the first listening round**: findings 1.2, 1.3 and 1.5 were found by the listener's results, not by a planned check (lessons above).
2.2 **A constraint map between listening iterations and frozen tests**: each round's mechanism search began by discovering what the frozen suite blocks (damping, attack mapping): L-20261203T102000Z-frozen-tests-constrain-listening-iterations (`kind:protocol`).
2.3 **`S-INTEGRATE` (protocol 3.12)**: absent from the plan; delivery to the default branch was never planned. Recorded in `DEVIATIONS.md`; the owner decides the route (`pull-request`, `merge-after-gate`, `leave-on-branch`). Not a lesson of its own: the protocol already requires the step, the plan omitted it (covered by `kind:protocol` observation in the table below).
2.4 Knowledge rediscovered: the P2 velocity profile and the WAV chunk handling (K-20261104T102000Z-guitar-techs-p2-velocity-profile) existed from v1; the P1/P2 tone difference did not (now K-20261203T100200Z-guitar-techs-p2-darker-than-p1).

## 3. Lessons loaded in R0 that were not applied, or recurred
(The two lessons named first and second below are in the lesson store from the earlier run, not in this repository; they are cited by ID.)
- `L-20261106T010000Z-verify-blind-references-against-sources` (named in the plan's S-LISTEN-2 and S-108 lessons) recurred as 1.2 and 1.3: the plan's check required correlation with the decoded source but the bundle builder had no onset alignment or rate check until S-108 step 4 ran; recorded as recurrences (`recurrence_of` in the two new lessons).
- `L-20261106T180100Z-frozen-metric-caps-the-property-under-listening` recurred as 1.5.
- `L-20261119T150000Z-review-agents-assumed-available` was applied (D-035 fallback) but the fallback was a same-session review (1.8).

## 4. New facts about the Subject (knowledge items)
K-20261203T100000Z-real-pluck-onset-has-a-pick-contact-precursor; K-20261203T100100Z-real-onset-precedes-midi-time-in-p2; K-20261203T100200Z-guitar-techs-p2-darker-than-p1; K-20261203T100300Z-real-string-partials-modulate-in-level; K-20261203T100400Z-g-listen-2-rounds-and-mechanisms. The five v1 entries without front matter were normalised (K-20261104T020000Z-guitar-techs-reference-separation, K-20261104T020100Z-modal-guitar-spike, K-20261104T102000Z-guitar-techs-p2-velocity-profile, L-20261104T100000Z-reproduce-latent-parsers-standalone, L-20261104T101500Z-detached-jobs-survive-tool-timeouts); the schema check exits 0.

## 5. Sources
Row 29 (Guitar-TECHS, Zenodo 14963133) was missing from the register although the dataset was the validation reference; its licence (CC BY 4.0) was read from the Zenodo API on 2026-11-20 and the row added (`K-20261119T120000Z-source-register-guitar-physics`, now 29 sources). Rows with an unknown or no stated licence (10 of 29 before this row, unchanged) are listed in the register; no external source was consulted after R7 other than this record.

## 6. Protocol performance
| Measure | Value |
|---|---|
| Protocol core and module versions; rigour level | v3.6 (HANDOFF of the parent project; planning protocol of the skills repository); rigour level not recorded in the records read |
| Research rounds run; round of the last new load-bearing claim | 4 files (`a03-round-1..3`, `a03-post-r7`); the round of the last new load-bearing claim is not recorded in those files |
| Cold-read passes; items found in each | 2; pass 1: 20 findings (8 fixed, 12 accepted), pass 2: 0 new |
| Pre-mortem rounds; new Critical and High risks in each; mitigations added | 4; round 4: 0 Critical, 0 High; R-008 to R-024 (17 risks) at handoff, R-025 to R-030 (6) added during implementation |
| Assumption-audit verdicts | confirmed 44, falsified 4, unverifiable 7 (`premortem/ASSUMPTION_AUDIT.md`) |
| Halts (`BLOCKED.md`), amendments (`TEST_CHALLENGE.md`), `DEVIATIONS.md` entries | 0 `BLOCKED.md`; 4 `TEST_CHALLENGE.md` (T-022, T-048, T-021, T-027); 10 implementation decisions D-036 to D-045; 8 Amendment-03 deviation entries after this step |
| Rounds at each gate | G-LISTEN-2: 5 (owner extension); G-003: not yet reached |
| Problems first found during implementation, each with the phase that should have caught it | the four test defects (specification/red-verification), the bundle defects 1.2/1.3 (specification of the pair builder), the unconstrained listening iteration (planning), the unstable filter (specification of the accepted sample-rate range) |
| Planning checks that found nothing in this run | pre-mortem round 4 (0 Critical, 0 High), cold-read pass 2 (0 new) |

Answers (at most five lines): (a) the frozen manifest and red verification prevented silent test edits in every one of the four challenges; (b) the second cold-read and fourth pre-mortem found nothing (counts recorded); (c) the problems with no rule were an end-to-end bundle check before listening (lesson 1.2/1.3, covered by the plan's existing verify-blind-references lesson only in part), the constraint map (`kind:protocol` lesson L-20261203T102000Z) and `S-INTEGRATE` missing from the plan (proposed wording: the plan template for software plans lists `S-INTEGRATE` before `S-RETRO` so omission is a template error).
