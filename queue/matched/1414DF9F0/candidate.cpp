struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct SharedPtr_140548190;
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

struct sub_00000001414DF9F0_Entry
{
    void* pFirst;
    void* pSecond;
};

struct sub_00000001414DF9F0_Array
{
    char aUnk00[0x18];
    sub_00000001414DF9F0_Entry* pData;   // 0x18
    long long nCount;                    // 0x20
    long long nCapacity;                 // 0x28
};

// 0x00000001414DF9F0
void sub_00000001414DF9F0(sub_00000001414DF9F0_Array* pArray)
{
    sub_0000000140548190((SharedPtr_140548190*)pArray->pData, (SharedPtr_140548190*)(pArray->pData + pArray->nCount));
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
