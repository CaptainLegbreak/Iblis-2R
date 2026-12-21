
## 2r-8hy5 (claude), 2026-12-21 03:32:37Z

# 1414057C0 — make_shared for an object holding an empty string (twin of 1413E31D0 and 1413F4C60, vptr g_14180BD58)

Best: candidate.cpp, 173 vs 174 bytes, same state as 1413E31D0 (store order right; block lives in rdx instead of
rcx and the zero register is set after the null test). Also tried: explicit if/else placement, separate Shared
temp, a nested object constructor (203 bytes), non-volatile vptr.
