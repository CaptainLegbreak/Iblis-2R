
## 2r-uct3 (claude), 2026-12-22 19:17:55Z

best.cpp: whole flow known, 376 of 380 bytes. Dims::Count() written as the loop over aSize[3] (docs, "Element count of a small fixed-size array")
gave the lea ebp,[r10*4]. Left:
1. the first product loads all three sizes into registers first (`mov eax,[8]; mov ecx,[4]; mov r10d,[0]; imul; imul`), ours folds two loads;
2. arguments 5 and 6 of 0x1410BE920 are both loaded before either is stored (pArg6 in r10), ours loads and stores one after the other;
3. the null result stands inline (`test; jne; mov [rdi],rax; jmp end`), ours moves it to the end.
Tried without effect: noalias on both callees, C++17, a counted-reference class with a hidden result, an inline wrapper for the last call,
Count() once or twice, the allocation helper with an early return. 0x1410BE920 (open) has the same shape.
