// iblis: std:c++17
// Appends a zeroed 0x30-byte entry to a vector, growing it by half (at least one) first when it is full, and returns
// the new entry.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_14051DD70
{
    unsigned long long a[6];
};

struct Vector_14051DD70
{
    Entry_14051DD70* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount)
    {
        if (nCount > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nCount)
                nNew = nCount;
            nCapacity = nNew;
            Entry_14051DD70* pNew = (Entry_14051DD70*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_14051DD70), 0x10);
            Entry_14051DD70* pOut = pNew;
            Entry_14051DD70* pEnd = pData + nSize;
            for (Entry_14051DD70* p = pData; p != pEnd; ++p, ++pOut)
                *pOut = *p;
            if (!bFixed)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bFixed = 0;
        }
    }

    Entry_14051DD70& EmplaceBack();
};

// 0x000000014051DD70
Entry_14051DD70& Vector_14051DD70::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14051DD70* pEntry = pData + nSize;
    *pEntry = Entry_14051DD70();
    ++nSize;
    return *pEntry;
}
