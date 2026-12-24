struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// An array whose memory comes from the default allocator; a negative capacity means the memory is not owned.
struct Element_140685E70
{
    void* pData;                // 0x00
    long long nCount;           // 0x08
    long long nCapacity;        // 0x10
};

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001406863A0(Element_140685E70* pArray);   // 0x00000001406863A0
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140686440(Element_140685E70*,const Element_140685E70*); // 0x0000000140686440

// An entry: its array of items and a weight.
struct Entry_140685F80
{
    Element_140685E70 tItems;               // 0x00
    float fWeight;                          // 0x18

    Entry_140685F80(const Entry_140685F80& tOther)
    {
        tItems.pData = nullptr;
        tItems.nCount = 0;
        tItems.nCapacity = 0;
        sub_0000000140686440(&tItems, &tOther.tItems);
        fWeight = tOther.fWeight;
    }
    Entry_140685F80& operator=(const Entry_140685F80& tOther)
    {
        if (this != &tOther)
        {
            sub_00000001406863A0(&tItems);
            sub_0000000140686440(&tItems, &tOther.tItems);
        }
        fWeight = tOther.fWeight;
        return *this;
    }
    ~Entry_140685F80() { sub_00000001406863A0(&tItems); }
};

struct List_140685F80
{
    char unk0x00[0x38];
    Entry_140685F80* pEntries;              // 0x38
};

// Swaps entries nFirst and nSecond.
// 0x0000000140685F80
void sub_0000000140685F80(List_140685F80* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140685F80& tFirst = pThis->pEntries[nFirst];
    Entry_140685F80& tSecond = pThis->pEntries[nSecond];
    Entry_140685F80 tTemp(tFirst);
    tFirst = tSecond;
    tSecond = tTemp;
}
