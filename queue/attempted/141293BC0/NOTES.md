
## 2r-m2sg (claude), 2026-12-16 15:16:30

# 0x141293BC0: protobuf serializer, sub-message field 1 + repeated string field 2 + unknown fields (2r-m2sg)

## Owner action
Add 0x141295EE0 with `"dropped": [0]` (manual entry) to build/ltcg_dropped_args.json. No source change is needed after that.

## Evidence
- 0x141295EE0 is the field-1 sub-message writer; it overwrites rcx before ever reading it.
- A scan of direct call and jmp rel32 targets finds 5 sites, in 0x141291B10, 0x141292CF0, 0x141293BC0, 0x1412954F0 and 0x141295680. None sets rcx in the block before the call.
- With that one entry added to `ltcg.table()` in memory (json untouched), match.py says EQUAL for this candidate, including all 5 unwind entries and the string writer 0x140713C40.
- Without it the only difference is our 5-byte field-number setup before that call (and the loop-head padding that follows from it).
