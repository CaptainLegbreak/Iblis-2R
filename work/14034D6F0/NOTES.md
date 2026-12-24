# 14034D6F0

## Round 33 vtable_nbr3 slot selection

- vtable_nbr3 rank 1, table 0x0000000141647C00 section .rdata family D2Game.
- Slot index 18 VA 0x000000014034D6F0 size 703.
- Nearest matched slot 20 VA 0X000000014034DC10 size 706 gap 0.4267%; matched_rank_used=1 (no: nearest matched slot).
- Read matched slots in the same table for the name and arguments, and read the nearest matched neighbour source for style, before building.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If a DIFF lands within 2 bytes with equal instruction count, try the operand-pairing fix from work/scan/NOTES.md. If within 4 bytes with up to 3 instructions missing, write the missing instructions in NOTES.md before stopping.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 33 pre-build facts and result

- Matched slots in table 0x141647C00: slot20 14034DC10 is the nearest matched neighbour (21-byte client packet handler using ItemPosition, 14034CB80-style helper); slot21/22 tiny thunks; slot32 14034FA00 (17-byte packet handler); slot39/40 tiny thunks; slot51/52/55 matched helpers. Target is the same 21-byte packet-handler family, guessed name `sub_000000014034D6F0`.
- Second-nearest qualification: **NOT picked by second-nearest**; vtable_nbr3 matched_rank_used=1 (nearest matched slot 20, gap 0.43%). The 40% / second-nearest rule was not needed for this target.
- Reconstructed: assert nSize==sizeof(Packet_14034D6F0) (21); copy packet; call pGame->tOwned.pObject vtable+0x70; call open helper sub_14034CB80(pGame,pPlayer,&packet,false,&local69,&local71); if result==4 build shared/control block (vtable g_1417324A8, uses/weaks=1, pObject=local71) and Callable (vtable g_141732530) capturing control block, player id, pGame, packet and local69; allocate 0x40 list node (Node_140087070 layout: pPrev,pNext,aKey[8], Function with tagged nWord), link into pGame+0x5808 list; delete raw local71 when not owned.
- Best source: work/14034D6F0/candidate.cpp = best.cpp (volatile Capture temp keeps all capture fields materialized). Real attempt: **DIFF, ours 681/703 bytes (674 after 1 LTCG removed), 161/177 instructions**. Remaining gap: target uses frame-pointer frame 0xf0 and different saved-register/spill slots; target keeps all Capture fields and packet copy in specific rbp slots; our compiler scalar-replaces several registers and uses rsp frame 0xe0. Missing ~16 instructions are prologue/frame/spill moves and some packet/capture reloads. Not within 4 bytes/3 instructions, so no missing-instruction list required.
- No EQUAL; no source audit, claim, submit, or push done.
