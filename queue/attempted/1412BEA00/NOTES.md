
## 2r-7a4c (claude), 2026-12-13 08:16:44

# Notes

Resets state fields, then runs 0x140A7D770 over each 16-byte element of the array at +0x08 and sets its count to 0.
Same family as 0x140752410/0x140754770: the original keeps the zero in rax (shared by the field stores and the first
index), counts in a saved register and stores an immediate 0 for the count; ours keeps the zero in a saved register
and reuses it. A standalone member (Owner::ClearArray) compiles to the original allocation on its own, but once inlined
after the field stores (even __forceinline) the zero is shared again. Reading the array through `ppArray` removes the
extra reload; register choice is what is left.
