
## 2r-cl1 (claude), 2026-12-11 17:46:17

ACT1Q6_Callback03_ChangedLevel: everything matches (after LTCG removal of the assert's rdx) except the second inlined
QUESTRECORD_GetQuestState(pQuestFlags, eFilter, 1) at about +0x12B: the original does
`lea rax,[rdx+1]; mov rcx,rax; lea rdx,[gdwBitMasks]; sar rax,3; and ecx,7; movzx eax,byte [rax+r8];
test [rdx+rcx*4],al` (1 byte longer); ours `inc rdx; mov rax,rdx; and edx,7; sar rax,3; movzx ecx,...;
lea rax,[table]; test [rax+rdx*4],cl`. The bit index is 64-bit (shl ecx,4 then movsxd, then 64-bit sar), the masks
are Fog's 32-entry uint32 table at 0x14165ABB0 (defined in the unit so state 0 folds to `test byte,1`).
Tried: operand swap, (int) mask index, int index cast to 64, BITMANIP_GetBit helper (both orders), uint8 mask,
locals for byte/mask, pointer-first, C++17, `!x` instead of `!= 1`.
