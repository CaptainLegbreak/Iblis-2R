
## 2r-l36k (claude), 2026-12-23 21:49:35Z

# 0x14037AFA0 SUNITINACTIVE_RestoreInactiveUnits (chat 2r-l36k)

candidate.cpp (logged) has every instruction and the right frame (0x70); what is left is register allocation and three
small idioms. Built from Codex plus the verified SUnitInactive siblings (0x14037ACD0 free, 0x14037C520 list nodes,
0x14037AD50 item restore).

Shape: RestoreInactiveMonsters call; TakeInactiveListNode inlined (act from level, room coords copied 16 bytes, sorted
list at pGame+0x1B0, unlink, free); items loop (restore when frame is 0 or >= game frame, free each); units loop:
flag 0x100 -> server unit lookup (type 5 uses the list at pGame+0x3630, else 0x140377260), SUNIT_Restore, flags |= 0x10,
type 0: assert mode 17 + anim 17, type 2: object data InteractType; else CreatePresetUnit (8th arg is not set in the
original: LTCG drops it, not yet in build/ltcg_dropped_args.json) then the type-2 object block (shrine event 5 + shrine
record at tables+0x19E8 size 0x1C, regenerating objects with mode 0/1/2 from parm 0x13C & 0x7F and event 2 repeats).

Needed: room-coords local declared as a 32-byte struct but only 16 bytes copied (gives the 0x70 frame); shrine frame as
`nFrame > game ? nFrame : game + 1` passed straight to EVENT_SetEvent; charges as
`(unsigned char)(nSteps < 1 ? nSteps : 1) + pNode->nInteractType`; Codex's do/while event loop.

Left: (1) the original keeps pUnit = 0 in rbx at the loop top and tests rbx after CreatePresetUnit; ours tests rax.
(2) ours knows nType == 2 inside the object block (`lea r8d,[rbp+3]` for 5, `cmp [rbx], ebp`); the original uses
constants and reuses ebp for the charges, which swaps ebp/r14 for the rest. (3) mode: original `xor edx; test bpl;
sete dl; inc edx`, ours `neg al; sbb; add 2` for every form tried. (4) loop counter 64-bit (`sub rbp,1`) in the
original. (5) [rsp+0x38] set for CreatePresetUnit's dropped 8th argument.
