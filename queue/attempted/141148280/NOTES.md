
## 2r-c104 (claude), 2026-12-20 13:38:27

# 0x141148280 (map<unsigned int, Record_141148190>::insert(pair) -> {node, inserted}; node 0x100 bytes, value copy-constructed by 0x141148190)

Same family and same last difference as 0x140D1B660 (see its NOTES): static noinline 0x1400B0EC0/0x1400BD060, C++17,
Exists tail. Left: result pointer in r14 and slot in r15 in ours, swapped in the original. Tried: constructor-built
results, std::pair, ppSlot initialised to null, declaration order, the node insertion as an inline helper.
