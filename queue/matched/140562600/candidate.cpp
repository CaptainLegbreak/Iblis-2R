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

struct RefCount_140528B00;
struct Element_140528B00
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    char pad18[0x60 - 0x18];
    RefCount_140528B00* pRep;               // 0x60 (weak reference)
};
void sub_0000000140528B00(Element_140528B00* pFirst, Element_140528B00* pLast);   // 0x0000000140528B00

struct Vector_140562600
{
    Element_140528B00* pBegin;              // 0x00
    Element_140528B00* pEnd;                // 0x08
    Element_140528B00* pCapacity;           // 0x10
};

// 0x0000000140562600
void sub_0000000140562600(Vector_140562600* pThis, Element_140528B00* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pThis->pBegin)
    {
        sub_0000000140528B00(pThis->pBegin, pThis->pEnd);
        Element_140528B00* pStorage = pThis->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
    }
    pThis->pBegin = pNew;
    _ReadWriteBarrier();
    pThis->pEnd = pNew + nSize;
    pThis->pCapacity = pNew + nCapacity;
}
