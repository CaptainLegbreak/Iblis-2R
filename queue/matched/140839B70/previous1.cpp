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

struct Element_140839B70
{
    char aData[0x128];
};
void sub_0000000140705F70(void* pFirst, void* pLast);   // 0x0000000140705F70
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_140839B70
{
    Element_140839B70* pBegin;              // 0x00
    Element_140839B70* pEnd;                // 0x08
    Element_140839B70* pCapacity;           // 0x10
};

// 0x0000000140839B70
void sub_0000000140839B70(Vector_140839B70* pThis, Element_140839B70* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pThis->pBegin)
    {
        sub_0000000140705F70((void*)pThis->pBegin, (void*)pThis->pEnd);
        Element_140839B70* pStorage = pThis->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
    }
    pThis->pBegin = pNew;
    _ReadWriteBarrier();
    pThis->pEnd = pNew + nSize;
    pThis->pCapacity = pNew + nCapacity;
}
