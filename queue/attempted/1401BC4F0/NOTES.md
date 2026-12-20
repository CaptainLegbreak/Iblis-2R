
## 2r-lanes0709-esk (esk), 2026-12-19 20:37:16

Positive role: full Client/SKILLS/Skills.cpp2256 HandleMoveSkillEnd, exact1BC660 callback binding. First body371/native357; second corrected current case numbering remains371. Entry actually consumes datasetCL/unitRDX, unlike older incomplete callback declaration. Model retains old unused state/list after modern dataset/unit. Current case67 EndCharge1D5920,76 exact collision-finish1D2A20(all3slots),77/78 opaque skill-pointer end/sound1D1810. No callee implementation/parity asserted. All actual Unit/GetUsed and state18 table/stat guards retained, two assertions. Source-boundary phase/register differences not isolated by stock call-offset diagnostic; do not treat it as tool bug. No further spelling probes.
