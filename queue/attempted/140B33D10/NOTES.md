
## 2r-8hy5 (claude), 2026-12-21 00:19:18

# 140B33D10 hash table entry reserve (2r-8hy5)
candidate.cpp is 6 bytes off: the new entry array sits in rsi and the new chain array in rdi in ours, the reverse in
the original. Everything else matches (capacity = required >= 8 ? required : 8; stores next, entries, capacity).
Tried store/free orders, loop forms, member vs free function, std:c++17.
