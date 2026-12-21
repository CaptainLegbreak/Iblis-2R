
## 2r-uct3 (claude), 2026-12-21 22:37:39Z

# 0x1404B5D90 (chat 2r-uct3)

Random event dispatch: list at (*pArgs)->+0x78 ({int nCount; Event* pEvents} with 12-byte events), D2_ASSERT(pUnit),
SEED_RollRandomNumber % 100 >= 66 fails (signed compare, so a percentage helper returning int), then
SEED_RollLimitedRandomNumber over the count, type > 6 fails, handler table g_1417341C0[7] called with
(pGame, pUnit, pArgs, pEvent).

Best: candidate.cpp (294 vs 306). Not matched:
- The original does not tail-call the handler: it keeps a bool result in bl (`xor bl,bl` at entry, `movzx ebx,al`
  after the call, `movzx eax,bl` at the shared exit). Every return-type mix tried (bool/uchar/int for the handler,
  the function and the local) either tail-calls or adds `test/setne`.
- Register assignment differs (original: pGame rbp, pArgs rdi, high seed rsi; ours one fewer save).
- The assert passes no rdx in the original (dropped argument).
