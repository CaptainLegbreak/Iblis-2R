// 0x000000014151FB70  blz::vector growth allocation
// D2R-only (loot filter): for a blz::vector of 88-byte entries, sets the capacity to at least n and half again the
// current one (63-bit field, the top bit kept) and allocates that many entries (align 16) from the engine allocator.

using Size = unsigned long long;

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void* pReserved0;
    void* (*pfAlloc)(DamageAllocator* pAllocator, Size nSize, Size nAlignment);   // +0x08
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

struct D2LootFilterEntryStrc
{
    unsigned char aData[0x58];
};

struct D2LootFilterEntryVector
{
    D2LootFilterEntryStrc* pData;                    // +0x00
    Size nSize;                                      // +0x08
    Size nCapacity : 63;                             // +0x10
    Size bNotOwned : 1;

    D2LootFilterEntryStrc* AllocateForGrowth(Size n);
};

// 0x000000014151FB70
D2LootFilterEntryStrc* D2LootFilterEntryVector::AllocateForGrowth(Size n)
{
    const Size nGrowth = nCapacity + (nCapacity >> 1);
    const Size nNewCapacity = nGrowth < n ? n : nGrowth;
    nCapacity = nNewCapacity;
    DamageAllocator* pAllocator = FOG_GetAllocator();
    auto pfnAlloc = pAllocator->pVTable->pfAlloc;
    return static_cast<D2LootFilterEntryStrc*>(pfnAlloc(pAllocator, nNewCapacity * sizeof(D2LootFilterEntryStrc), 16));
}
