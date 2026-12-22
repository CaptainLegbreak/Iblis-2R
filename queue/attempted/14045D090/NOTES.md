
## 2r-m2zg (claude), 2026-12-22 09:17:43Z

One byte off: `lea rcx,[rsi+rdi]` where the original has `[rdi+rsi]` (first of the two sums: difficulty plus the armour class set). Everything else is
equal, with 0x140377340's body in the unit (it leaves rdx and r9 alone) and its result in a union wider than eight bytes (puts it in the frame, not
in a home slot). Tried for the sum: either operand order, declaration and assignment order of the three indexes, pointer steps, a getter, int and
64-bit types, bool-chosen sets, automut to depth 2.
