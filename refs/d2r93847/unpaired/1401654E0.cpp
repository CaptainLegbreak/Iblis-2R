// UnitInspector.cpp: destructor of a blz vector of 0x30-byte entries, each owning a heap buffer (+0x00, capacity
// +0x10; freed unless not owned): destroys the entries, then frees its own buffer and clears the pointer.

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

struct sub_00000001401654E0_Entry
{
    void* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10
    char aBuffer[0x18];                                // +0x18

    ~sub_00000001401654E0_Entry()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
        }
    }
};

struct sub_00000001401654E0_Vector
{
    sub_00000001401654E0_Entry* pData;                 // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10

    ~sub_00000001401654E0_Vector();
};

// 0x00000001401654E0
sub_00000001401654E0_Vector::~sub_00000001401654E0_Vector()
{
    sub_00000001401654E0_Entry* pEnd = pData + nSize;
    for (sub_00000001401654E0_Entry* pEntry = pData; pEntry != pEnd; ++pEntry)
    {
        pEntry->~sub_00000001401654E0_Entry();
    }
    if (nCapacity >= 0)
    {
        void* pMemory = pData;
        DamageAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pMemory);
        pData = nullptr;
    }
}
