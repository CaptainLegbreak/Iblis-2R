// Frees a pair-owning block: its buffer (+0x00) and then the block itself, both through the Fog allocator. Written
// from the disassembly.

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct sub_00000001403E36E0_Block
{
    void* pBuffer;                                   // +0x00
};

// 0x00000001403E36E0
void sub_00000001403E36E0(void* pUnused, sub_00000001403E36E0_Block* pBlock)
{
    if (pBlock)
    {
        DamageAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pBlock->pBuffer);
        pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pBlock);
    }
}
