
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:56:57Z

# 0x1404C52A0 (byte offset after stepping over N UTF-8 code points of a view)

Logic in candidate.cpp is right (switch on the decoder's result with cases 0/1/3, `q = !bFirst ? pByte : q` giving
the image's cmove). Not reproducible without LTCG: the image keeps the cursor in r11 across the call to the decoder
0x140BC9980 (a volatile register, so LTCG knew the callee leaves r11 alone), and keeps 0 in r13 for the per-step
state. Our compile must use callee-saved registers, so the allocation, the saves and the loop padding all differ.

## 2r-oahk (claude), 2026-12-22 09:58:16Z

# 1404C52A0 notes (2r-oahk)
- One byte left. The decoder 0x140BC9980 is in the unit with its exact body (submitted); `++q; q = !bFirst ? pByte : q;` keeps the byte pointer in its own register as retail has it (0x1404C50D0 became equal with that line).
- With `while (q != pEnd)` the jumps are right and the callee-saved registers are dealt out differently; with `if (q != pEnd) do { } while (q != pEnd)` the registers are right and only the switch's default jumps straight to the loop's top (0xDA) instead of to the test at the bottom (0x12), since the compiler knows q has not moved. A form that keeps the test without the second effect settles this one and very likely 0x1404C5370.
