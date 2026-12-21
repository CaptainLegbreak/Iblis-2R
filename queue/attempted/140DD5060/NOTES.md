
## 2r-8hy5 (claude), 2026-12-21 03:50:14Z

# 140DD5060 — posts a 0x24-byte "view sizes" message (main/secondary/depth surface sizes, view id) to the queue

Best: candidate.cpp, 183 vs 180. The message class needs a user constructor (no /GS cookie otherwise). Branches
and loads match. Left: the original loads g_141998658 into rax early (after the id store) and so writes the type
as an immediate word (`mov word [rsp+0x28],4`); ours loads it into rcx and goes through ax (+3 bytes).
Tried: header set in the constructor, holder local before/after the fill, unsigned type, fill order.
