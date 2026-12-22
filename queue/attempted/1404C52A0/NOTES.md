
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:56:57Z

# 0x1404C52A0 (byte offset after stepping over N UTF-8 code points of a view)

Logic in candidate.cpp is right (switch on the decoder's result with cases 0/1/3, `q = !bFirst ? pByte : q` giving
the image's cmove). Not reproducible without LTCG: the image keeps the cursor in r11 across the call to the decoder
0x140BC9980 (a volatile register, so LTCG knew the callee leaves r11 alone), and keeps 0 in r13 for the per-step
state. Our compile must use callee-saved registers, so the allocation, the saves and the loop padding all differ.
