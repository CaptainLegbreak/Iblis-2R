struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Item_14057E370;
void sub_000000014091C340(void* pItem);   // 0x000000014091C340
// iblis: differs the item is passed in rcx

struct PointerArray_14057E370
{
    Item_14057E370** pData;              // 0x00
    unsigned long long nCount;     // 0x08
    long long nCapacity;           // 0x10, negative: storage not owned
};

// Releases an array of owned pointers: destroys each live item, then frees the storage when the array owns it.
// 0x000000014057E370
void sub_000000014057E370(PointerArray_14057E370* pArray)
{
    for (Item_14057E370** p = pArray->pData, **pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
    {
        if (*p)
            sub_000000014091C340(*p);
    }
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
