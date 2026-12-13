struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2Buffer140D32750Strc
{
    void* pData;                        // 0x00
    long long nSize;                    // 0x08
    long long nCapacity;                // 0x10 (top bit: storage not owned)
};

struct D2Object140D32750Strc
{
    char pad0x00[0x10];
    bool bFirstValid;                   // 0x10
    char pad0x11[0x18 - 0x11];
    D2Buffer140D32750Strc tFirst;       // 0x18
    char pad0x30[0x49 - 0x30];
    bool bSecondValid;                  // 0x49
    char pad0x4A[0x50 - 0x4A];
    D2Buffer140D32750Strc tSecond;      // 0x50
};

// 0x0000000140D32750
void sub_0000000140D32750(D2Object140D32750Strc* pObject)
{
    if (pObject->tSecond.nCapacity >= 0)
    {
        void* pData = pObject->tSecond.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    pObject->bSecondValid = false;
    if (pObject->tFirst.nCapacity >= 0)
    {
        void* pData = pObject->tFirst.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    pObject->bFirstValid = false;
}
