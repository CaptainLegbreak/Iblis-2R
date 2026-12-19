
## 2r-uct3 (claude), 2026-12-19 22:31:25

# 0x140F8B770 notes (2r-uct3)

This is the same family as 0x140F6F4F0: a constructor that registers the object with the current context through 0x1407EEF60, then clears its fields.

Best source: work/140F8B770/candidate.cpp. The registration is in an empty root base that comes first, the out-of-line base constructor 0x140F86600 (where the original calls it) owns the vtable, and the remaining fields are assigned in listing order.

Remaining differences:
- The original calls 0x1407EEF60 without setting rcx. LTCG dropped the unused first argument, and the dropped-argument list never covers rcx.
- Ours may merge the zero stores at +0x08 and +0x0C into one qword store.
