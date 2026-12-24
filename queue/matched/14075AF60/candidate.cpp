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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Heap_14075AF60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Owner_14075AF60
{
    char ab000[0x1A8];                      // 0x000
    Heap_14075AF60 tHeap;                           // 0x1A8
};
Owner_14075AF60* sub_0000000140750C80();   // 0x0000000140750C80
// iblis: differs the same object seen through this vector element

struct Counted_14075AF60
{
    virtual void Destroy(int nFlags);
    char ab08[0x20];                        // 0x08
    std::atomic<short> nRefs;               // 0x28
};

// A counted pointer.
struct Entry_14075AF60
{
    Counted_14075AF60* pObject;                     // 0x00

    Entry_14075AF60(Entry_14075AF60&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~Entry_14075AF60()
    {
        if (Counted_14075AF60* p = pObject)
        {
            if (p->nRefs.fetch_sub(1) == 1)
            {
                p->Destroy(0);
                Heap_14075AF60* pHeap = &sub_0000000140750C80()->tHeap;
                pHeap->Free(p);
            }
        }
    }
};

struct Vector_14075AF60
{
    Entry_14075AF60* pData;                         // 0x00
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
            Entry_14075AF60* pNew = (Entry_14075AF60*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14075AF60), 0x10);
            Entry_14075AF60* pOut = pNew;
            Entry_14075AF60* pEnd = pData + nSize;
            for (Entry_14075AF60* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14075AF60(static_cast<Entry_14075AF60&&>(*p));
            pEnd = pData + nSize;
            for (Entry_14075AF60* p = pData; p != pEnd; ++p)
                p->~Entry_14075AF60();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Entry_14075AF60&& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x000000014075AF60
void Vector_14075AF60::PushBack(Entry_14075AF60&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14075AF60* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_14075AF60(static_cast<Entry_14075AF60&&>(pData[nIndex]));
    else
        new (pTo) Entry_14075AF60(static_cast<Entry_14075AF60&&>(tValue));
    ++nSize;
}
