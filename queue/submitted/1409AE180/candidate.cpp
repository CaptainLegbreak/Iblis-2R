// 0x00000001409AE180  shrinks an owned array of 16-byte elements to fit its size: moves the elements into a new
// buffer from the global allocator, or frees the buffer when the array is empty.

struct GlobalAllocator_1409AE310
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

void sub_00000001409AE310(Array_1409AE310* pArray, Element_1409AE310* pDest);   // 0x00000001409AE310

// 0x00000001409AE180
void sub_00000001409AE180(Array_1409AE310* pArray)
{
    const unsigned long long nMask = 0x7FFFFFFFFFFFFFFFull;
    if ((unsigned long long)pArray->nCount >= ((unsigned long long)pArray->nCapacity & nMask))
        return;
    if (pArray->nCapacity < 0)
        return;
    if (pArray->nCount)
    {
        unsigned long long nBytes = (unsigned long long)pArray->nCount * sizeof(Element_1409AE310);
        Element_1409AE310* pNew = !nBytes ? nullptr : (Element_1409AE310*)reinterpret_cast<GlobalAllocator_1409AE310*>(&g_0000000141D0CEA0)->Allocate(nBytes, 8);
        sub_00000001409AE310(pArray, pNew);
        pArray->pData = pNew;
        pArray->nCapacity = pArray->nCount & nMask;
    }
    else
    {
        if (pArray->pData)
            reinterpret_cast<GlobalAllocator_1409AE310*>(&g_0000000141D0CEA0)->Free(pArray->pData);
        pArray->pData = nullptr;
        pArray->nCapacity &= 0x8000000000000000ull;
    }
}
