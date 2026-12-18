// Allocates a zeroed 0x20-byte block from the game allocator (0x140A20C80, alignment 0x10). Written from the
// disassembly.

struct D2AllocatorStrc;
struct D2AllocatorVTable
{
    void (*pfUnused)();
    void* (*pfAllocate)(D2AllocatorStrc*, unsigned long long, unsigned long long);
};
struct D2AllocatorStrc { const D2AllocatorVTable* pVTable; };
extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
D2AllocatorStrc* sub_0000000140A20C80();   // 0x0000000140A20C80

// 0x000000014058D3A0
void* sub_000000014058D3A0()
{
    D2AllocatorStrc* pAllocator = sub_0000000140A20C80();
    const auto pfAllocate = pAllocator->pVTable->pfAllocate;
    void* pBlock = pfAllocate(pAllocator, 0x20, 0x10);
    memset(pBlock, 0, 0x20);
    return pBlock;
}
