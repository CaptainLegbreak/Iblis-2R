
## 2r-mid1 (claude), 2026-12-21 12:31:51Z

# 140D5E210

Best source is in candidate.cpp. It compiles to 146 bytes; the original is 162 bytes.

All instructions, registers, and tail call match except the early probe. The original builds a branchless boolean for `pP2 == nullptr || pP2->nValue == 0` (`sete dl`, `mov edx,1`, `test dl,dl`, `jne`). Our compiler folds every equivalent source form into direct `je` branches.

Tried: bool locals, ternaries, inline helper functions, nested ifs, combined conditions, and int flags. All compile to 146 bytes.
