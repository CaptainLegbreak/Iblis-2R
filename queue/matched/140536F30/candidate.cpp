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

struct Entry_140536F30
{
    unsigned long long nKey;                // 0x00
    void* pValue;                           // 0x08

    __forceinline Entry_140536F30(unsigned long long nKey, void* pValue) : nKey(nKey), pValue(pValue) {}
    __forceinline Entry_140536F30(const Entry_140536F30& o) : nKey(o.nKey), pValue(o.pValue) {}

};
struct Record_140536F30
{
    unsigned long long nKey;                // 0x00
    unsigned long long aValue[8];           // 0x08
};
struct Vector_140536F30
{
    Entry_140536F30* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_140536F30& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_140536F30* pNew = (Entry_140536F30*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140536F30), 0x10);
            Entry_140536F30* pOut = pNew;
            Entry_140536F30* pEnd = pData + nSize;
            for (Entry_140536F30* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140536F30(static_cast<Entry_140536F30&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_140536F30& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Entry_140536F30* pTo = pData + nSize;
        if (nIndex < nSize)
            new (pTo) Entry_140536F30((*this)[nIndex]);
        else
            new (pTo) Entry_140536F30(tValue);
        ++nSize;
    }
};

struct BackInserter_140536F30
{
    Vector_140536F30* pVector;

    __forceinline BackInserter_140536F30(Vector_140536F30* p) : pVector(p) {}
};

// Appends each record's key and the address of its value.
// 0x0000000140536F30
BackInserter_140536F30 sub_0000000140536F30(Record_140536F30* pFirst, Record_140536F30* pLast, BackInserter_140536F30 tOut)
{
    for (; pFirst != pLast; ++pFirst)
        tOut.pVector->PushBack(Entry_140536F30(pFirst->nKey, &pFirst->aValue));
    return tOut;
}
