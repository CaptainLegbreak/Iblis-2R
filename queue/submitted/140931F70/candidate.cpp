struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Holder_140932C60;
typedef Holder_140932C60 Item_140931F70;
void sub_0000000140932C60(void* pContext, Holder_140932C60* pHolder);   // 0x0000000140932C60

struct PointerArray_140931F70
{
    Item_140931F70** pData;              // 0x00
    unsigned long long nCount;     // 0x08
    long long nCapacity;           // 0x10, negative: storage not owned
};

// Releases an array of owned pointers: destroys each live item, then frees the storage when the array owns it.
// 0x0000000140931F70
void sub_0000000140931F70(PointerArray_140931F70* pArray)
{
    for (Item_140931F70** p = pArray->pData, **pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
    {
        if (*p)
            sub_0000000140932C60(nullptr, *p);   // the context argument was dropped by LTCG
    }
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
