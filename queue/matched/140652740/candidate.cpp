// Releases an array of 16-byte entries: clears each entry's flag, then frees heap storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_140652740
{
    char unk0x00[0x0C];
    bool bSet;   // 0x0C
    char unk0x0D[0x03];
};

struct Array_140652740
{
    Entry_140652740* pData;   // 0x00
    unsigned long long nCount;   // 0x08
    long long nCapacity;   // 0x10, negative: inline storage
};

// 0x0000000140652740
void sub_0000000140652740(Array_140652740* pArray)
{
    Entry_140652740* pEnd = pArray->pData + pArray->nCount;
    for (Entry_140652740* p = pArray->pData; p != pEnd; ++p)
        p->bSet = false;
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = 0;
    }
}
