struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// An array whose memory comes from the default allocator; a negative capacity means the memory is not owned.
struct Element_1406F5AA0
{
    void* pData;                // 0x00
    long long nCount;           // 0x08
    long long nCapacity;        // 0x10
};

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001406F5FD0(Element_1406F5AA0* pArray);   // 0x00000001406F5FD0
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001406F6070(Element_1406F5AA0*,const Element_1406F5AA0*); // 0x00000001406F6070

// An entry: its array of items and a weight.
struct Entry_1406F5BB0
{
    Element_1406F5AA0 tItems;               // 0x00
    float fWeight;                          // 0x18

    Entry_1406F5BB0(const Entry_1406F5BB0& tOther)
    {
        tItems.pData = nullptr;
        tItems.nCount = 0;
        tItems.nCapacity = 0;
        sub_00000001406F6070(&tItems, &tOther.tItems);
        fWeight = tOther.fWeight;
    }
    Entry_1406F5BB0& operator=(const Entry_1406F5BB0& tOther)
    {
        if (this != &tOther)
        {
            sub_00000001406F5FD0(&tItems);
            sub_00000001406F6070(&tItems, &tOther.tItems);
        }
        fWeight = tOther.fWeight;
        return *this;
    }
    ~Entry_1406F5BB0() { sub_00000001406F5FD0(&tItems); }
};

struct List_1406F5BB0
{
    char unk0x00[0x38];
    Entry_1406F5BB0* pEntries;              // 0x38
};

// Swaps entries nFirst and nSecond.
// 0x00000001406F5BB0
void sub_00000001406F5BB0(List_1406F5BB0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_1406F5BB0& tFirst = pThis->pEntries[nFirst];
    Entry_1406F5BB0& tSecond = pThis->pEntries[nSecond];
    Entry_1406F5BB0 tTemp(tFirst);
    tFirst = tSecond;
    tSecond = tTemp;
}
