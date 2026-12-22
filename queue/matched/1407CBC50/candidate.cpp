// iblis: std:c++17
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Heap_1407CBC50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Owner_1407CBC50
{
    char ab000[0x1A8];                      // 0x000
    Heap_1407CBC50 tHeap;                           // 0x1A8
};
Owner_1407CBC50* sub_00000001407C14D0();   // 0x00000001407C14D0
// iblis: differs the same object seen through this vector element

struct Counted_1407CBC50
{
    virtual void Destroy(int nFlags);
    char ab08[0x20];                        // 0x08
    std::atomic<short> nRefs;               // 0x28
};

// A counted pointer.
struct Entry_1407CBC50
{
    Counted_1407CBC50* pObject;                     // 0x00

    Entry_1407CBC50(Entry_1407CBC50&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~Entry_1407CBC50()
    {
        if (Counted_1407CBC50* p = pObject)
        {
            if (p->nRefs.fetch_sub(1) == 1)
            {
                p->Destroy(0);
                Heap_1407CBC50* pHeap = &sub_00000001407C14D0()->tHeap;
                pHeap->Free(p);
            }
        }
    }
};

struct Vector_1407CBC50
{
    Entry_1407CBC50* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_1407CBC50* pNew = (Entry_1407CBC50*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1407CBC50), 0x10);
            Entry_1407CBC50* pOut = pNew;
            Entry_1407CBC50* pEnd = pData + nSize;
            for (Entry_1407CBC50* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1407CBC50(static_cast<Entry_1407CBC50&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1407CBC50* p = pData; p != pEnd; ++p)
                p->~Entry_1407CBC50();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Entry_1407CBC50&& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001407CBC50
void Vector_1407CBC50::PushBack(Entry_1407CBC50&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1407CBC50* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_1407CBC50(static_cast<Entry_1407CBC50&&>(pData[nIndex]));
    else
        new (pTo) Entry_1407CBC50(static_cast<Entry_1407CBC50&&>(tValue));
    ++nSize;
}
