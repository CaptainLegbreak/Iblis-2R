
## 2r-l34k (claude), 2026-12-23 22:12:18Z

## 2r-l34k (lane 34b), 2026-12-23
GFX_AddUnitOverlay, D2R form (Codex body + locked pool alloc via 0x140BC8000 under g_141E11F48, `*pNew = {}` gives the
memset-and-copy, `_InterlockedIncrement` id at +0xA8, two registry posts of {unit, overlay} at +0x308/+0x348, no nArg8).
Best source (best.cpp) is instruction-for-instruction the original's shape except:
1. **0x140097E80 argument 3 is dropped by LTCG** (orig never sets r9 before the call; the open callee never reads r9 or its
   home slot and stores the constant 0xFF at +0x24 itself, the 1.14d value). It is not in build/ltcg_dropped_args.json, so
   the source's 0 leaves an `xor r9d,r9d`. Needs a verifier `argument` request before this can be equal.
2. Register allocation: orig keeps nArg4 r15, nType r13, nOverlay r14 (then 0 in r14), player rbp, nArg5 r12; ours a
   permutation (pushes rbp/r12 instead of r14/r15).
3. The two inlined seed rolls: orig loads lo, `lea edx,[n-1]`, loads hi, stores hi then lo, `and edx,n` (destructive) and
   recomputes `lea` on the mask path; ours CSEs n-1 (test). Seed body forms (lo*k+hi / hi+lo*k, store order) and limited
   roll forms (calls in each branch, rand first, condition first) are all inert.
Tried inert: frame-count update as its own inline, an 8th parameter, const player pointer, store order of type/id.
