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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_1404AFA40
{
    unsigned long long a[6];
};

struct Vector_1404AFA40
{
    Entry_1404AFA40* pData;                  // 0x00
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
            Entry_1404AFA40* pNew = (Entry_1404AFA40*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1404AFA40), 0x10);
            Entry_1404AFA40* pOut = pNew;
            Entry_1404AFA40* pEnd = pData + nSize;
            for (Entry_1404AFA40* p = pData; p != pEnd; ++p, ++pOut)
                *pOut = *p;
            if (!bFixed)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bFixed = 0;
        }
    }

    Entry_1404AFA40& EmplaceBack();
};

// 0x00000001404AFA40
Entry_1404AFA40& Vector_1404AFA40::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1404AFA40* pEntry = pData + nSize;
    *pEntry = Entry_1404AFA40();
    ++nSize;
    return *pEntry;
}
