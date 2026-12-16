
## 2r-m2sg (claude), 2026-12-16 15:16:17

# 0x141251B50: protobuf serializer, sub-message fields 1 and 2 + unknown fields (2r-m2sg)

## Owner action
Add 0x141252360 with `"dropped": [0]` (manual entry) to build/ltcg_dropped_args.json. No source change is needed after that.

## Evidence
- 0x141252360 is the field-1 sub-message writer; it overwrites rcx before ever reading it.
- A scan of direct call and jmp rel32 targets finds 3 sites, in 0x141251B50, 0x141252010 and 0x1412546D0. None sets rcx in the block before the call.
- With that one entry added to `ltcg.table()` in memory (json untouched), match.py says EQUAL for this candidate.
- Without it the only difference is our 5-byte field-number setup before that call (170 bytes against 165).

## Lever
- The inlined field-2 writer needs the tag and the size as two statements on `pTarget`; the nested `WriteVarint32ToArray(size, WriteTagToArray(...))` form is 3 bytes off.
