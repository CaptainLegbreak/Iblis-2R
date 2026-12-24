// iblis: std:c++17
// Copies a range of 32-byte records onto the end of a growable array through a back inserter.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Record_140860880
{
    unsigned long long aWords[4];           // 0x00
};

__forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

struct Array_140860880
{
    Record_140860880* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nCount)
    {
        if (nCount > nCapacity)
        {
            unsigned long long nGrown = nCapacity + (nCapacity >> 1);
            unsigned long long nNew = nCount;
            nNew = BlzMax(nNew, nGrown);
            nCapacity = nNew;
            Record_140860880* pNew = (Record_140860880*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Record_140860880), 0x10);
            Record_140860880* pTo = pNew;
            Record_140860880* pFrom = pData;
            Record_140860880* pEnd = pData + nSize;
            for (; pFrom != pEnd; ++pFrom, ++pTo)
                *pTo = *pFrom;
            Record_140860880* pOld = pData;
            if (!bNotOwned)
                sub_0000000140B3AC60()->Free(pOld);
            bNotOwned = 0;
            pData = pNew;
        }
    }

    void PushBack(const Record_140860880& tRecord)
    {
        const unsigned long long nIndex = &tRecord - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Record_140860880* pEnd = pData + nSize;
        if (nIndex < nSize)
            *pEnd = pData[nIndex];
        else
            *pEnd = tRecord;
        ++nSize;
    }
};

struct BackInserter_140860880
{
    Array_140860880* pArray;

    BackInserter_140860880(Array_140860880* pTarget) : pArray(pTarget) {}
};

// 0x0000000140860880
BackInserter_140860880 sub_0000000140860880(const Record_140860880* pFirst, const Record_140860880* pLast, BackInserter_140860880 tOut)
{
    for (; pFirst != pLast; ++pFirst)
        tOut.pArray->PushBack(*pFirst);
    return tOut;
}
