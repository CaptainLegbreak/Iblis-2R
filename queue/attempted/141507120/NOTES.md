
## 2r-m19c (claude), 2026-12-22 18:42:46Z

# 0x141507120
Everything but the register of the counter frequency agrees (rcx in the original, r8 here; 18 bytes).
A use without code settles it (`if (nCounter) { _ReadWriteBarrier(); }`), but only at a place after the inlined clock
helper's `return`, where the compiler warns C4702 (unreachable code), so the verifier rejects it. The same use anywhere
the compiler can reach (all positions, one and two uses, on nCounter, nFrequency and tCounter) leaves 6 or more
instructions different, and so do eight spellings of the whole/part arithmetic (STL steady_clock form included).
