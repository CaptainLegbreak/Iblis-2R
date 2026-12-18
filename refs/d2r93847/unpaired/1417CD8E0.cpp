// Frees the block through the global allocator (vtable slot +0x20).

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);                    // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

// 0x00000001417CD8E0
void sub_00000001417CD8E0(void* pUnused, void* pBlock)
{
    DamageAllocator* pAllocator = FOG_GetAllocator();
    pAllocator->pVTable->pfFree(pAllocator, pBlock);
}
