
## 2r-cl07 (claude), 2026-12-22 05:38:22Z

# 0x1403D0470 notes (2r-cl07, Dec 22)

An event handler (six parameters; the unit in r8, a 16-bit kind as the sixth). It removes the unit's id (+8, or -1 for no unit) from an int list (data +0x18FE8, count +0x18FF0) with a find-then-compact remove and a memcpy erase. Then, for kinds 0x2E9 to 0x2EB, it lowers the kind's count in the short-keyed map at +0x19008 (operator[] 0x1403D3080) when that count is positive. Returns 0.

Solved parts in candidate.cpp:
- the kind section: an inline LowerCount(short) helper taking the kind by value keeps the short in the parameter's own home slot (movzx, then store back to [rsp+0x58]), as the original does;
- the remove's loop shape (compact loop starting at the found element);
- the erase arithmetic.

Left (5 bytes, register roles): the original iterates with rax and writes through rdi (rdi saved in the prologue, rbx saved after the loops for the byte count). Ours iterates and writes with rbx and uses rdi for the byte count. Tried renaming the iterators, a for-loop find, if/else and helper forms of the id read, and a byte-based erase.
