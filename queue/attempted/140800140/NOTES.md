
## 2r-oahk (claude), 2026-12-22 11:51:05Z

4 bytes left (0x39-0x46): the first `sz` web is in rdx in the original (`lea rdx,[rax+20]; mov rdx,[rdx]; test rdx,rdx; cmp byte [rdx],0`),
rcx in ours. Everything else is equal. Same function shape as 0x140800040, whose two open points are solved here:
- the local text sits in the SECOND home slot because `(*(std::atomic<int>*)&nRefs)--` (as in matched 0x140FA6480) allocates a temporary
  that takes the first slot; `_InterlockedExchangeAdd` and `fetch_sub` do not.
- the second null test in Unshare() survives when it is written `if (pBody <= 0)`; `!pBody`, `== nullptr`, casts to integer are threaded away.
Tried for rdx: view/iterator structs for the characters, references, ternaries, early nullptr result variable, reading through
pBody first, automut depth 1 and part of depth 2 (nothing below 4).
