struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_1407D9130
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10, negative: not owned
    char aRest[0x38 - 0x18];

    ~Entry_1407D9130()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct EntryVector_1407D9130
{
    Entry_1407D9130* pData;
    unsigned long long nCount;

    Entry_1407D9130* begin() { return pData; }
    Entry_1407D9130* end() { return pData + nCount; }
    void clear()
    {
        for (Entry_1407D9130* p = begin(), *e = end(); p != e; ++p)
            p->~Entry_1407D9130();
        nCount = 0;
    }
};

struct File_1407D9130
{
    char* pPath;                        // 0x000
    unsigned long long nPathLength;     // 0x008
    char aUnk010[0xE8 - 0x10];
    EntryVector_1407D9130 tEntries;     // 0x0E8
    char aUnk0F8[0x2C0 - 0xF8];
    unsigned long long n2C0;            // 0x2C0
    unsigned long long n2C8;            // 0x2C8
    unsigned long long n2D0;            // 0x2D0
    char aUnk2D8[0x2E8 - 0x2D8];
    void* hFile;                        // 0x2E8
};

int sub_00000001407D76F0(void* hFile);   // 0x00000001407D76F0

// Closes the file handle when it is valid, clears the path and the entry list, and returns the close result.
// 0x00000001407D9130
int sub_00000001407D9130(File_1407D9130* pThis)
{
    int nResult = 0;
    if ((unsigned long long)pThis->hFile - 1 <= (unsigned long long)-3)
    {
        nResult = sub_00000001407D76F0(pThis->hFile);
        pThis->hFile = (void*)-1;
    }
    pThis->pPath[0] = 0;
    pThis->nPathLength = 0;
    pThis->tEntries.clear();
    pThis->n2C0 = 0;
    pThis->n2C8 = 0;
    pThis->n2D0 = 0;
    return nResult;
}
