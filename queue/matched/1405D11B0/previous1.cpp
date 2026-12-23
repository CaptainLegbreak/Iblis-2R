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

struct RefCount_140597430;
struct Element_140597430
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    char pad18[0x60 - 0x18];
    RefCount_140597430* pRep;               // 0x60 (weak reference)
};
void sub_0000000140597430(Element_140597430* pFirst, Element_140597430* pLast);   // 0x0000000140597430

struct Vector_1405D11B0
{
    Element_140597430* pBegin;              // 0x00
    Element_140597430* pEnd;                // 0x08
    Element_140597430* pCapacity;           // 0x10
};

// 0x00000001405D11B0
void sub_00000001405D11B0(Vector_1405D11B0* pThis, Element_140597430* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pThis->pBegin)
    {
        sub_0000000140597430(pThis->pBegin, pThis->pEnd);
        Element_140597430* pStorage = pThis->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
    }
    pThis->pBegin = pNew;
    _ReadWriteBarrier();
    pThis->pEnd = pNew + nSize;
    pThis->pCapacity = pNew + nCapacity;
}
