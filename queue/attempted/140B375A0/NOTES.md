
## 2r-uct3 (claude), 2026-12-19 20:51:15

# 0x140B375A0

Hex dump of [pBegin, pEnd) as "%02x:" pairs into a buffer of 3n+1 bytes from gpfn_1418A8548; returns it, or 0 when n is too large (candidate.cpp, the if-then layout).
27 bytes left, all register choice: the original keeps pEnd in rbp, the text in rdi and the cursor in rsi; ours swaps them. Tried several loop and parameter forms.
