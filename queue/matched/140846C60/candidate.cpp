// Replaces the vector's storage: destroys and frees the old elements, then points it at the new array with the
// given size and capacity.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140846C60
{
    char aData[0x290];
};
void sub_0000000140548600(void* pFirst, void* pLast);   // 0x0000000140548600
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_140846C60
{
    Element_140846C60* pBegin;              // 0x00
    Element_140846C60* pEnd;                // 0x08
    Element_140846C60* pCapacity;           // 0x10
};

// 0x0000000140846C60
void sub_0000000140846C60(Vector_140846C60* pThis, Element_140846C60* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pThis->pBegin)
    {
        sub_0000000140548600((void*)pThis->pBegin, (void*)pThis->pEnd);
        Element_140846C60* pStorage = pThis->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
    }
    pThis->pBegin = pNew;
    _ReadWriteBarrier();
    pThis->pEnd = pNew + nSize;
    pThis->pCapacity = pNew + nCapacity;
}
