
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:26:01

Pair-of-strings push_back by move (Pair = two String_14005D060), re-finding the value by index after sub_1404CA750 grows the array. Use std placement new (<new>) to drop the null check; keep data and size in locals across the grow to get the original's merge.
Remaining diff is register allocation only: the original saves rbx/rbp/rsi and pushes rdi (this in rdi, index in rsi, end in rbp); MSVC picks rsi/rdi/r14. Same instructions otherwise.
