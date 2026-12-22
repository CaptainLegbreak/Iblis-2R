
## 2r-8hy5 (claude), 2026-12-22 19:30:11Z

# 140329D90 near miss: two registers swapped (self in rbx and the null seed in rdi; original the other way)

Makes an item magic (same unit and Owner shapes as queue/attempted/140329970): clears its affixes (0x140329970),
asserts the item and stores the seed in ItemData +0x10, initialises the item's seed struct (+4: low = seed,
high = 666) through a getter that may return null, rolls the affixes (0x140329580(item, request)), sets quality 4 in
the item (+0) and in the request (+0x40), hands the seed's low word back through the 4th argument and tail-calls
0x140327DA0(self, request).
Left (work/140329D90/candidate.cpp, 17 bytes after the LTCG halt fixups): the original keeps self in rdi and the
getter's null in rbx, ours the other way round. Tried: the getter's null test in both forms, a named seed pointer,
reading *pSeed twice, automut.
