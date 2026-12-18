// Destructor of an object holding two blz vectors (+0x00 and +0x28): members destroyed in reverse order, each
// buffer freed unless its capacity marks it as not owned (top bit set).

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

struct sub_000000014024E340_Vector
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~sub_000000014024E340_Vector()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
        }
    }
};

struct sub_000000014024E340_Object
{
    sub_000000014024E340_Vector tFirst;                // +0x00
    unsigned long long nUnk18;                         // +0x18
    unsigned long long nUnk20;                         // +0x20
    sub_000000014024E340_Vector tSecond;               // +0x28

    ~sub_000000014024E340_Object();
};

// 0x000000014024E340
sub_000000014024E340_Object::~sub_000000014024E340_Object()
{
}
