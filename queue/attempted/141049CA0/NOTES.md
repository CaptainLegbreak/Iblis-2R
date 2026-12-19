
## 2r-uct3 (claude), 2026-12-19 22:40:15

# 0x141049CA0 notes (2r-uct3)

This is the same family as 0x140F6F4F0 and 0x140F8B770: a constructor that registers the object with the current context through 0x1407EEF60, then clears its fields.

Best source: work/141049CA0/candidate.cpp, with the registration in an empty root base.

Remaining differences:
- The original calls 0x1407EEF60 without setting rcx. LTCG dropped the unused first argument, and the dropped-argument list never covers rcx.
- Ours may merge the zero stores at +0x08 and +0x0C into one qword store.
