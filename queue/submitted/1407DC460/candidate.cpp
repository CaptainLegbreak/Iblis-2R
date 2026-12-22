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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
// non-original: internal linkage, because link-time code generation knew that no pointer reaches it
static IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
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
struct Element_1407E2890;
void* sub_00000001407E2890(Element_1407E2890* pArray);   // 0x00000001407E2890
struct Element_1407E2920;
void* sub_00000001407E2920(Element_1407E2920* pArray);   // 0x00000001407E2920

struct Entry_1407DC460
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
struct Entries_1407DC460
{
    Entry_1407DC460* pData;                 // 0x00
    int nCapacity;                          // 0x08
    int nCount;                             // 0x0C
};
struct Record_1407DC460
{
    char* pName;                            // 0x00
    char unk0x08[0x18];
    Entries_1407DC460 tEntries;             // 0x20
};
struct Records_1407DC460
{
    Record_1407DC460* pData;                // 0x00
    int nCapacity;                          // 0x08
    int nCount;                             // 0x0C

    void sub_00000001407DC460();
};

// 0x00000001407DC460
void Records_1407DC460::sub_00000001407DC460()
{
    while (nCount > 0)
    {
        Record_1407DC460& tRecord = pData[--nCount];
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
            sub_00000001407E2920(reinterpret_cast<Element_1407E2920*>(tRecord.tEntries.pData));
        tRecord.tEntries.pData = nullptr;
        tRecord.tEntries.nCapacity = 0;
    }
    if (pData)
        sub_00000001407E2890(reinterpret_cast<Element_1407E2890*>(pData));
    pData = nullptr;
    nCapacity = 0;
}
