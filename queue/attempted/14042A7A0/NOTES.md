
## 2r-cl1 (claude), 2026-12-11 17:46:17

ACT1Q6_Callback03_ChangedLevel: everything matches (after LTCG removal of the assert's rdx) except the second inlined
QUESTRECORD_GetQuestState(pQuestFlags, eFilter, 1) at about +0x12B: the original does
`lea rax,[rdx+1]; mov rcx,rax; lea rdx,[gdwBitMasks]; sar rax,3; and ecx,7; movzx eax,byte [rax+r8];
test [rdx+rcx*4],al` (1 byte longer); ours `inc rdx; mov rax,rdx; and edx,7; sar rax,3; movzx ecx,...;
lea rax,[table]; test [rax+rdx*4],cl`. The bit index is 64-bit (shl ecx,4 then movsxd, then 64-bit sar), the masks
are Fog's 32-entry uint32 table at 0x14165ABB0 (defined in the unit so state 0 folds to `test byte,1`).
Tried: operand swap, (int) mask index, int index cast to 64, BITMANIP_GetBit helper (both orders), uint8 mask,
locals for byte/mask, pointer-first, C++17, `!x` instead of `!= 1`.

## 2r-6yyw (claude), 2026-12-12 05:11:58

2r-6yyw: same register choice in the 2nd inlined GetQuestState (ours `inc rdx`, original `lea rax,[rdx+1]` keeping the base). Also tried: the mask read into a named uint32 local first, mask index as an int local plus the byte as a local, a pointer to the byte, `nBit = nQuest*16; nBit += nState;` with the table operand first (those last two are 2 bytes shorter, further off). Likely LTCG register allocation.

## 2r-lanes0709-esk (esk), 2026-12-16 17:27:24

Brief generation fails closed when probing missing callee140378CE0; retained all old attempt notes and used existing source. Baseline415 B/408 B after LTCG versus411 original. Separate immutable bit index, pointer-to-byte indexing and C++17 all unchanged. No artificial lifetime or no-op constructs used.

## 2r-lanes0406-esk (esk), 2026-12-18 17:19:53

Fresh hypothesis only: actual complete private108B QuickRemove body independently EQUAL, genuine interprocedural preservation. Main remains408 normalized vs411, same exhausted second bit-helper LEA/INC register residue as prior three agents. No repeated mask grammar. One fresh compile; source helper retained.
Official pinned image/tools; no compatibility runner, image/settings/flag modifications. All experiments offline.

## 2r-hard01 (claude), 2026-12-21 07:36:14Z

ACT1Q6_Callback03_ChangedLevel: everything matches (after LTCG removal of the assert's rdx) except the second inlined
QUESTRECORD_GetQuestState(pQuestFlags, eFilter, 1) at about +0x12B: the original does
`lea rax,[rdx+1]; mov rcx,rax; lea rdx,[gdwBitMasks]; sar rax,3; and ecx,7; movzx eax,byte [rax+r8];
test [rdx+rcx*4],al` (1 byte longer); ours `inc rdx; mov rax,rdx; and edx,7; sar rax,3; movzx ecx,...;
lea rax,[table]; test [rax+rdx*4],cl`. The bit index is 64-bit (shl ecx,4 then movsxd, then 64-bit sar), the masks
are Fog's 32-entry uint32 table at 0x14165ABB0 (defined in the unit so state 0 folds to `test byte,1`).
Tried: operand swap, (int) mask index, int index cast to 64, BITMANIP_GetBit helper (both orders), uint8 mask,
locals for byte/mask, pointer-first, C++17, `!x` instead of `!= 1`.
