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

struct Element_1405D0FA0
{
    char aData[0x328];
};
struct Record;
void sub_0000000140597240(Record*first,Record*last);   // 0x0000000140597240

struct Vector_1405D0FA0
{
    Element_1405D0FA0* pBegin;              // 0x00
    Element_1405D0FA0* pEnd;                // 0x08
    Element_1405D0FA0* pCapacity;           // 0x10
};

// 0x00000001405D0FA0
void sub_00000001405D0FA0(Vector_1405D0FA0* pThis, Element_1405D0FA0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pThis->pBegin)
    {
        sub_0000000140597240((Record*)pThis->pBegin, (Record*)pThis->pEnd);
        Element_1405D0FA0* pStorage = pThis->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
    }
    pThis->pBegin = pNew;
    _ReadWriteBarrier();
    pThis->pEnd = pNew + nSize;
    pThis->pCapacity = pNew + nCapacity;
}
