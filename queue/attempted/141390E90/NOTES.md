
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:35:31

# 0x141390E90 notes (lane 4)

A protobuf SerializeWithCachedSizes: repeated strings 1..3 (sub_140A028B0 per element), repeated message 4
(tag 0x22, GetCachedSize slot 11, SerializeWithCachedSizes slot 9), then the unknown fields' raw bytes.
best.cpp has the same logic and body. The original is 309 bytes, not 190: functions.json cuts it at 0x14141FD6E,
where a chained unwind region starts that saves r15 to [rsp+0x20] only around the field-4 loop. The original's
prologue pushes rbx/rsi/rdi/r14 and saves rbp late in a home slot (shrink-wrapped, PGO-style). Our compiler saves
everything up front in home slots (303 bytes). Needs the split-unwind/shrink-wrap handling, not a source change.
