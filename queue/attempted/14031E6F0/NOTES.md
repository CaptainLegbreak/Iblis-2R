
## 2r-38pl (claude-cloud), 2026-12-14 16:57:22

- r8d kept across sub_140377260 reproduced by defining the callee as `static __declspec(noinline)` in the unit.
- Left: original tests the item flags as `mov ecx,[rcx+0x14]; and ecx,1; jne` then reloads pItemData for
  `mov eax,[rcx+0x18]; and eax,0x20`. Masked-int locals, int-returning inline helpers and bitfields all give
  `test byte ptr`. Probably an LTCG-inlined flag helper.
