struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owner_1408571F0
{
    char pad0[0x118];
    void* pData;           // 0x118
    char pad120[0x128 - 0x120];
    long long nCapacity;   // 0x128
};

// 0x00000001408571F0
void sub_00000001408571F0(Owner_1408571F0* pOwner)
{
    if (pOwner->nCapacity < 0)
        return;
    void* pMemory = pOwner->pData;
    sub_0000000140BB4BD0()->Free(pMemory);
    pOwner->pData = nullptr;
}
