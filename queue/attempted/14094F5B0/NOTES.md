
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:51:54

# 0x14094F5B0

Waits until the byte at +0xC8 reads 4, pumping the shared queue (0x1407C14D0()->pUnknown1A0) through 0x1407C1620 and calling Sleep(0) when the pump returns false. Then it finds the key in a sorted table of 64-byte entries (+0xE0 begin, +0xE8 count) and returns &entry+0x10, or null. best.cpp writes the find as inline End/LowerBound/Find helpers, which gives the right length (216) and the right loop.

What blocks it: the original never sets rcx (argument 1, the list) for the call to 0x1407C1620. tools/ltcg.py --scan does not list that callee as dropped, because 0x1407C1440 sets rcx for it. Our `xor ecx,ecx` shifts the code by 2 bytes from +0x2B on. Until that's settled, the tail can't be compared: the original reloads the count before the final test and uses cmove, ours uses cmovne.
