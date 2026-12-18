// Destructor of an object holding a blz heap buffer at +0x8 (pointer, size, capacity; the capacity's sign bit marks
// a buffer it does not own), freed through the Fog allocator. Written from the disassembly.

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

struct sub_00000001419CDB80_Buffer
{
    void* pData;                                     // +0x00
    unsigned long long nSize;                        // +0x08
    long long nCapacity;                             // +0x10

    ~sub_00000001419CDB80_Buffer()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
        }
    }
};

struct sub_00000001419CDB80_Object
{
    char _unk0x00[0x8];
    sub_00000001419CDB80_Buffer tBuffer;                    // +0x8

    ~sub_00000001419CDB80_Object();
};

// 0x00000001419CDB80
sub_00000001419CDB80_Object::~sub_00000001419CDB80_Object()
{
}
