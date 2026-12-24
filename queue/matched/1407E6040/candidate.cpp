struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner_1407E6040
{
    char pad0[0x118];
    void* pData;           // 0x118
    char pad120[0x128 - 0x120];
    long long nCapacity;   // 0x128
};

// 0x00000001407E6040
void sub_00000001407E6040(Owner_1407E6040* pOwner)
{
    if (pOwner->nCapacity < 0)
        return;
    void* pMemory = pOwner->pData;
    sub_0000000140B3AC60()->Free(pMemory);
    pOwner->pData = nullptr;
}
