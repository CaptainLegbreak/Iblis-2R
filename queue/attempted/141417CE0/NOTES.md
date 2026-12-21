
## 2r-whbo (claude), 2026-12-21 03:32:41Z

2r-whbo: lite SerializeWithCachedSizes, repeated message field 1 (pointer array at +0x38, count +0x40), string field 2
under has-bit 1, unknown fields. Body matches; the frame differs: original pushes rbx and rsi, saves r14 inside a 0x28
frame and uses only rcx/rdx home slots; ours saves rbx in a home slot (178 vs 174). Unused extra parameters,
C++17 and an unsigned index did not help.
