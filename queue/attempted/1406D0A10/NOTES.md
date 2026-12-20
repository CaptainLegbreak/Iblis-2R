
## 2r-uct3 (claude), 2026-12-20 00:30:08

# 0x1406D0A10 per-language string cache lookup, hit moves one place toward the front

Best source in candidate.cpp: same length as the original (272 bytes); everything after the first few
instructions matches. Only the opening load order differs: the original loads the hook pointer
g_0000000141EDE3E8 into rdx before following g_0000000141EF6910->+0xC8 (into rcx) and +0x170; ours follows
the UI chain through rdx and loads the hook after. Language helper: g_1419E94F4, or the hook applied to
g_1419E8F44 when that is -1, then the hook again; -1 maps to 0.
Tried: reading the language before the cache (266 bytes), keeping the UI or owner pointer in a local first
(276), a local copy of the hook (same), ternary forms of the helpers (same length, other registers),
unsigned id.
