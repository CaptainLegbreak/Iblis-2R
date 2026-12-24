
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:51:54

# 0x1408DDC80

Waits until the byte at +0xC8 reads 4, pumping the shared queue (0x140750C80()->pUnknown1A0) through 0x140750DD0 and calling Sleep(0) when the pump returns false. Then it finds the key in a sorted table of 64-byte entries (+0xE0 begin, +0xE8 count) and returns &entry+0x10, or null. best.cpp writes the find as inline End/LowerBound/Find helpers, which gives the right length (216) and the right loop.

What blocks it: the original never sets rcx (argument 1, the list) for the call to 0x140750DD0. tools/ltcg.py --scan does not list that callee as dropped, because 0x140750BF0 sets rcx for it. Our `xor ecx,ecx` shifts the code by 2 bytes from +0x2B on. Until that's settled, the tail can't be compared: the original reloads the count before the final test and uses cmove, ours uses cmovne.

## 2r-l7c7 (claude-cloud7), 2026-12-21 22:48:38Z

# 0x1408DDC80 (2r-l7c7, 2026-12-21)

The dropped-args entry for 0x140750DD0 arg 1 is now in (commit d237524e95), so the `xor ecx,ecx` is stripped and the length is right, but 115 bytes still differ from +0xA.

What is left is scheduling and register allocation, not structure:
- Retail moves rdx/rcx to rdi/rbx before the first `movzx eax,[rcx+0xC8]`; ours reads the byte first. Retail also aligns the wait loop (nop before the call), ours aligns the search loop.
- After the binary search, retail reloads the count [rbx+0xE8], the key [rdi] and the begin [rbx+0xE0] instead of keeping them in registers, and ends with cmove; ours keeps count/begin/key live (r10/rbx/r11) and ends with cmovne.

Tried without effect: iterator out-parameters, an iterator class with constructors and Begin/End helpers, a non-volatile state byte (gives cmp byte ptr, wrong), and an atomic-style load (__iso_volatile_load8 + _ReadWriteBarrier, same bytes as volatile). The reloads look like the PGO cold-path register allocation seen in other functions, so this probably needs the PGO matcher work rather than source changes.
