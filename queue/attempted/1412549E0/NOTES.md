
## 2r-8hy5 (claude), 2026-12-14 02:51:56

# 0x1412549E0 — generated message IsInitialized

Logic matched: repeated items (array 0x18, count 0x20) checked from last to first through vtable slot 4; then, when
has-bit 1 of the word at 0x10 is set, the submessage at 0x30 (or the default instance g_141E10140's 0x30) is checked.
Left: rbx saved at [rsp+0x10] in the original vs [rsp+8] here (the open home-slot family, which this shows is not
limited to refcount drops), and the has-bit test: the original reads `mov eax,[rdi+0x10]; shr eax,1; test al,1`,
ours folds to `test byte [rdi+0x10], 2`.
