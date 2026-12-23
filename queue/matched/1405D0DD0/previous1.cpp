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

struct Element_1405971E0
{
    void* pData;            // 0x00
    unsigned long long nCount;
    long long nCapacity;    // 0x10, negative: storage not owned
    char _unk0x18[0x58];
};
void sub_00000001405971E0(Element_1405971E0* pFirst, Element_1405971E0* pLast);   // 0x00000001405971E0

struct Vector_1405D0DD0
{
    Element_1405971E0* pBegin;              // 0x00
    Element_1405971E0* pEnd;                // 0x08
    Element_1405971E0* pCapacity;           // 0x10
};

// 0x00000001405D0DD0
void sub_00000001405D0DD0(Vector_1405D0DD0* pThis, Element_1405971E0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pThis->pBegin)
    {
        sub_00000001405971E0(pThis->pBegin, pThis->pEnd);
        Element_1405971E0* pStorage = pThis->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
    }
    pThis->pBegin = pNew;
    _ReadWriteBarrier();
    pThis->pEnd = pNew + nSize;
    pThis->pCapacity = pNew + nCapacity;
}
