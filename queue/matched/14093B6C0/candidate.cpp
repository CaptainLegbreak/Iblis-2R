// Moves the array's 16-byte elements to pDest, then frees the buffer through the global allocator unless the capacity marks it as not owned.
struct GlobalAllocator_14093B6C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_14093B6C0
{
    long long a;
    long long b;
};
struct Array_14093B6C0
{
    Element_14093B6C0* pData;
    long long nCount;                           // 0x08
    long long nCapacity;                        // 0x10
};

// 0x000000014093B6C0
void sub_000000014093B6C0(Array_14093B6C0* pArray, Element_14093B6C0* pDest)
{
    for (Element_14093B6C0* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p, ++pDest)
        *pDest = *p;
    if (pArray->nCapacity < 0)
        return;
    if (pArray->pData)
        reinterpret_cast<GlobalAllocator_14093B6C0*>(&g_0000000141C1DCD0)->Free(pArray->pData);
    pArray->pData = nullptr;
}
