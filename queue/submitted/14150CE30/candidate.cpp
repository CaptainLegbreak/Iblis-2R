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

struct Entry_14150CE30
{
    char ab00[0x18];                          // 0x00

    Entry_14150CE30(const Entry_14150CE30& tOther);   // 0x000000014150CFD0
    ~Entry_14150CE30();   // 0x0000000140235B10
};

struct Vector_14150CE30
{
    Entry_14150CE30* pData;                         // 0x00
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
            Entry_14150CE30* pNew = (Entry_14150CE30*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_14150CE30), 0x10);
            Entry_14150CE30* pOut = pNew;
            Entry_14150CE30* pEnd = pData + nSize;
            for (Entry_14150CE30* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14150CE30(static_cast<Entry_14150CE30&&>(*p));
            pEnd = pData + nSize;
            for (Entry_14150CE30* p = pData; p != pEnd; ++p)
                p->~Entry_14150CE30();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_14150CE30& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x000000014150CE30
void Vector_14150CE30::PushBack(const Entry_14150CE30& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    new (pData + nSize) Entry_14150CE30(nIndex < nSize ? pData[nIndex] : tValue);
    ++nSize;
}
