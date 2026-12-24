# 0x1407AFE90 — std::set<long long>-style insert-unique (member, returns pair<node,bool>)

Best source: candidate.cpp (305 of 311 bytes; logic and layout agree with the original).

- Same shape as matched 0x1407B15B0 (Insert inline there): header root/leftmost/rightmost/+0x20 count, node key at +0x20,
  allocator from 0x140B3AC60 (size 0x28, align 0x10), rebalance 0x1400A60F0, predecessor 0x1400A00B0.
- Member function: rcx = set, rdx = hidden return pair, r8 = const long long& key.
- Remaining differences:
  - After the call to 0x1400A00B0 the original re-reads the key through r8 (`mov rcx, [r8]`), i.e. LTCG knows the
    callee keeps r8. A normal compile must keep the pointer in a saved register (rbp), which changes the prologue
    (rbp/push instead of the r14 save slot) and register choice for the slot pointer (r15 vs rsi).
  - Loop alignment nop and the ppSlot-null early store layout follow from that.
- Family: LTCG register caching. Hand back.
