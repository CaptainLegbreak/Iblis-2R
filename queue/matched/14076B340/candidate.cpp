// Clears an array of records: every record frees its name and its own array of entries with three texts each.
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
// non-original: internal linkage, because link-time code generation knew that no pointer reaches it
static IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void FreeMemory(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
struct Element_140771770;
void* sub_0000000140771770(Element_140771770* pArray);   // 0x0000000140771770
struct Element_140771800;
void* sub_0000000140771800(Element_140771800* pArray);   // 0x0000000140771800

struct Entry_14076B340
{
    char* pFirst;                           // 0x00
    char* pSecond;                          // 0x08
    char* pThird;                           // 0x10

    // non-original: each next pointer is read before the last one is cleared, the order the image has
    __forceinline void Free()
    {
        FreeMemory(pFirst);
        char* pNext = pSecond;
        pFirst = nullptr;
        FreeMemory(pNext);
        pNext = pThird;
        pSecond = nullptr;
        FreeMemory(pNext);
        pThird = nullptr;
    }
};
struct Entries_14076B340
{
    Entry_14076B340* pData;                 // 0x00
    int nCapacity;                          // 0x08
    int nCount;                             // 0x0C
};
struct Record_14076B340
{
    char* pName;                            // 0x00
    char unk0x08[0x18];
    Entries_14076B340 tEntries;             // 0x20
};
struct Records_14076B340
{
    Record_14076B340* pData;                // 0x00
    int nCapacity;                          // 0x08
    int nCount;                             // 0x0C

    void sub_000000014076B340();
};

// 0x000000014076B340
void Records_14076B340::sub_000000014076B340()
{
    while (nCount > 0)
    {
        Record_14076B340& tRecord = pData[--nCount];
        FreeMemory(tRecord.pName);
        int nEntries = tRecord.tEntries.nCount;
        tRecord.pName = nullptr;
        while (nEntries > 0)
        {
            tRecord.tEntries.nCount = nEntries - 1;
            tRecord.tEntries.pData[nEntries - 1].Free();
            nEntries = tRecord.tEntries.nCount;
        }
        if (tRecord.tEntries.pData)
            sub_0000000140771800(reinterpret_cast<Element_140771800*>(tRecord.tEntries.pData));
        tRecord.tEntries.pData = nullptr;
        tRecord.tEntries.nCapacity = 0;
    }
    if (pData)
        sub_0000000140771770(reinterpret_cast<Element_140771770*>(pData));
    pData = nullptr;
    nCapacity = 0;
}
