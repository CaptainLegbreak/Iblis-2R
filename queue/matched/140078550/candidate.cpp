// Destructor: destroys the 0xE0-byte entries of the array at +0x58 through 0x140078610 and frees both owned arrays
// (+0x58 and +0x18).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_140078550
{
    char aData[0xD0];
};

void sub_0000000140078610(Entry_140078550* pFirst, Entry_140078550* pLast);   // 0x0000000140078610

struct EntryArray_140078550
{
    Entry_140078550* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~EntryArray_140078550()
    {
        sub_0000000140078610(pData, pData + nCount);
        if (!bNotOwned)
        {
            Entry_140078550* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct RawArray_140078550
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~RawArray_140078550()
    {
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Object_140078550
{
    char aUnk00[0x20];
    RawArray_140078550 tRaw;                    // 0x20
    char aUnk30[0x60 - 0x38];
    EntryArray_140078550 tEntries;              // 0x60
    ~Object_140078550();
};

// 0x0000000140078550
Object_140078550::~Object_140078550()
{
}
