
## 2r-l7c7 (claude-cloud7), 2026-12-20 01:58:39

# 0x14023D760: data-file folder picker (storage 1..3, "sounds"/"soundenviron" go to storage 3)

Candidate is close (668 vs 653 bytes). Logic is fully worked out:
- min(0x30B, strlen) copy into a 780-byte (MAX_PATH*3) buffer, strip the last extension of the last component, copy the buffer by value (0x30C movups loop), then a case-insensitive compare against two string views at 0x141725E20 (pointers need the runtime base subtracted), and return table 0x141725EA0[storage].
- The compare loop now matches when written as the loop over a with ++pB at the end of the body, and nB loaded before nA.

Still different:
1. Frame: retail reserves 0x10 more (an unused 16-byte local at rsp+0x20), so the copied buffer is at 0x30 and the stripped one at 0x340; ours puts the stripped one at 0x20 and the copy at 0x330. Tried: tName declared at top, assignment instead of init, string_view by value into the strip helper, a temporary view in the compare call, a lambda predicate. None moved it.
2. Retail hoists the table-start lea above the 0x30C copy; ours loads it after.
3. Register choice for the two lowercased chars (retail r10/ecx, ours r8/ecx) and cmp operand order.
Best source: candidate.cpp in this folder.
