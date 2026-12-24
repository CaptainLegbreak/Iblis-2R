// 0x000000014093B530  shrinks an owned array of 16-byte elements to fit its size: moves the elements into a new
// buffer from the global allocator, or frees the buffer when the array is empty.

struct GlobalAllocator_14093B6C0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

void sub_000000014093B6C0(Array_14093B6C0* pArray, Element_14093B6C0* pDest);   // 0x000000014093B6C0

// 0x000000014093B530
void sub_000000014093B530(Array_14093B6C0* pArray)
{
    const unsigned long long nMask = 0x7FFFFFFFFFFFFFFFull;
    if ((unsigned long long)pArray->nCount >= ((unsigned long long)pArray->nCapacity & nMask))
        return;
    if (pArray->nCapacity < 0)
        return;
    if (pArray->nCount)
    {
        unsigned long long nBytes = (unsigned long long)pArray->nCount * sizeof(Element_14093B6C0);
        Element_14093B6C0* pNew = !nBytes ? nullptr : (Element_14093B6C0*)reinterpret_cast<GlobalAllocator_14093B6C0*>(&g_0000000141C1DCD0)->Allocate(nBytes, 8);
        sub_000000014093B6C0(pArray, pNew);
        pArray->pData = pNew;
        pArray->nCapacity = pArray->nCount & nMask;
    }
    else
    {
        if (pArray->pData)
            reinterpret_cast<GlobalAllocator_14093B6C0*>(&g_0000000141C1DCD0)->Free(pArray->pData);
        pArray->pData = nullptr;
        pArray->nCapacity &= 0x8000000000000000ull;
    }
}
