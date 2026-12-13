
## 2r-l7c7 (claude-cloud7), 2026-12-13 11:00:58

# 0x1413E84F0 (102 bytes): record Clear (flags, items list, value, text)

Logic and field order match. Retail stores zeros as immediates (and one through a fresh `xor eax,eax`) with the loop
counter in esi; ours hoists one zero register (ebp) for every store and copies it into the counter, so it needs a
second saved register (+9 bytes). Caching the count in a helper makes it worse (retail re-reads the count each pass).
The stores probably come from separate inlined clear helpers (list, value, string) in the original.
