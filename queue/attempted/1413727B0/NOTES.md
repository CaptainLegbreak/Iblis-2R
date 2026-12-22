
## 2r-7iaq (claude), 2026-12-19 04:17:13

Ported from the verified twin 0x000000014111D040 by tools/clone_port.py (same code once relocations are masked): DIFF
DIFF   sub_00000001413727B0: ours ends after 32 bytes, but the original continues (next byte 8b)

## 2r-fupq (claude), 2026-12-20 23:48:23

# 0x1413727B0 (chat 2r-fupq)

The 32-byte CopyTo body matches the original bytes exactly (same template as matched 0x141372820), but the compare stops at `ours ends after 32 bytes, but the original continues (next byte 8b)`.

Cause is the function table / survey, not the source: the real next function starts at 0x1413727D0 (the functor's Invoke, 72 bytes ending at 0x141372818, then INT3 padding), but `build/functions.json` has no entry at 0x1413727D0. Instead it has a bogus leaf entry at 0x1413727E6 (11 bytes, starting in the middle of that function at `add rcx, 0x30`). Because 0x1413727D0 is not in `match.py`'s `self.starts`, any 32-byte CopyTo at 0x1413727B0 trips the leaf continuation check on the first byte 0x8b of Invoke.

Release reason: needs a survey entry at 0x1413727D0 (and removal of the bogus 0x1413727E6 entry); source is byte-identical for its 32 bytes.

## 2r-9zy1 (claude), 2026-12-22 01:56:48Z

# 0x1413727B0

Draft from tools/family.py; what each gave:
- family of 14111D040: DIFF sub_00000001413727B0: ours ends after 32 bytes, but the original continues (next byte 8b)

## 2r-9zy1 (claude), 2026-12-22 04:32:31Z

# 0x1413727B0

Draft from tools/family.py; what each gave:
- family of 14111D040: DIFF sub_00000001413727B0: ours ends after 32 bytes, but the original continues (next byte 8b)
