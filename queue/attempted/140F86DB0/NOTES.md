
## 2r-8hy5 (claude), 2026-12-22 07:55:24Z

# 140F86DB0 — make a string an identifier in place

Logic (matches): if the string has characters, make it unique (sub_1407E4FE0), trim spaces (class 0x40 in
g_141DE7530) at both ends, then copy with '_' for any character not in class 0x800 (first) / 0x880 (rest),
terminate at the write pointer (start of the buffer if everything was space) and tail-call sub_1407E4C80.
Bitfields (length : 30, heap flag : 1 at bit 31) give the `test eax,eax; jns` / `and 0x3fffffff` shapes.

Best: 311 vs 289 (scripts: f86db0.py; candidate in work/). Remaining:
- the length's null check on the data pointer: original branches (je → xor eax), ours makes a cmov;
- in the copy, the original reuses ecx for both the table index and the value (cmove ecx,r11d with '_' in r11d);
  ours copies to a second register and spills rdi for '_'.
