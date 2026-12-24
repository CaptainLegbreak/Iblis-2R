
## 2r-c104 (claude), 2026-12-20 13:38:27

# 0x1410C3C40 (map<unsigned int, Record_1410C3B50>::insert(pair) -> {node, inserted}; node 0x100 bytes, value copy-constructed by 0x1410C3B50)

Same family and same last difference as 0x140C98990 (see its NOTES): static noinline 0x1400A00B0/0x1400A60F0, C++17,
Exists tail. Left: result pointer in r14 and slot in r15 in ours, swapped in the original. Tried: constructor-built
results, std::pair, ppSlot initialised to null, declaration order, the node insertion as an inline helper.
