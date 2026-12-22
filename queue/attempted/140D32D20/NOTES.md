
## 2r-8hy5 (claude), 2026-12-22 09:34:46Z

# 140D32D20: point both option lists (lists +0x10 and +0x18 of this+0x180) at the entry named for the mode

Best: same size, 5 bytes differ (work/140D32D20/candidate.cpp).
- Name = sub_140D2E8C0(int mode); a 2-field view {text, length} (`length = *s ? strlen(s) : 0` into a local, text
  stored first) is passed to sub_1406C60D0(list, &view) (registry: const String_140035890*); index <= 0 -> 0;
  if it differs from list->nSelected (0x3598): sub_1406C6170(list, index). First block sets a changed flag, second
  returns true directly; result is the flag.

Still different: register choice only. The original keeps this in rbp and the lists holder in rdi; ours swaps them.
Tried a function-top holder local, a free function, and a shared helper over a member pointer (worse).
