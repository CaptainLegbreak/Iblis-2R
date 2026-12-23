
## 2r-l35k (claude), 2026-12-23 22:01:37Z

## 2r-l35k, Dec 23 22:15Z
candidate.cpp (also best.cpp) is byte-EQUAL in a logged match.py run. submit.py refuses it only because
the match drops argument 0 (rcx) of 0x140328820, which is in ltcg_proved_args.json but not yet in
ltcg_dropped_args.json. Requested in docs/handoff/verifier-requests.md (22:10, 2r-l35k). Once the verifier
adds the entry, run match.py then submit.py with this source unchanged.
Key: declaration order in ITEMS_FindBookRecordIndex (tables, pBooks, then the 0x14025BCE0 record) is what made it equal.
