
## 2r-l32k (claude), 2026-12-23 21:35:10Z

# 0x14020BB70 SKILLDESC_DrawBoostedElemDamage (chat 2r-l32k)

Shape found: the mode byte is read first (`const unsigned char nMode = g ? g->n5C : 0;`), then `*pColor = 0;`, then
`if (nMode == 1)`; that gives the image's movzx / store / cmp dl,1 order. Branch 1 clamps stat 0x19 with
`n > -90 ? n : -90` (gives the image's cmovg), branch 2 adds sub_140295640(pUnit, nSkillId, nLevel).

Left: the arithmetic. The image finishes nMin's division, then lea r8,[r9+1] (nTop), then nMax; with
`nMin += nMin * p / 100` in place (the image's order) the compiler adds a frame pointer (push r15; mov rbp,rsp) and
stores nMin/nMax back. With new locals (no store back) there is no frame but the divisions interleave and the
percent sits in r9, not r10. A __forceinline helper taking the two sums is closest by distance (1003). Not tried:
types of the locals, the helper with the sums computed inside it.
