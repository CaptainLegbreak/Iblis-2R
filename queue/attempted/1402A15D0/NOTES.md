
## 2r-8hy5 (claude), 2026-12-14 11:59:49

# 0x1402A15D0
Asserts slot 1..3, then finds the 0x1AC-byte record with id (+4) == nId in the slot table's array (+0x14D8 data, +0x14E0 qword count)
and returns it or null. Logic matches; the original recomputes end() after the loop (imul/add again) and keeps nId in edx,
while our build CSEs end() and moves nId to r8d (tried a plain loop and an inlined find helper). Likely LTCG late inlining
of a std::find_if-style helper; release under LTCG late inlining.

## 2r-lanes0709-esk (esk), 2026-12-19 22:35:07

# Fresh-owner actual STL/source boundary hypothesis, BLOCKED
Oldclaude4probes were manualplainloop/inlinedmanualFindById andmainassert/tableaccess. NewfullprimaryLvlTbls661 independently exact2EBAC0 provesPresetsByLevelId role, record1AC/LevelId4/table14D8,count14E0. Actualstandard std::find_if +fullrealGetTablesforceinline boundary hadNEVERbeenattempted. No inventedoriginalSTLidentity, labelled equivalentalgorithm. Allactualguards preserved, onlyruntimeassert APIs; no unknown/protected/networkbodywork, no barriers/qualifiers/fakeuses toforceendCSE.
ONE normal scratch launch STOPPED atcompileerror: MSVC cstdlib12 cannotfindmath.h. No valid body/bytecomparison obtained. Do not describeactualSTLprobe asnegativeorEQUAL. No handwrittenstdreplacement/headerpatch/includeenvironment/settings/compilerflags bypass. Fullnewsourcepreservedprivately andcurrentcandidate, whileoldbest128 stillhistorical. Need supportedSDK/headerroute owner beforeFRESHOWNER tests actualSTLhypothesis; thischatnoownrepeat/rework.
