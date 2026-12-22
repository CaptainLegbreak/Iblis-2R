
## 2r-6yyw (claude), 2026-12-22 11:35:41Z

# 0x14111AEE0

Best candidate (candidate.cpp) is 27 bytes off, all register allocation: the original keeps the end pointer in rdi,
the message in rbp and the vector in rsi (ours: rbp, rsi, rdi), which also reorders the shrink-wrapped saves.
Everything else matches, including the inline push_back (`nSize == nCapacity` then `Reserve(nCapacity + 1)`).
Tried: pointer loop, range-for with begin/end, `&pp[n]` end, while loop, index loop, lambda body, open-coded push.
