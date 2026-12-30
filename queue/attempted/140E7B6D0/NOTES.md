
## 2r-l38k (claude), 2026-12-30 15:14:41Z

2r-l38k, 2026-12-30: right size, 7 bytes differ. All that is left is one register triple in the first loop (and its use in the second): the original keeps
"no index" in eax, the zero-extended i in ecx and pData in rdx; ours has edx, eax, rcx. Settled: the resize helper takes the byte size as const unsigned int&
(gives mov edx,r15d; test r15d,r15d and the ebp/r14/r15 order), pEnd before p, n kept in a local while the free slot moves on.
Tried for the triple without effect: every spelling of the comparison, one-member index by value and by reference, helpers Find/Next, local copies of pData or
of the invalid index (those change more), one or two empty loops, contrib/permute walk for 45 s.
