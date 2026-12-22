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

struct Counted_1408E6B70
{
    char ab0000[0x4688];                    // 0x0000
    std::atomic<long> nRefs;                // 0x4688
};

// A counted pointer.
struct Entry_1408E6B70
{
    Counted_1408E6B70* pObject;                     // 0x00

    Entry_1408E6B70(const Entry_1408E6B70& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            ++pObject->nRefs;
    }
    Entry_1408E6B70(Entry_1408E6B70&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~Entry_1408E6B70();   // 0x0000000140144890
};

struct Vector_1408E6B70
{
    Entry_1408E6B70* pData;                         // 0x00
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
            Entry_1408E6B70* pNew = (Entry_1408E6B70*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1408E6B70), 0x10);
            Entry_1408E6B70* pOut = pNew;
            Entry_1408E6B70* pEnd = pData + nSize;
            for (Entry_1408E6B70* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1408E6B70(static_cast<Entry_1408E6B70&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1408E6B70* p = pData; p != pEnd; ++p)
                p->~Entry_1408E6B70();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_1408E6B70& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001408E6B70
void Vector_1408E6B70::PushBack(const Entry_1408E6B70& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    if (nIndex < nSize)
        new (pData + nSize) Entry_1408E6B70(pData[nIndex]);
    else
        new (pData + nSize) Entry_1408E6B70(tValue);
    ++nSize;
}
