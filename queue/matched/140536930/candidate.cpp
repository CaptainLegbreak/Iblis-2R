// iblis: std:c++17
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

struct Entry_140536930
{
    unsigned long long nKey;                // 0x00
    bool bValue;                            // 0x08

    __forceinline Entry_140536930(const Entry_140536930& o) : nKey(o.nKey), bValue(o.bValue) {}
};
struct Convert_140536930
{
    Entry_140536930 operator()(unsigned long long nValue);   // 0x000000014052EF10
};
struct Vector_140536930
{
    Entry_140536930* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_140536930& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_140536930* pNew = (Entry_140536930*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140536930), 0x10);
            struct { Entry_140536930* v; } pOut = { pNew };
            Entry_140536930* pEnd = pData + nSize;
            for (Entry_140536930* p = pData; p != pEnd; ++pOut.v, ++p)
                new (pOut.v) Entry_140536930(static_cast<Entry_140536930&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_140536930& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        struct { Entry_140536930* v; } pTo = { pData + nSize };
        if (nIndex < nSize)
            new (pTo.v) Entry_140536930((*this)[nIndex]);
        else
            new (pTo.v) Entry_140536930(tValue);
        ++nSize;
    }
};

struct BackInserter_140536930
{
    Vector_140536930* pVector;

    __forceinline BackInserter_140536930(Vector_140536930* p) : pVector(p) {}
    __forceinline BackInserter_140536930& operator=(Entry_140536930&& t) { pVector->PushBack(static_cast<Entry_140536930&&>(t)); return *this; }
    __forceinline BackInserter_140536930& operator*() { return *this; }
    __forceinline BackInserter_140536930& operator++() { return *this; }
};

// Converts each value of the range and appends the result.
// 0x0000000140536930
BackInserter_140536930 sub_0000000140536930(const unsigned long long* pFirst, const unsigned long long* pLast, BackInserter_140536930 tOut, Convert_140536930* pConvert)
{
    for (; pFirst != pLast; ++pFirst, ++tOut)
        *tOut = (*pConvert)(*pFirst);
    return tOut;
}
