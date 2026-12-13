// Moves the array's 16-byte elements to pDest, then frees the buffer through the global allocator unless the capacity marks it as not owned.
struct GlobalAllocator_1409AE310
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Element_1409AE310
{
    long long a;
    long long b;
};
struct Array_1409AE310
{
    Element_1409AE310* pData;
    long long nCount;                           // 0x08
    long long nCapacity;                        // 0x10
};

// 0x00000001409AE310
void sub_00000001409AE310(Array_1409AE310* pArray, Element_1409AE310* pDest)
{
    for (Element_1409AE310* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p, ++pDest)
        *pDest = *p;
    if (pArray->nCapacity < 0)
        return;
    if (pArray->pData)
        reinterpret_cast<GlobalAllocator_1409AE310*>(&g_0000000141D0CEA0)->Free(pArray->pData);
    pArray->pData = nullptr;
}
