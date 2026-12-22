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

struct Counted_140843650
{
    char ab00[0xC4];                        // 0x00
    std::atomic<long> nRefs;                // 0xC4
};
void sub_000000014094F860(Counted_140843650* pObject);   // 0x000000014094F860
// iblis: differs it takes the object to release (rcx is set for the call here)

// A counted pointer.
struct Entry_140843650
{
    Counted_140843650* pObject;                         // 0x00

    Entry_140843650(const Entry_140843650& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            pObject->nRefs.fetch_add(1);
    }
    Entry_140843650(Entry_140843650&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~Entry_140843650()
    {
        if (pObject)
            sub_000000014094F860(pObject);
    }
};

struct Vector_140843650
{
    Entry_140843650* pData;                         // 0x00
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
            Entry_140843650* pNew = (Entry_140843650*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140843650), 0x10);
            Entry_140843650* pOut = pNew;
            Entry_140843650* pEnd = pData + nSize;
            for (Entry_140843650* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140843650(static_cast<Entry_140843650&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140843650* p = pData; p != pEnd; ++p)
                p->~Entry_140843650();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_140843650& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000140843650
void Vector_140843650::PushBack(const Entry_140843650& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    if (nIndex < nSize)
        new (pData + nSize) Entry_140843650(pData[nIndex]);
    else
        new (pData + nSize) Entry_140843650(tValue);
    ++nSize;
}
