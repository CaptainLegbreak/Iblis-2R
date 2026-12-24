
## 2r-cl07 (claude), 2026-12-22 03:12:13Z

Best try (v3, in candidate): same control flow and stores; 222 bytes against 227 once the assert's dropped message argument is counted.
- The state check is `nState == 1`, else `nState == 3 ? p18 : (nState == 2 && p20)` (an if chain in an inline IsOpen gives the original's branch layout; a switch does not).
- Left: the original copies the hidden result pointer to r9 at entry and keeps the buffer size in rdx and the offset in r8; ours keeps the result in rdx, so its stores lack the REX byte and the entry `mov r9, rdx` is missing.
- Tried without luck: reading the size before the offset, swapped compare, reference offset, 16-bit length local, early-return shape, aggregate return, store order of the result, std::optional of a two-pointer block (C++17; worse, movups copy), an inline buffer helper returning the block (worse).
1404A24C0 is the same function for a smaller buffer (pointer at 0x2F8, size at 0x300).
