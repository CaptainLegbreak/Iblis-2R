
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 08:28:26

# 0x140B3FB40

Request completion: looks up a key in the owner's context table (0x140B616D0 on context+0xF0), calls the request's callback (+0x08) with its user data (+0x10) and the converted result (0x140B31BB0), then under the owner's SRW lock (+0xA0) hands the request to the list at +0x08 (0x140BC8180), ending in a tail jump to ReleaseSRWLockExclusive. The original loads the callback into r8 before calling the leaf 0x140B31BB0 and calls `r8` after it: LTCG's interprocedural register allocation knew the leaf keeps r8. Plain /O2 must reload it (`call [rsi+8]`), so the bytes can't match without LTCG. Ours also missed the tail jump and used rbx for the owner where the original uses rdi; both are secondary.
