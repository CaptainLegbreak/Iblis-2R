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

struct Element_1405623F0
{
    char aData[0x328];
};
struct Record;
void sub_0000000140528910(Record*first,Record*last);   // 0x0000000140528910

struct Vector_1405623F0
{
    Element_1405623F0* pBegin;              // 0x00
    Element_1405623F0* pEnd;                // 0x08
    Element_1405623F0* pCapacity;           // 0x10
};

// 0x00000001405623F0
void sub_00000001405623F0(Vector_1405623F0* pThis, Element_1405623F0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pThis->pBegin)
    {
        sub_0000000140528910((Record*)pThis->pBegin, (Record*)pThis->pEnd);
        Element_1405623F0* pStorage = pThis->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
    }
    pThis->pBegin = pNew;
    _ReadWriteBarrier();
    pThis->pEnd = pNew + nSize;
    pThis->pCapacity = pNew + nCapacity;
}
