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

struct Entry_1406D8D40
{
    bool b00;                               // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    int n18;                                // 0x18

    Entry_1406D8D40(Entry_1406D8D40&& o) : b00(o.b00), n08(o.n08), n10(o.n10), n18(o.n18) {}
};

struct Vector_1406D8D40
{
    Entry_1406D8D40* pData;                         // 0x00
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
            Entry_1406D8D40* pNew = (Entry_1406D8D40*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1406D8D40), 0x10);
            Entry_1406D8D40* pOut = pNew;
            Entry_1406D8D40* pEnd = pData + nSize;
            for (Entry_1406D8D40* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1406D8D40(static_cast<Entry_1406D8D40&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Entry_1406D8D40&& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001406D8D40
void Vector_1406D8D40::PushBack(Entry_1406D8D40&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    if (nIndex < nSize)
        new (pData + nSize) Entry_1406D8D40(static_cast<Entry_1406D8D40&&>(pData[nIndex]));
    else
        new (pData + nSize) Entry_1406D8D40(static_cast<Entry_1406D8D40&&>(tValue));
    ++nSize;
}
