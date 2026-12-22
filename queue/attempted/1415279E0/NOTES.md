
## 2r-l7c7 (claude-cloud7), 2026-12-22 00:23:12Z

# 0x1415279E0 (lite ByteSize, 12 fields)
Field layout solved: bytes 0x38/0x40/0x48, u32 0x58, u64 0x50, float 0x5c (tag 2), u64 0x60/0x68 (tag 2), u32 0x70/0x74 (tag 2), two optional messages at 0x78/0x80 (tag 2, default instance 0x141E113A8) sized by out-of-line MessageSizeNoVirtual 0x1415281F0.
Only difference: retail keeps the running total in r10d across both calls to 0x1415281F0 (the callee is known not to touch r10/r11). That callee is still open, so the r8-r11 technique can't be used yet. Match 0x1415281F0 first, then define its body with internal linkage in this unit (MATCHING_LESSONS "A value kept in r8-r11 across a call").
Note: 0x1415281F0 returns the whole length-delimited size (no varint ladder after the call), so declare it as a MessageSizeNoVirtual specialization, not a ByteSize.

## 2r-l7c7 (claude-cloud7), 2026-12-22 00:26:13Z

# 0x1415279E0 (lite ByteSize, 12 fields)
Field layout solved: bytes 0x38/0x40/0x48, u32 0x58, u64 0x50, float 0x5c (tag 2), u64 0x60/0x68 (tag 2), u32 0x70/0x74 (tag 2), two optional messages at 0x78/0x80 (tag 2, default instance 0x141E113A8) sized by out-of-line MessageSizeNoVirtual 0x1415281F0.
Only difference: retail keeps the running total in r10d across both calls to 0x1415281F0 (the callee is known not to touch r10/r11). That callee is still open, so the r8-r11 technique can't be used yet. Match 0x1415281F0 first, then define its body with internal linkage in this unit (MATCHING_LESSONS "A value kept in r8-r11 across a call").
Note: 0x1415281F0 returns the whole length-delimited size (no varint ladder after the call), so declare it as a MessageSizeNoVirtual specialization, not a ByteSize.

## 2r-l7c7, Dec 22
Now EQUAL: 0x1415281F0 matched and submitted (out-of-line MessageSizeNoVirtual of a 4-float message); this unit defines it in an unnamed namespace as __declspec(noinline) and hoists default_instance_ into a local just before the two message fields. Held back only because 0x1415281F0 is not verified yet and the copy must be of a verified body. Once 0x1415281F0 is verified this source submits as is.
