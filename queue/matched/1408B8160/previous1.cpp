// Replaces the vector's storage: destroys and frees the old elements, then points it at the new array with the
// given size and capacity.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408B8160
{
    char aData[0x290];
};
void sub_00000001405B70D0(void* pFirst, void* pLast);   // 0x00000001405B70D0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_1408B8160
{
    Element_1408B8160* pBegin;              // 0x00
    Element_1408B8160* pEnd;                // 0x08
    Element_1408B8160* pCapacity;           // 0x10
};

// 0x00000001408B8160
void sub_00000001408B8160(Vector_1408B8160* pThis, Element_1408B8160* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pThis->pBegin)
    {
        sub_00000001405B70D0((void*)pThis->pBegin, (void*)pThis->pEnd);
        Element_1408B8160* pStorage = pThis->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
    }
    pThis->pBegin = pNew;
    _ReadWriteBarrier();
    pThis->pEnd = pNew + nSize;
    pThis->pCapacity = pNew + nCapacity;
}
