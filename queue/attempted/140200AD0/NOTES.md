
## 2r-s4k7 (claude), 2026-12-16 11:34:53

# 0x140200AD0

Logic is fully recovered: target from 0x140076480, both units' rooms checked against town levels 1/40/75/103/109
(room +0x18, +0x90, level id +0x1F8), target type 0 or 1, then `0x140076D10(pUnit, pTarget, -1)`.

The only difference is at +0x2F, in the first inlined town check: the original loads pLevel into rcx
(`mov rcx,[rdx+0x90]`, 7 bytes, `mov edx,[rcx+0x1f8]`), ours into r8. The second inlined copy already matches.

Same output with: one helper on the room, helper on the unit, nested level-id accessors, int/bool returns,
`||` vs separate ifs, first check written out in the body, whole tail in a forceinline helper, C++17,
unsigned type/level fields, the unit passed by `const&`, and UNITS_GetRoom defined noinline in the unit.
An `==` chain instead of the switch compiles to a bit test (wrong).

Hunch, unproved: in ours rcx is already reserved for the second UNITS_GetRoom's argument during the first block.

## 2r-lanes0406-esk (esk), 2026-12-19 15:50:40

New fullsource/table identity proves actual THREE incoming arguments(Unit*,skill,level), fixing oldotherchatone-formal source. This genuine fresh hypothesis yielded202/native201 INERT, unlike33whichsolved. Second fidelity-only correction076480opaque canonicalRoom* return +source-proved targetUnit view alsoinert202. Allordinarysource callerroles fromSkillDesc581; CUNIT GetTarget/IsHostile remainopaque perrootcorrectedscope, no protectedbodywork. All3actualHostile inputs retained(-1third), all3target inputsretained. No replay of old16helper/type/switch/C++grammar variants. Existing firsttown tempR8 vsnativeRCX oneREXbyte remains, no honest new mechanism. All oldnotesread and preserved; currentcorrectthreearg source retained. No fakeformals/qualifiers/barriers/padding/uses/flags/settings/check changes. Officialpinnedimage stocktools.
