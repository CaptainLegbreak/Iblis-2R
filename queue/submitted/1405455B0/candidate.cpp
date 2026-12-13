struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct PointerArray_1405455B0
{
    void** pData;
    unsigned long long nCount;
};

// Frees every pointer in the array, then the array's storage.
// 0x00000001405455B0
void sub_00000001405455B0(PointerArray_1405455B0* pArray)
{
    for (unsigned long long i = 0; i < pArray->nCount; ++i)
    {
        void* pMemory = pArray->pData[i];
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    void* pMemory = pArray->pData;
    sub_0000000140BB4BD0()->Free(pMemory);
}
