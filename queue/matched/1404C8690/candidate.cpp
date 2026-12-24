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

struct Entry_1404C8690
{
    unsigned long long nKey;                // 0x00
    void* pValue;                           // 0x08

    __forceinline Entry_1404C8690(unsigned long long nKey, void* pValue) : nKey(nKey), pValue(pValue) {}
    __forceinline Entry_1404C8690(const Entry_1404C8690& o) : nKey(o.nKey), pValue(o.pValue) {}

};
struct Record_1404C8690
{
    unsigned long long nKey;                // 0x00
    unsigned long long aValue[8];           // 0x08
};
struct Vector_1404C8690
{
    Entry_1404C8690* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1404C8690& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_1404C8690* pNew = (Entry_1404C8690*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1404C8690), 0x10);
            Entry_1404C8690* pOut = pNew;
            Entry_1404C8690* pEnd = pData + nSize;
            for (Entry_1404C8690* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1404C8690(static_cast<Entry_1404C8690&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_1404C8690& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Entry_1404C8690* pTo = pData + nSize;
        if (nIndex < nSize)
            new (pTo) Entry_1404C8690((*this)[nIndex]);
        else
            new (pTo) Entry_1404C8690(tValue);
        ++nSize;
    }
};

struct BackInserter_1404C8690
{
    Vector_1404C8690* pVector;

    __forceinline BackInserter_1404C8690(Vector_1404C8690* p) : pVector(p) {}
};

// Appends each record's key and the address of its value.
// 0x00000001404C8690
BackInserter_1404C8690 sub_00000001404C8690(Record_1404C8690* pFirst, Record_1404C8690* pLast, BackInserter_1404C8690 tOut)
{
    for (; pFirst != pLast; ++pFirst)
        tOut.pVector->PushBack(Entry_1404C8690(pFirst->nKey, &pFirst->aValue));
    return tOut;
}
