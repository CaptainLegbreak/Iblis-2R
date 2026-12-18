// Runs 0x140FA78C0 on the object, then frees its blz heap buffer (pointer +0x10, capacity +0x20; the capacity's
// sign bit marks a buffer it does not own) through the Fog allocator. Written from the disassembly.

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

struct sub_0000000140FA7760_Buffer
{
    void* pData;                                     // +0x00
    unsigned long long nSize;                        // +0x08
    long long nCapacity;                             // +0x10

    ~sub_0000000140FA7760_Buffer()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
        }
    }
};

struct sub_0000000140FA7760_Object
{
    char _unk0x00[0x10];
    sub_0000000140FA7760_Buffer tBuffer;             // +0x10

    ~sub_0000000140FA7760_Object();
};

void sub_0000000140FA78C0(sub_0000000140FA7760_Object* pObject);   // 0x0000000140FA78C0

// 0x0000000140FA7760
sub_0000000140FA7760_Object::~sub_0000000140FA7760_Object()
{
    sub_0000000140FA78C0(this);
}
