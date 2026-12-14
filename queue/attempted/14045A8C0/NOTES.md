
## 2r-8hy5 (claude), 2026-12-14 10:04:28

# 0x14045A8C0

Instructions and blocks match; only the saved-register choice differs (15 bytes): the original keeps pContext (r9) in rsi and the flag byte in rbp, ours swaps them. Tried bool and unsigned char for the flag. Register permutation family. Note: the tree declares sub_1403AEE60 as (pGame, pUnit), but this caller passes four arguments and the callee reads r8d, so best.cpp carries a "differs" note on it.
