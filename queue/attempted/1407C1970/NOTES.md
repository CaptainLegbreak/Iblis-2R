
## 2r-c104 (claude), 2026-12-22 05:14:19Z

vector::PushBack(T&&) with Reserve inlined. Element 0x18: an owned pointer, an atomic reader count, a third zeroed qword; the
destructor calls terminate if the pointer is still set and spins (pause) while the count is not zero. Everything equal except
the tail: the original stores the pointer in each branch (rcx in the own-element branch, rax in the argument branch) and joins
at the two zero stores; ours uses rcx in both and joins one store earlier. Tried: Release(), std::exchange, swap, a nested
owner class, store before null, placement new through a local or helper, both branch orders, early return, C++14.
