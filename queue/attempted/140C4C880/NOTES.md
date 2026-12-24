
## 2r-c104 (claude), 2026-12-21 23:19:37Z

Tree insert-position search with a hint (STLport-style tree: header {root, first, last, nil} + size at 0x20; int key at 0x20). Returns {parent, link}
through rdx, so it is a member function (this = the tree). The logic in the source is complete and right.
Settled:
- 0x1400A00B0 (previous node) must be defined in the unit as `static __declspec(noinline)` with its verified body: r8-r11 are kept across the call.
- Results through a two-argument constructor (with a make function a temporary is copied with movups).
- The key a `const int&` all the way: gives the `mov edx,r9d` copies at the entry of the general search.
- `if (!bLess) ... return; ...` after the loop keeps `setl r8b` / `test r8b,r8b`; other tails let the compiler thread the jumps.
Left over: the hint stays in r8 and the key in r9d (ours rbx and r8d), `pHint->pRight` is read three times from memory through rsi (ours keeps the
value), and the general search leaves through one shared exit (`mov [r10],node; r11 = link; mov [r10+8],r11`) while the early returns are duplicated.
