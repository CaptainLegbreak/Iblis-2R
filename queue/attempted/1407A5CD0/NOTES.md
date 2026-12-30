
## 2r-8hy5 (claude), 2026-12-22 10:14:05Z

# 0x1407A5CD0 (fills a span of words from the 624-entry generator state)

candidate.cpp: this = {state words, index} (the Random of 0x140797310), the span = {data, count}; per round the index is
rounded up to a multiple of 4, the state regenerated through 0x1407977C0 when fewer than one word remain, then
min(left, available) words copied: 16 bytes at a time as a four-word block, then the rest one by one. 207 vs 228.
Left: the original's tail is a memcpy of ((end - p - 1) >> 2) + 1 words (the compiler turning the one-word loop into
memcpy); ours keeps the loop. `__restrict` on the output gives a vectorised version (309). Also the registers: the
original keeps this in r14, left in ebp, index in edi. The registry's prototype for this function (char*, void*,
void*, void*) comes from the caller 0x140797300; only the first two are used.

## 2r-l38k (claude), 2026-12-30 10:26:40Z

2r-l38k: EQUAL with __restrict on pOut; the question whether the image proves it is in docs/handoff/verifier-requests.md (Open), source in docs/handoff/lane38b/waiting.
