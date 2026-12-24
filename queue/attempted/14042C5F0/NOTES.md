
## 2r-lanes0709-esk (esk), 2026-12-18 21:08:17

# Do93 GargoyleTrap source-led attempt

Complete primary SkillMonst.cpp1098 independently establishes ordinary coordinate stepping and missile construction. Known target validator retained opaque with both actual game/unit arguments; both retail unit/type assertions retained. Three meaningful probes: normal inline helpers left CLIENTS calls (708 raw/687 normalized); forcing the real coordinate/Abs bodies inline gives820 raw/799 normalized/native799,171 differing bytes beginning+0xA2 (target unit-type ECX vs EDX then coordinate/loop registers). Replacing labelled Win64 identity target view with direct pointer equality worsens844raw/823normalized; restored identity view. No EQUAL or helper parity claim. Current supported source retains all four coordinate getter order, four-step loops, genuine count/version check and full98-byte missile constructor.
