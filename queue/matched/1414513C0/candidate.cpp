struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

struct sub_00000001414513C0_Entry
{
    void* pFirst;
    void* pSecond;
};

struct sub_00000001414513C0_Array
{
    char aUnk00[0x18];
    sub_00000001414513C0_Entry* pData;   // 0x18
    long long nCount;                    // 0x20
    long long nCapacity;                 // 0x28
};

// 0x00000001414513C0
void sub_00000001414513C0(sub_00000001414513C0_Array* pArray)
{
    sub_00000001404D9940((SharedPtr_1404D9940*)pArray->pData, (SharedPtr_1404D9940*)(pArray->pData + pArray->nCount));
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
