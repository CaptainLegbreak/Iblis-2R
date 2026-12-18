// MonsterMode.cpp: allocates a zeroed 0x30-byte block from the game allocator (0x140A20C80, alignment 0x10) under the
// pool lock (0x140A20BB0). Written from the disassembly.

struct D2AllocatorStrc;
struct D2AllocatorVTable
{
    void (*pfUnused)();
    void* (*pfAllocate)(D2AllocatorStrc*, unsigned long long, unsigned long long);
};
struct D2AllocatorStrc { const D2AllocatorVTable* pVTable; };
extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
void sub_0000000140A20BB0();   // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80();   // 0x0000000140A20C80

// 0x00000001404473B0
void* sub_00000001404473B0()
{
    sub_0000000140A20BB0();
    D2AllocatorStrc* pAllocator = sub_0000000140A20C80();
    const auto pfAllocate = pAllocator->pVTable->pfAllocate;
    void* pBlock = pfAllocate(pAllocator, 0x30, 0x10);
    memset(pBlock, 0, 0x30);
    return pBlock;
}
