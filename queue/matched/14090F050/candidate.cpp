struct GlobalAllocator_14090F050
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Object_14090F050;
struct Owner_98D5A0;
void sub_000000014091A9E0(Owner_98D5A0*owner);   // 0x000000014091A9E0

struct PtrArray_14090F050
{
    Object_14090F050** pData;                     // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

// Destroys each non-null element, then frees the storage when it is owned.
// 0x000000014090F050
void sub_000000014090F050(PtrArray_14090F050* pArray)
{
    Object_14090F050** ppEnd = pArray->pData + pArray->nCount;
    for (Object_14090F050** ppIter = pArray->pData; ppIter != ppEnd; ++ppIter)
    {
        if (*ppIter)
            sub_000000014091A9E0((Owner_98D5A0*)(*ppIter));
    }
    if (pArray->nCapacity >= 0)
    {
        if (pArray->pData)
            reinterpret_cast<GlobalAllocator_14090F050*>(&g_0000000141C1DCD0)->Free(pArray->pData);
        pArray->pData = nullptr;
    }
}
