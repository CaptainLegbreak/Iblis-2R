struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_00000001404D6380_Buffer
{
    void* pData;               // 0x00
    char aUnk08[8];
    long long nCapacity;       // 0x10
    char aUnk18[0x18];
};

struct sub_00000001404D6380_Pair
{
    sub_00000001404D6380_Buffer tFirst;    // 0x00
    sub_00000001404D6380_Buffer tSecond;   // 0x30
};

// 0x00000001404D6380
void sub_00000001404D6380(sub_00000001404D6380_Pair* pPair)
{
    if (pPair->tSecond.nCapacity >= 0)
    {
        void* pMemory = pPair->tSecond.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    if (pPair->tFirst.nCapacity >= 0)
    {
        void* pMemory = pPair->tFirst.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
