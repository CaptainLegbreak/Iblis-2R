struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Args_140D59B90
{
    void* pData;          // 0x00
    char pad_0008[0x8];   // 0x08
    long long nCapacity;  // 0x10
    char pad_0018[0x30];  // 0x18
    int nMode;            // 0x48
    int nFlags;           // 0x4c
};

struct Owner_140D59B90
{
    char pad_0000[0x24];  // 0x00
    int nFlags;           // 0x24
};

bool sub_0000000140D598B0(Owner_140D59B90* pOwner, int nMode);   // 0x0000000140D598B0

// 0x0000000140D59B90
bool sub_0000000140D59B90(Owner_140D59B90* pOwner, Args_140D59B90* pArgs)
{
    pOwner->nFlags = pArgs->nFlags;
    bool bResult = sub_0000000140D598B0(pOwner, pArgs->nMode);
    if (pArgs->nCapacity >= 0)
    {
        void* pData = pArgs->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    return bResult;
}
