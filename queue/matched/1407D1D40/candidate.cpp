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

struct Counted_1407D1D40
{
    char ab00[0xC4];                        // 0x00
    std::atomic<long> nRefs;                // 0xC4
};
void Release(Counted_1407D1D40* pObject);   // 0x00000001408DF3D0
// iblis: differs it takes the object to release (rcx is set for the call here)

// A counted pointer.
struct Entry_1407D1D40
{
    Counted_1407D1D40* pObject;                         // 0x00

    Entry_1407D1D40(const Entry_1407D1D40& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            pObject->nRefs.fetch_add(1);
    }
    Entry_1407D1D40(Entry_1407D1D40&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~Entry_1407D1D40()
    {
        if (pObject)
            Release(pObject);
    }
};

struct Vector_1407D1D40
{
    Entry_1407D1D40* pData;                         // 0x00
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
            Entry_1407D1D40* pNew = (Entry_1407D1D40*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1407D1D40), 0x10);
            Entry_1407D1D40* pOut = pNew;
            Entry_1407D1D40* pEnd = pData + nSize;
            for (Entry_1407D1D40* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1407D1D40(static_cast<Entry_1407D1D40&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1407D1D40* p = pData; p != pEnd; ++p)
                p->~Entry_1407D1D40();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_1407D1D40& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001407D1D40
void Vector_1407D1D40::PushBack(const Entry_1407D1D40& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    if (nIndex < nSize)
        new (pData + nSize) Entry_1407D1D40(pData[nIndex]);
    else
        new (pData + nSize) Entry_1407D1D40(tValue);
    ++nSize;
}
