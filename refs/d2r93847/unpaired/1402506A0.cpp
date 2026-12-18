// ProcessGameLoadBVT.cpp: scalar deleting destructor of a 0x30-byte BVT step holding a blz vector at +0x08.
// A compiler-made function, written as a plain function with the same body.

typedef unsigned long long size_t;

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
void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0

struct sub_00000001402506A0_Vector
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~sub_00000001402506A0_Vector()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
        }
    }
};

struct sub_00000001402506A0_Step
{
    void* pUnk00;                                      // +0x00
    sub_00000001402506A0_Vector tVector;               // +0x08
    unsigned long long nUnk20;                         // +0x20
    unsigned long long nUnk28;                         // +0x28
};

// 0x00000001402506A0
sub_00000001402506A0_Step* sub_00000001402506A0(sub_00000001402506A0_Step* pStep, unsigned int nFlags)
{
    pStep->~sub_00000001402506A0_Step();
    if (nFlags & 1)
    {
        operator delete(pStep, 0x30);
    }
    return pStep;
}
