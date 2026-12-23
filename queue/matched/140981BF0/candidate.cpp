struct GlobalAllocator_140981BF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Object_140981BF0;
struct Owner_98D5A0;
void sub_000000014098D5A0(Owner_98D5A0*owner);   // 0x000000014098D5A0

struct PtrArray_140981BF0
{
    Object_140981BF0** pData;                     // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

// Destroys each non-null element, then frees the storage when it is owned.
// 0x0000000140981BF0
void sub_0000000140981BF0(PtrArray_140981BF0* pArray)
{
    Object_140981BF0** ppEnd = pArray->pData + pArray->nCount;
    for (Object_140981BF0** ppIter = pArray->pData; ppIter != ppEnd; ++ppIter)
    {
        if (*ppIter)
            sub_000000014098D5A0((Owner_98D5A0*)(*ppIter));
    }
    if (pArray->nCapacity >= 0)
    {
        if (pArray->pData)
            reinterpret_cast<GlobalAllocator_140981BF0*>(&g_0000000141D0CEA0)->Free(pArray->pData);
        pArray->pData = nullptr;
    }
}
