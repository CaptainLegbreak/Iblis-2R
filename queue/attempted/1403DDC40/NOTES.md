
## 2r-lanes0709-esk (esk), 2026-12-17 08:06:09

Four probes normalized267,246,267,246 vs248. Genuine shared FindState with a reused traversal pointer and return exhausted p removes unnecessary RBP zero hoist/save and fixes almost whole body; native alone has2-byte JMP after exhausted second list to fallback, skipping common TEST RBX/RBX; ours falls through this common TEST. Initial separate for-loop pointers/returnnullptr made compiler retain zeroRBP across and extraNV save. Switching reused pointer to explicitnullptr reproduces that bad zero hoist; break-based searches same246. Restored normalized246 best. No invented branch/barrier. Setter call uses real short layer and entry state189/stat367.
