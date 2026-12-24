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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_1404C8090
{
    unsigned long long nKey;                // 0x00
    bool bValue;                            // 0x08

    __forceinline Entry_1404C8090(const Entry_1404C8090& o) : nKey(o.nKey), bValue(o.bValue) {}
};
struct Convert_1404C8090
{
    Entry_1404C8090 operator()(unsigned long long nValue);   // 0x00000001404C0670
};
struct Vector_1404C8090
{
    Entry_1404C8090* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1404C8090& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_1404C8090* pNew = (Entry_1404C8090*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1404C8090), 0x10);
            struct { Entry_1404C8090* v; } pOut = { pNew };
            Entry_1404C8090* pEnd = pData + nSize;
            for (Entry_1404C8090* p = pData; p != pEnd; ++pOut.v, ++p)
                new (pOut.v) Entry_1404C8090(static_cast<Entry_1404C8090&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_1404C8090& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        struct { Entry_1404C8090* v; } pTo = { pData + nSize };
        if (nIndex < nSize)
            new (pTo.v) Entry_1404C8090((*this)[nIndex]);
        else
            new (pTo.v) Entry_1404C8090(tValue);
        ++nSize;
    }
};

struct BackInserter_1404C8090
{
    Vector_1404C8090* pVector;

    __forceinline BackInserter_1404C8090(Vector_1404C8090* p) : pVector(p) {}
    __forceinline BackInserter_1404C8090& operator=(Entry_1404C8090&& t) { pVector->PushBack(static_cast<Entry_1404C8090&&>(t)); return *this; }
    __forceinline BackInserter_1404C8090& operator*() { return *this; }
    __forceinline BackInserter_1404C8090& operator++() { return *this; }
};

// Converts each value of the range and appends the result.
// 0x00000001404C8090
BackInserter_1404C8090 sub_00000001404C8090(const unsigned long long* pFirst, const unsigned long long* pLast, BackInserter_1404C8090 tOut, Convert_1404C8090* pConvert)
{
    for (; pFirst != pLast; ++pFirst, ++tOut)
        *tOut = (*pConvert)(*pFirst);
    return tOut;
}
