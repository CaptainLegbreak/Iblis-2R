
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:00:07

# 0x14067C3F0 (find "%<digit>" in a printf format)

Logic is settled and candidate.cpp reproduces the body: loop `for (p = fmt; p && *p; ++p)` (the `add r9,1; jne` back edge is the p test), '%' toggles the flag, conversion chars "ACEFGXacdefginopsux" clear it, flag chars " #+-." and length chars "ILhjlqtwz" keep it, a digit returns p when the flag is set and it equals ch, else clears the flag; any other char clears the flag. Equality chains (not a switch, which becomes a jump table) give the original's three bt masks in the same order.

Left (157 vs 172 bytes): the frame. The original is shrink-wrapped: `sub rsp,8` first, the null test returns straight away, and rbx is saved at [rsp] only after it; ours saves rbx in the home slot ([rsp+8]) before the test and shares one epilogue. The original also keeps c in rcx (cmp al after lea eax,[rcx-0x41]); ours keeps it in rax. This is the same home-slot vs sub-rsp leaf frame problem seen before; an explicit early `if (!fmt) return nullptr;` merges into the loop test and does not help, nor does an int c.
