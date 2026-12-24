
## 2r-l34k (claude), 2026-12-24 03:24:30Z

# 1404078E0

Run 1 table 0x14164C9F8 (D2Game), slot 157. Slot i maps to SKILLS_SrvDo{i+1:03d}; nearest matched slot 156 is 140405EF0 (size 723, within 30% of target size 709). Signature in this table is `int(D2GameStrc*, D2UnitStrc*, int nSkillId, int nSkillLevel)`. Guess: SKILLS_SrvDo158 server skill handler.

Facts from matched 140405EF0: D2Game +0x106 version; D2Unit +0x38 path with +0x70 target, +0x124 flagEx, +0x12C owner GUID, +0x100 skill list; g_aDataTables +0x1160 missile count; D2SkillsTxt from 140067390 with state at +0xa0; D2MonsterData/AiControl owner helpers from 1402EF1F0/DC0; allocator g_141C1BEE0 Free slot +0x20.

Result: 5 match attempts, best DIFF; target 709 bytes, 191 instructions. Best raw candidate 715/709 bytes (694/709 after 3 LTCG dropped-argument removals) and 188/191 instructions in attempt 1; attempt 5 source is 727 raw bytes / 706 stripped, 191 instructions. Remaining gaps: target has a redundant second pMonsterData null test and a mov rbx,rdi before LeaveOwner, plus different register choice for the pControl pointer.

## Round 27 slot selection

- Ranked list: slot rank 5 (unique-target selection), table 0x000000014164C9F8 section .rdata family D2Game.
- Slot index 157 VA 0x0X00000001404078E0 size 709.
- Nearest matched slot 156 VA 0X0000000140405EF0 size 723 gap 1.9746%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- If EQUAL, run the source audit before submission: same register set on entry, same byte/mask setup, same default values as the original.


## Round 27 result

- Re-read matched slots 150-165 in table 0x14164C9F8: slot 156 is matched 140405EF0 (`SKILLS_SrvDo157` style), slot 155 140408BE0, slot 153 140406590, slot 161 14040B2B0; table slot i maps to SKILLS_SrvDo{i+1:03d}, so guessed name remains `SKILLS_SrvDo158` with signature `int(D2GameStrc*, D2UnitStrc*, int nSkillId, int nSkillLevel)`.
- Copied nearest matched neighbour queue/matched/140405EF0/candidate.cpp style (D2Game version, D2Unit +0x38 path, +0x124 flagEx, owner/control helpers, tables +0x2d0 states).
- Found the source audit issue in the old candidate: target reads `pUnit->dwOwnerGUID` at +0x12c (`mov eax,[rbp+0x12c]`) for sub_1404072D0, not `pTarget->dwOwnerGUID`; fixed in test1/candidate.
- Remaining target shape: target pControl uses rdx (ours rax/rcx), target has a redundant `test rax,rax; je` after the flags-&2 branch (ours folds it), target saves `mov rbx,rdi` and uses rbx in LeaveOwner (ours uses rdi), and target has no loop-alignment nop. Tried if/else, helper, union, switch, bit-cast, local pointer and `_ReadWriteBarrier` forms; compiler normalizes back to the same 727/706-byte shape.
- Five new real attempts (plus scratch experiments): best new raw 718/709 bytes, 697/709 after 3 LTCG dropped-argument setup removals, 189/191 instructions (v2, DIFF); final candidate is test1 at 727/709 raw, 706/709 stripped, 192/191 instructions (DIFF). Prior Round 26 best 715/709, 188/191 still stands.
- No EQUAL, so no source audit and no submission.

2r-l34k: 11 lines left (best source kept): pControl should live in rdx (ours rax/rcx, +0xE8..+0xF9), and the image keeps `mov rbx, rdi` for LeaveOwner's copy of the unit
(+0x198, used at +0x1DE and +0x1E1). Fixed on the way: the owner's GUID is read from the unit, `pUnit->dwOwnerGUID`; the monster data goes through one getter for the flag and the index test.
About 830 variants (control getters, LeaveOwner copies, one-member structs, lambdas) and a 5-minute random walk didn't move these two.
