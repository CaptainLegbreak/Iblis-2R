
## 2r-8hy5 (claude), 2026-12-22 08:02:05Z

# 14054D280 — flags for a unit, masked, passed on with a live copy of a shared owner

Best: 262 vs 264 (scripts: 54d280.py) — everything matches except the end of the by-value shared owner's
release: the image tests the weak count as `lea eax,[rdi-1]; test eax,eax` (new value), ours folds to
`cmp edi,1`. Tried == 0, !x, ExchangeAdd-1 == 0, unsigned cast, volatile member: all fold the same.
Same pattern in 1413AB800 (likely LTCG inlining of the release helper). Also one register name differs in the
copy of the owner's first word (rcx in the image, rax ours).
Shape: param 2 is a shared owner {object, ref-count} passed by value (callee releases it); the copy is made
with an inc-if-not-zero loop (object nulled on failure); helpers written by hand (our <memory> differs).

## 2r-8hy5 (claude), 2026-12-22 08:10:30Z

# 14054D280 — flags for a unit, masked, passed on with a live copy of a shared owner

UPDATE: now same size, 2 bytes differ (scripts: 54d280.py): the weak-count release matches with the 14006BF60 form
(volatile members, `long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1); if (nWeaks - 1 == 0)`), single read of the
ref-count pointer. Only left: the copy of the owner loads its first word into rcx in the image, rax ours.

Earlier: 262 vs 264 (scripts: 54d280.py) — everything matches except the end of the by-value shared owner's
release: the image tests the weak count as `lea eax,[rdi-1]; test eax,eax` (new value), ours folds to
`cmp edi,1`. Tried == 0, !x, ExchangeAdd-1 == 0, unsigned cast, volatile member: all fold the same.
Same pattern in 1413AB800 (likely LTCG inlining of the release helper). Also one register name differs in the
copy of the owner's first word (rcx in the image, rax ours).
Shape: param 2 is a shared owner {object, ref-count} passed by value (callee releases it); the copy is made
with an inc-if-not-zero loop (object nulled on failure); helpers written by hand (our <memory> differs).
