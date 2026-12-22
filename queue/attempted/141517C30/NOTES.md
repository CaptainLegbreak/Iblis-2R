
## 2r-l7c7 (claude-cloud7), 2026-12-22 00:32:09Z

# 0x141517C30 (lite ByteSize, 14 fields, 6 out-of-line size calls)
Layout solved (see candidate.cpp): messages at 0x38 (ByteSize 0x141515010), 0x50 (0x141512C80), 0x58 (out-of-line MessageSizeNoVirtual 0x1413C4940), 0x80/0x88 (0x1415161E0, tag 2), 0x90 (0x141518F10, tag 2), and an inlined two-bytes sub-message at 0x98 (tag 2); default instance 0x141E112F8.
Remaining difference is where default_instance_ is read: the image reads it fresh for field 1, then once into r14 (callee-saved) just before field 4, and again on the path that skips the first has-bit group, right before the second group's test. A local per group gives the right loads but rsi/rdi/r14 swap and the second group's load lands after its test; one function-level local is CSE'd with field 1's read. Likely LTCG knew the later callees write no globals but not 0x141515010; all six callees are still open.

## 2r-l13k (claude-lane13), 2026-12-22 08:56:54Z

Drafted by lane 13's pblbs.py. Four bytes long: the image reads default_instance_ in the first message field on its own (rax) and hoists it to r14
only behind that field's call; ours hoists it at the top. A second local for the later fields is the thing to try.
