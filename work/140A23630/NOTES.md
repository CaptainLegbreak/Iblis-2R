# 140A23630

## Round 27 slot selection

- Ranked list: slot rank 9 (unique-target selection), table 0x0000000141766DE0 section .rdata family Game/unknown.
- Slot index 94 VA 0x0X0000000140A23630 size 644.
- Nearest matched slot 95 VA 0X0000000140A23AE0 size 621 gap 3.5714%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- If EQUAL, run the source audit before submission: same register set on entry, same byte/mask setup, same default values as the original.


## Round 27 result

- Name/args from table 0x141766DE0 matched pm_dx12 slots and target strings: guessed `pm_dx12::Device_0000000140A23630::CreateBuffer(const BufferDesc*, unsigned char nState, Buffer**)`; nearest matched neighbour 140A23AE0 is `pm_dx12::Device_0000000140A31210::CreateBufferView`, and the helper style follows the same Guard/Allocator/Residency pattern. Matched slots in the same table include CreateBufferView 140A23AE0, CreateConstantBufferView 140A23D50, CreateHeap 140A24DA0, CreateTexture 140A29460.
- Target size: 644 bytes, 157 instructions.
- Best: DIFF, 648/644 bytes, 157/157 instructions. Final candidate/best uses the closest build; 5 real attempts logged in tries.json (two 648-byte variants and three later variants, best 648/644).
- Blocker: target reads `GetResourceAllocationInfo` with member-call ABI (this in rcx, hidden return in rdx, visibleMask r8, numDescs r9, desc on stack) and has tHeap at rsp+0x50, tDesc at rsp+0x68, allocation temp at rsp+0xa0. The pVtbl/function-pointer form uses the free-function hidden-return ABI, while the virtual-interface/pOut variants either move the temp stack slot or add a frame pointer; the 648-byte variant matches the prologue through +0x35 but swaps pDesc/nState (rdi/rbx) and differs in local stack slot ordering. No EQUAL, so no source audit and no submission.
