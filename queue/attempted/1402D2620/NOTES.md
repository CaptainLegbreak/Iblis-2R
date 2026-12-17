
## 2r-lanes0709-esk (esk), 2026-12-17 00:20:15

Skill level cap version,modifier,level,id. Required skillrecord214 short orINTMAX. modifier0 clamp1+(level-required)/4 to>=1 then min with1B7560; target deliberately calls capgettertwice on upper branch. modifiernegative span=max(99-required,1),step=max(-(span/modifier),1), returnmax((level-required)/step,1); positive returnsmodifier. Natural stdmax first229; reversed argorder236 gives5-save native frame, Required localinitialization and explicitifreturns232 vs235 withR10 required(nativeR8) and different min-return merge; manual clamps/direct negative null branching230.4compiles. No flags modified.
