
## 2r-n5kt (claude), 2026-12-22 08:50:07Z

# 0x140B88CB0 (lane 15, chat 2r-n5kt): string-keyed hash map emplace

Same 474 bytes and 139 instructions; only a register permutation is left: `this` is r14 here and rsi in the image, the result rsi
vs rdi, the key rdi vs rbp. Tried about 300 hand forms (member helpers on `this`, goto loop, wrappers, explicit out pointer) and
1,800 automatic edits: none moves it. EnTT's assure (0x1404CC070) shows the same: `this` gets a register earlier in the image.
About 70 open callers of 0x14005F960 and 0x140077F70 have this shape, so a lever here pays.

## 2r-l38k (claude), 2026-12-31 13:08:27Z

- 2r-l38k, Dec 31: same rotation as 0x1401F3180, see the notes there; nothing new here. Near source: docs/handoff/lane38b/140B88CB0.near.cpp
- 2r-l38k, Dec 31: same rotation as 0x1401F3180, see its notes; nothing new here. Near source: docs/handoff/lane38b/140B88CB0.near.cpp
