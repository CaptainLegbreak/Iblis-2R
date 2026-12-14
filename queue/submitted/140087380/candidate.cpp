// Destructor: destroys the 0xE0-byte entries of the array at +0x58 through 0x140087440 and frees both owned arrays
// (+0x58 and +0x18).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_140087380
{
    char aData[0xe0];
};

void sub_0000000140087440(Entry_140087380* pFirst, Entry_140087380* pLast);   // 0x0000000140087440

struct EntryArray_140087380
{
    Entry_140087380* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~EntryArray_140087380()
    {
        sub_0000000140087440(pData, pData + nCount);
        if (!bNotOwned)
        {
            Entry_140087380* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct RawArray_140087380
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~RawArray_140087380()
    {
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Object_140087380
{
    char aUnk00[0x18];
    RawArray_140087380 tRaw;                    // 0x18
    char aUnk30[0x58 - 0x30];
    EntryArray_140087380 tEntries;              // 0x58
    ~Object_140087380();
};

// 0x0000000140087380
Object_140087380::~Object_140087380()
{
}
