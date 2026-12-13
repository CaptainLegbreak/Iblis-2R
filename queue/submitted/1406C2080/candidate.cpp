// Releases an array of 16-byte entries: clears each entry's flag, then frees heap storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_1406C2080
{
    char unk0x00[0x0C];
    bool bSet;   // 0x0C
    char unk0x0D[0x03];
};

struct Array_1406C2080
{
    Entry_1406C2080* pData;   // 0x00
    unsigned long long nCount;   // 0x08
    long long nCapacity;   // 0x10, negative: inline storage
};

// 0x00000001406C2080
void sub_00000001406C2080(Array_1406C2080* pArray)
{
    Entry_1406C2080* pEnd = pArray->pData + pArray->nCount;
    for (Entry_1406C2080* p = pArray->pData; p != pEnd; ++p)
        p->bSet = false;
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = 0;
    }
}
