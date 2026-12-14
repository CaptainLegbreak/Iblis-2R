// Clears the global array g_00000001420BDB88: frees each 0x30-byte entry's array storage at +0x08 (unless that array
// does not own it) and sets the count to zero.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140C05750
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140C05750()
    {
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Entry_140C05750
{
    void* p00;                                  // 0x00
    Array_140C05750 tArray;                     // 0x08
    char aData[0x10];                           // 0x20
};

struct List_140C05750
{
    Entry_140C05750* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
};

extern List_140C05750 g_00000001420BDB88;   // 0x00000001420BDB88

// 0x0000000140C05750
void sub_0000000140C05750()
{
    Entry_140C05750* pEnd = g_00000001420BDB88.pData + g_00000001420BDB88.nCount;
    for (Entry_140C05750* p = g_00000001420BDB88.pData; p != pEnd; ++p)
    {
        p->~Entry_140C05750();
    }
    g_00000001420BDB88.nCount = 0;
}
