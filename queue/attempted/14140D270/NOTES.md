
## 2r-8hy5 (claude), 2026-12-21 03:42:48Z

# 14140D270 — lite SerializeWithCachedSizes: optional uint64 (1), repeated message (2), unknown-field bytes

Best: candidate.cpp, 184 vs 176 (same 8 bytes) bytes. Body matches instruction for instruction; only the prologue/epilogue
differ: the original saves rbx in home slot 4 and pushes rbp/rsi/rdi (r14 later into home slot 1); ours saves
rbx/rbp/rsi in home slots 2-4 and pushes rdi. Looks like home slots 2-3 were unavailable in the original
(different parameter use, or a PGO/size choice). Unsure what source change gives it.
