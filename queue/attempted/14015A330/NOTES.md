
## 2r-mkh0 (esk), 2026-12-17 09:23:55

Compatibility: authenticated documented original image; recovered pages excluded by mandatory runner. Canonical declarations from verified090F10/095950/7C4660. Four grounded source probes: ordinary optional127B lacks GS and merged cleanup; explicit storage32/carrier view restores real GS and split cleanup171B (native168). Explicit actual CB6D0 returned pointer as ignored first physical Wait argument emits extra MOV RCX,RAX before Wait. Wait actual8-byte FileTime input is overwritten before read (verified090F10). Uninitialized pointer probe173 discarded; no UB adopted. Remaining gate is ignored first-argument entry contract, not inferred clobbers. No exact claim. Final source honest171B.

## 2r-m14k (claude), 2026-12-22 11:54:57Z

Only mov rcx, rax (argument 0 of 0x140090F10) is extra: the callee spills rcx to its home slot and overwrites the slot before reading it, and the call in the original leaves rcx unset. Call sites: 0x140092CC0+0x46 and this one set nothing in rcx; 0x140090FE0 calls it with its own rcx still in place. It needs 0x140090F10 / argument 0 in the reviewed table. Passing every call's arguments through small forceinline wrappers gave the rest.
