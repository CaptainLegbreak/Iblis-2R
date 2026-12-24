struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct ScopeExit_14106A740
{
    ~ScopeExit_14106A740();   // 0x000000014106A740
    char aData[0x28];
};
struct Array_141070150
{
    ScopeExit_14106A740* pData;          // 0x00
    unsigned long long nCount;         // 0x08
    long long nCapacity;               // 0x10  negative: storage not owned
};
// Destroys every element of the array, then frees its storage unless it is borrowed.
// 0x0000000141070150
void sub_0000000141070150(Array_141070150* pArray)
{
    ScopeExit_14106A740* pEnd = pArray->pData + pArray->nCount;
    for (ScopeExit_14106A740* pElement = pArray->pData; pElement != pEnd; ++pElement)
        pElement->~ScopeExit_14106A740();
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
