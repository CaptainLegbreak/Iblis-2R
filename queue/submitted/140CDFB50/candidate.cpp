struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Pair_0000000140CDFB50
{
    Buffer tFirst;                     // 0x00
    char aPad18[0x68];
    Buffer tSecond;                    // 0x80
};

// 0x0000000140CDFB50
void sub_0000000140CDFB50(Pair_0000000140CDFB50* pPair)
{
    FreeBuffer(pPair->tSecond);
    FreeBuffer(pPair->tFirst);
}
