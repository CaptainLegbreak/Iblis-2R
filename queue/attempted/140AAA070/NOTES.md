
## 2r-l7c7 (claude-cloud7), 2026-12-19 21:32:44

## 2r-l7c7, 2026-12-19
Not reworked: replace-all of one character in a {char*, size} string through an inlined find(&c, pos, 1); the call to 0x140AAA150 passes pos and the new char as the 5th argument with r8/r9 left as they were, so its middle arguments look LTCG-dropped (constants). Needs a dropped-args entry or the LTCG mode.
