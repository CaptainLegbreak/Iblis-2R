
## 2r-c104 (claude), 2026-12-20 13:31:00

# 0x140D1B660 (set<unsigned char>::insert -> {node, inserted}; same tree code as 0x1408226D0's inline Insert)

candidate.cpp is one register swap from the original: the result pointer lives in rsi and the child slot in r14 in
ours, the other way round in the original (1 byte longer there). Everything else matches, which needed:
- 0x1400B0EC0 (predecessor) and 0x1400BD060 (rebalance) defined in the unit as `static __declspec(noinline)` with
  their verified bodies: LTCG knew they keep r8 (the key pointer) and r11 (the new node) intact.
- `// iblis: std:c++17` for the allocator's slot load order; key at +0x20 (pad after the colour byte).
- One `Exists:` tail ({found node, false}) reached by goto from the three "already there" cases, the insert in
  `if (ppSlot) { ... }`.
Tried: swapping the pFound/ppSlot declarations, brace-initialised results per path, reinterpret_cast this, an inline
helper writing through a result pointer (worse).
