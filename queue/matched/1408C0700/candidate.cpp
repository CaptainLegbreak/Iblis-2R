struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Holder_1408C13F0;
typedef Holder_1408C13F0 Item_1408C0700;
void sub_00000001408C13F0(void* pContext, Holder_1408C13F0* pHolder);   // 0x00000001408C13F0

struct PointerArray_1408C0700
{
    Item_1408C0700** pData;              // 0x00
    unsigned long long nCount;     // 0x08
    long long nCapacity;           // 0x10, negative: storage not owned
};

// Releases an array of owned pointers: destroys each live item, then frees the storage when the array owns it.
// 0x00000001408C0700
void sub_00000001408C0700(PointerArray_1408C0700* pArray)
{
    for (Item_1408C0700** p = pArray->pData, **pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
    {
        if (*p)
            sub_00000001408C13F0(nullptr, *p);   // the context argument was dropped by LTCG
    }
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
