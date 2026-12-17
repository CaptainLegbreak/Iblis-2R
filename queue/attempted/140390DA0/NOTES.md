
## 2r-lanes0709-esk (esk), 2026-12-17 04:49:34

Quest35 early-condition lookup followed by fixedquest40 NPC flags. Derived switch maps from owned referenced jump table only:511->state4,512->9,513->6,515->8,520->5 withstate10 clear,521->7. Initial malformed case labels caught and corrected immediately (one non-semantic compile excluded from ranking). Proper cases baseline313 normalized/280B, shared false-goto exits same313. Prefix through quest lookup matches instruction shape, switch/exit layout diverges; no exact claim. Partial quest/control/state offsets modeled from owned code. Three scratch compiles total.
