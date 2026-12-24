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

struct Counted_140875740
{
    char ab0000[0x4688];                    // 0x0000
    std::atomic<long> nRefs;                // 0x4688
};

// A counted pointer.
struct Entry_140875740
{
    Counted_140875740* pObject;                     // 0x00

    Entry_140875740(const Entry_140875740& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            ++pObject->nRefs;
    }
    Entry_140875740(Entry_140875740&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~Entry_140875740();   // 0x000000014011F490
};

struct Vector_140875740
{
    Entry_140875740* pData;                         // 0x00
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
            Entry_140875740* pNew = (Entry_140875740*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140875740), 0x10);
            Entry_140875740* pOut = pNew;
            Entry_140875740* pEnd = pData + nSize;
            for (Entry_140875740* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140875740(static_cast<Entry_140875740&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140875740* p = pData; p != pEnd; ++p)
                p->~Entry_140875740();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_140875740& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000140875740
void Vector_140875740::PushBack(const Entry_140875740& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    if (nIndex < nSize)
        new (pData + nSize) Entry_140875740(pData[nIndex]);
    else
        new (pData + nSize) Entry_140875740(tValue);
    ++nSize;
}
