
## 2r-lanes0406-esk (esk), 2026-12-16 17:45:24

Original-image compatibility provenance: guarded runner authenticates documented original 95032 dump SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c and excludes 105 recovered pages and residual missing-code ranges. Compiler pin and setup self-test EQUAL established before attempts.
Codex Units.cpp 0x00620510/0x006205A0 includes explicit UNIT_TILE case5 return0 despite same default; D2MOO omits this case. This can select a six-entry jump table during frontend lowering.

LTCG normalizer blocker: candidate instructions, branches and register assignments match the original code completely after the automatic seven-byte FOG_DisplayHalt message setup removal. Raw body216B; normalized209B; target208B. Original jump table begins at relative0xB8 after INT3 at0xB6 and one-byte NOP at0xB7. Candidate raw table begins0xC0 after INT3 at0xBD and two-byte NOP at0xBE. Stripping seven bytes leaves table0xB9 and two-byte NOP; target requires recomputing this compiler padding for four-byte table alignment. tools/ltcg.py currently recomputes only padding before 16-byte aligned branch targets, not embedded table data. Do not rewrite or remove the retail assert to evade this normalization issue.
