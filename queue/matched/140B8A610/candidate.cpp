// Clears the global array g_0000000141FCE4C8: frees each 0x30-byte entry's array storage at +0x08 (unless that array
// does not own it) and sets the count to zero.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_140B8A610
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140B8A610()
    {
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Entry_140B8A610
{
    void* p00;                                  // 0x00
    Array_140B8A610 tArray;                     // 0x08
    char aData[0x10];                           // 0x20
};

struct List_140B8A610
{
    Entry_140B8A610* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
};

static List_140B8A610 g_0000000141FCE4C8;   // 0x0000000141FCE4C8

// 0x0000000140B8A610
void sub_0000000140B8A610()
{
    Entry_140B8A610* pEnd = g_0000000141FCE4C8.pData + g_0000000141FCE4C8.nCount;
    for (Entry_140B8A610* p = g_0000000141FCE4C8.pData; p != pEnd; ++p)
    {
        p->~Entry_140B8A610();
    }
    g_0000000141FCE4C8.nCount = 0;
}
