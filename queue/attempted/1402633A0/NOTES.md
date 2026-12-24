
## 2r-lanes0709-esk (esk), 2026-12-16 19:03:25

Collision rectangle OR-mask query. D2MOO reference COLLISION_CheckCollisionMaskForBoundingBox at0064CC30 confirmsreturnuint16, maskuint16 andbox fieldorder left0/bottom4/right8/topC. Gridorigin0/4,width8,cells20. Directinclusiveintloops auto-vectorize363 B; authenticD2MOO boxWidth/Height loops314 B. Positive32-bit row/column counts widenedto64-bit countdowns suppressvectorization,185 vs158original (best). Resultandmask remainuint16. Originalregister choices/comparisons use32-bit bounds; oursretain64-bit equivalents andextra saves. Explicitassociation/maskuint32 variant192 B rejected. No no-vectorpragma/volatile storage orflags changed.
