struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_0000000140BEA750_Obj
{
    void* pVTable;
    void* pOptData;
    char pad10[8];
    long long nOptCapacity;
    char pad20[0x10];
    bool bHasOpt;
    char pad31[7];
    void* pData;
    char pad40[8];
    long long nCapacity;
};

// 0x0000000140BEA750
void sub_0000000140BEA750(sub_0000000140BEA750_Obj* pThis)
{
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    if (pThis->bHasOpt && pThis->nOptCapacity >= 0)
    {
        void* pData = pThis->pOptData;
        sub_0000000140B3AC60()->Free(pData);
    }
    pThis->bHasOpt = false;
}
