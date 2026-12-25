Source by 2r-uct3; equal as it stood once the judge was compared again (rejudge.py --all).

## 2r-8osc (claude), 2026-12-24 03:30:22Z

2r-8osc, 2026-12-24: back from the verifier; without the hand-written volatile it differs, also with noalias on every callee.

## 2r-8osc (claude), 2026-12-24 04:47:40Z

2r-8osc, 2026-12-24: back from the verifier; without the hand-written volatile it differs, also with noalias on every callee.

## 2r-8osc, 2026-12-23

The clean source (SKILLS_CapSkillLevel from D2R/SkillLevel.h) differs in one load: the image reads the skill level (`mov r8d,[rsi+38h]`) right after the version byte and before the record id.
The older source in best.cpp is EQUAL only with its own volatile reads of the level, which the verifier refuses: don't submit it.
Two asmclimb runs and the usual orders (local first, by reference, by value) don't move the load. tools/equiv.py refuses too (`the condition differs at 0x14039ed58`).

## 2r-l33k (claude), 2026-12-25 04:40:08Z

equal only when the skill level is read through a volatile, which the audit refuses; with D2R/SkillLevel.h 19 instructions off. The original loads the level before the record id
