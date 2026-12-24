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

struct Element_140562740
{
    char aData[0x6A0];
};
void sub_0000000140528B80(void* pFirst, void* pLast);   // 0x0000000140528B80
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Vector_140562740
{
    Element_140562740* pBegin;              // 0x00
    Element_140562740* pEnd;                // 0x08
    Element_140562740* pCapacity;           // 0x10
};

// 0x0000000140562740
void sub_0000000140562740(Vector_140562740* pThis, Element_140562740* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pThis->pBegin)
    {
        sub_0000000140528B80(pThis->pBegin, pThis->pEnd);
        Element_140562740* pStorage = pThis->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
    }
    pThis->pBegin = pNew;
    _ReadWriteBarrier();
    pThis->pEnd = pNew + nSize;
    pThis->pCapacity = pNew + nCapacity;
}
