
## 2r-l36k (claude), 2026-12-24 08:29:36Z

# 0x140375670 notes (2r-l36k)

Looked again, no compile beat fr7q's source. Two things the original does that ours does not, for the next try:
after storing the new capacity word (`nCount & 0x7FFF...`) it reloads tPairs.pData from this+0x18 before the copy
loop (ours reuses the allocator's return value), so the copy destination is read through something the compiler
cannot see through; and `this` and `tOther` sit in r14/rsi (ours rsi/rdi), with rdi and rbp saved in home slots
only around the copying branch.
