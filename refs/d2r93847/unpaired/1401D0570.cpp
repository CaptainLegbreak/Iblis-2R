// Destructor of a DebugPanel object whose only non-trivial member is the blz vector at +0x1FA8: frees the buffer
// unless its capacity marks it as not owned (top bit set).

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

struct sub_00000001401D0570_Vector
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~sub_00000001401D0570_Vector()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
        }
    }
};

struct sub_00000001401D0570_Object
{
    unsigned char _unk0x0000[0x1FA8];
    sub_00000001401D0570_Vector tVector;

    ~sub_00000001401D0570_Object();
};

// 0x00000001401D0570
sub_00000001401D0570_Object::~sub_00000001401D0570_Object()
{
}
