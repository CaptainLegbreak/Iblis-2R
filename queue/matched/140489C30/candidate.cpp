struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_0000000140489C30_Buffer
{
    void* pData;               // 0x00
    char aUnk08[8];
    long long nCapacity;       // 0x10
    char aUnk18[0x18];
};

struct sub_0000000140489C30_Pair
{
    sub_0000000140489C30_Buffer tFirst;    // 0x00
    sub_0000000140489C30_Buffer tSecond;   // 0x30
};

// 0x0000000140489C30
void sub_0000000140489C30(sub_0000000140489C30_Pair* pPair)
{
    if (pPair->tSecond.nCapacity >= 0)
    {
        void* pMemory = pPair->tSecond.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    if (pPair->tFirst.nCapacity >= 0)
    {
        void* pMemory = pPair->tFirst.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
