
## 2r-l33k (claude), 2026-12-23 22:18:52Z

# 0x1403A8210 PLRSAVE2_InitializeStats (lane 2r-l33k)

Codex body adapted; the control flow and every call match. Remaining diff is register allocation:
- Original keeps pGame in r13, pClient in r15, zero in ebp (prologue pushes rbx, rbp, r13, r15; frame 0x88).
  Ours spills pGame to [rsp+0x40], keeps pClient in r12, zero in esi (pushes rbx, rsi, r12; frame 0x90),
  then swaps pGame into r13 after the hotkey loop. Size 1526 vs 1484.
- Packet 0x23 (left skill assign, inlined): the original loads dwUnitType into r8d before the owner cmov,
  tests it, then stores r8b into the packet. Every source shape tried either folds the type to 0
  (word store 0x23) or stores it before the test. Shapes tried: explicit `if (type) return`, SendPacketToUnit
  helper, packet-first then check, client ternary first, SendPacket0x23(client, type, ...) with args.
- Facts found: hotkey table at pClient+0x520 (short skill, byte hand, int item, stride 8, 16 entries);
  weapon switch byte at pClient+0x5A0 (no null check); left skill skipped when id == 5; right skill goes
  through open 0x1403B3D90(pUnit, 0, id, flags); next-exp uses g_aDataTables[pGame->nItemsTxtVersion]
  ->pExperienceTxt[level + 1].dwClass[class > 7 ? 0 : class] (9 ints per row).
- walk.py 280 s: 558 -> 498 only with Par_E/wrapper hacks; nothing clean.
