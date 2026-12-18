// 0x0000000141337E70  frees the heap storage of the blz vector at +0x18 (unless it uses inline storage)
// D2R-only: the object's destructor, which leaves only its blz vector's (+0x18) deallocation; the allocator is
// Fog's (FOG_GetAllocator), its Free at +0x20, as in the verified 0x1405D2E00.

typedef unsigned long long size_t;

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

struct sub_0000000141337E70_Vector
{
    void* pData;                                       // +0x00
    size_t nSize;                                      // +0x08
    size_t nCapacity : 63;                             // +0x10
    size_t bInline : 1;

    __forceinline ~sub_0000000141337E70_Vector()
    {
        if (!bInline)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct sub_0000000141337E70_Object
{
    char _unk0x00[0x18];
    sub_0000000141337E70_Vector tVector;               // +0x18

    ~sub_0000000141337E70_Object();
};

// 0x0000000141337E70
sub_0000000141337E70_Object::~sub_0000000141337E70_Object()
{
}
