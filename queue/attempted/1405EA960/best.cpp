// iblis: std:c++17
// Appends a 120-byte record to a global blz::vector (push_back with blz's self-insertion guard and 1.5x growth,
// inlined). The first argument is not used.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Record_1405EA960
{
    unsigned long long nWords[15];          // 0x00
};

inline void CopyRange(const Record_1405EA960* pFirst, const Record_1405EA960* pLast, Record_1405EA960* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

struct RecordVector_1405EA960
{
    Record_1405EA960* pData;                         // 0x00
    unsigned long long nSize;                        // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;       // 0x10
            unsigned long long bInline : 1;
        };
        long long nCapacityWord;                     // 0x10, negative when the storage isn't the vector's own
    };

    void Deallocate(Record_1405EA960* pMemory)
    {
        if (nCapacityWord >= 0)
            sub_0000000140BB4BD0()->Free(pMemory);
    }

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNewCapacity = (nCapacity >> 1) + nCapacity;
            if (nNewCapacity < nRequired)
                nNewCapacity = nRequired;
            nCapacity = nNewCapacity;
            Record_1405EA960* pNew = (Record_1405EA960*)sub_0000000140BB4BD0()->Allocate(nNewCapacity * sizeof(Record_1405EA960), 16);
            CopyRange(pData, pData + nSize, pNew);
            Deallocate(pData);
            bInline = 0;
            pData = pNew;
        }
    }

    void PushBack(const Record_1405EA960& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Record_1405EA960* pSlot = &pData[nSize];
        if (nIndex < nSize)
            *pSlot = pData[nIndex];
        else
            *pSlot = tValue;
        ++nSize;
    }
};

extern RecordVector_1405EA960 g_0000000141A49640;   // 0x0000000141A49640

// 0x00000001405EA960
void sub_00000001405EA960(void* pContext, const Record_1405EA960* pRecord)
{
    g_0000000141A49640.PushBack(*pRecord);
}
