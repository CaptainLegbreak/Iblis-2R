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

struct Element_1405288B0
{
    void* pData;            // 0x00
    unsigned long long nCount;
    long long nCapacity;    // 0x10, negative: storage not owned
    char _unk0x18[0x58];
};
void sub_00000001405288B0(Element_1405288B0* pFirst, Element_1405288B0* pLast);   // 0x00000001405288B0

struct Vector_140562220
{
    Element_1405288B0* pBegin;              // 0x00
    Element_1405288B0* pEnd;                // 0x08
    Element_1405288B0* pCapacity;           // 0x10
};

// 0x0000000140562220
void sub_0000000140562220(Vector_140562220* pThis, Element_1405288B0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pThis->pBegin)
    {
        sub_00000001405288B0(pThis->pBegin, pThis->pEnd);
        Element_1405288B0* pStorage = pThis->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
    }
    pThis->pBegin = pNew;
    _ReadWriteBarrier();
    pThis->pEnd = pNew + nSize;
    pThis->pCapacity = pNew + nCapacity;
}
