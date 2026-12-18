// ProcessGameLoadBVT.cpp: scalar deleting destructor of a 0x58-byte BVT step holding blz vectors at +0x08 and +0x30.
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

struct sub_0000000140250620_Vector
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~sub_0000000140250620_Vector()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
        }
    }
};

struct sub_0000000140250620_Step
{
    void* pUnk00;                                      // +0x00
    sub_0000000140250620_Vector tFirst;                // +0x08
    unsigned long long nUnk20;                         // +0x20
    unsigned long long nUnk28;                         // +0x28
    sub_0000000140250620_Vector tSecond;               // +0x30
    unsigned long long nUnk48;                         // +0x48
    unsigned long long nUnk50;                         // +0x50
};

// 0x0000000140250620
sub_0000000140250620_Step* sub_0000000140250620(sub_0000000140250620_Step* pStep, unsigned int nFlags)
{
    pStep->~sub_0000000140250620_Step();
    if (nFlags & 1)
    {
        operator delete(pStep, 0x58);
    }
    return pStep;
}
