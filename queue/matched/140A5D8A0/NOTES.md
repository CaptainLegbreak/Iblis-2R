# 140A5D8A0

## Round 29 slot selection

- Ranked list rank 16, table 0x0000000141766630 section .rdata family Game/unknown.
- Slot index 9 VA 0x0000000140A5D8A0 size 456.
- Nearest matched slot 8 VA 0X0000000140A35F40 size 416 gap 8.7719%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 29 pre-build facts

- Matched slots in table 0x141766630 slot 8 is 140A35F40 (registry lock/guard style), slot 6 140A368B0 Get, slot 0 140A22140 destructor; all are pm_dx12 helpers with SRW lock and matched callee style. Target strings are "pm_dx12::CmdQueue::Present", "Reset Command Allocator Failed", "Reset Command List Failed", "Present Failed".
- Nearest matched neighbour style copied: 140A35F40 uses `_RTL_SRWLOCK` and a lock guard with Acquire/ReleaseSRWLockExclusive; 140A39340 (matched callee) gives the ErrorInfo type, CmdQueue layout, FlushInternal call ABI and sub_140A15620 error call. 140A222E0 gives error result conversion; 140A19500 gives Instance::Present; 140A48820 gives PresentInfo/Frame shape.
- Target signature: `ErrorInfo (CmdQueue* pThis, Frame* pFrame)` with sret in rdx: this=rcx/rdi, sret=rdx/rsi, pFrame=r8/rbp. Lock at this+0x28; pDevice at this+0x20; presenter pointer at this+0xb8. Frame: PresentInfo at +0x08, field +0x10, object +0x28, flag +0x58, pCommandList +0x98, index +0xa0, count +0xa4, entries at +0xb0 with size 0x110, field at entry+0x00 and allocator at entry+0x100.

## Round 29 result

- Guessed name: `pm_dx12::CmdQueue::Present`, signature `ErrorInfo (CmdQueue* this, Frame* pFrame)` with sret in rdx.
- Target: 456 bytes, target instructions counted from BRIEF (see log). Best candidate: 469 bytes (DIFF, 13 bytes over) after matching target rollback/register layout; real attempts used 3 of 5 (one compile error, two DIFF). Scratch variants tested lock guard, single result variable, fallback return forms, lambda error helper, explicit lock pointer, and orderings; scratch recorded nothing.
- Best source: `best.cpp` / `candidate.cpp` has main path, error merging, lock guard with rbx pointer, target register roles (rdi=this, rsi=sret, rbp=pFrame), stack slots at rsp+0x50, and target main epilogue layout. Remaining gap: fallback zero/error returns are compiled as a separate epilogue instead of sharing the main guard release/zero block, and fallback Present temp is at rsp+0x68 instead of rsp+0x50; this accounts for about 13 bytes. No EQUAL, so no source audit, claim, or submission.
