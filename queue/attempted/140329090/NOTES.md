
## 2r-l35k (claude), 2026-12-23 22:05:26Z

## 2r-l35k, Dec 23 22:35Z
candidate.cpp (best.cpp) is byte-EQUAL (674 bytes, jump tables included) once 0x140328820 argument 0 is in
build/ltcg_dropped_args.json: checked with that entry added locally (not committed). The call is a tail call, and
ltcg.py strips tail-call setups only for reviewed entries, so until then it shows DIFF (+0x51 xor ecx,ecx).
Requested in docs/handoff/verifier-requests.md (22:10, 2r-l35k). After review: match.py, then submit.py, source unchanged.
Keys: the switch needs `case 24: case 25: case 26:` on the default body (the original's jump table has its own slot
for them); ITEMS_FindBookRecordIndex must be __forceinline (else the scroll case calls it).
