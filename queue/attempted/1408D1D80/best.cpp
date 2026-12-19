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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Record_1408D1D80
{
    unsigned long long aWords[4];           // 0x00
};

struct Array_1408D1D80
{
    Record_1408D1D80* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    unsigned long long GetGrownCapacity(unsigned long long nCount) const
    {
        const unsigned long long nGrown = nCapacity + (nCapacity >> 1);
        return nCapacity + (nGrown >= nCount ? nCapacity >> 1 : 1);
    }

    void Reserve(unsigned long long nCount)
    {
        if (nCount > nCapacity)
        {
            const unsigned long long nNew = GetGrownCapacity(nCount);
            nCapacity = nNew;
            Record_1408D1D80* pNew = (Record_1408D1D80*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Record_1408D1D80), 0x10);
            Record_1408D1D80* pTo = pNew;
            Record_1408D1D80* pFrom = pData;
            Record_1408D1D80* pEnd = pData + nSize;
            for (; pFrom != pEnd; ++pFrom, ++pTo)
                *pTo = *pFrom;
            Record_1408D1D80* pOld = pData;
            if (!bNotOwned)
                sub_0000000140BB4BD0()->Free(pOld);
            bNotOwned = 0;
            pData = pNew;
        }
    }

    void PushBack(const Record_1408D1D80& tRecord)
    {
        const unsigned long long nIndex = &tRecord - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Record_1408D1D80* pEnd = pData + nSize;
        if (nIndex < nSize)
            *pEnd = pData[nIndex];
        else
            *pEnd = tRecord;
        ++nSize;
    }
};

struct BackInserter_1408D1D80
{
    Array_1408D1D80* pArray;

    BackInserter_1408D1D80(Array_1408D1D80* pTarget) : pArray(pTarget) {}
};

// 0x00000001408D1D80
BackInserter_1408D1D80 sub_00000001408D1D80(const Record_1408D1D80* pFirst, const Record_1408D1D80* pLast, BackInserter_1408D1D80 tOut)
{
    for (; pFirst != pLast; ++pFirst)
        tOut.pArray->PushBack(*pFirst);
    return tOut;
}
