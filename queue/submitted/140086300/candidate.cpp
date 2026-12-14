// 0x0000000140086300  tears down an object: clears its flag, releases the 64-byte entries and their array, the
// array at +0x388 and the array at the start.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140087250;
struct Array_140087100;
void sub_0000000140087250(Element_140087250* pBegin, Element_140087250* pEnd);   // 0x0000000140087250
void sub_0000000140087100(Array_140087100* pArray);   // 0x0000000140087100

struct Element_140087250
{
    char unk0x00[0x40];
};

struct Buffer_140086300
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned
};

struct Entries_140086300
{
    Element_140087250* pData;       // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned
};

struct Object_140086300
{
    Buffer_140086300 tFirst;                // 0x00
    char unk0x18[0x388 - 0x18];
    char tArray388[0x13220 - 0x388];        // 0x388
    Entries_140086300 tEntries;             // 0x13220
    char unk0x13238[0x1373D - 0x13238];
    bool bFlag;                             // 0x1373D
};

// 0x0000000140086300
void sub_0000000140086300(Object_140086300* pThis)
{
    pThis->bFlag = false;
    sub_0000000140087250(pThis->tEntries.pData, pThis->tEntries.pData + pThis->tEntries.nCount);
    if (pThis->tEntries.nCapacity >= 0)
    {
        void* pMemory = pThis->tEntries.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->tEntries.pData = nullptr;
    }
    sub_0000000140087100((Array_140087100*)pThis->tArray388);
    if (pThis->tFirst.nCapacity >= 0)
    {
        void* pMemory = pThis->tFirst.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->tFirst.pData = nullptr;
    }
}
