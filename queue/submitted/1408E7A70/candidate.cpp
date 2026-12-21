struct GlobalAllocator_1408E7A70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Element_1408F5B10
{
    char aData[0x50];
};

void sub_00000001408F5B10(Element_1408F5B10* pFirst, Element_1408F5B10* pLast);   // 0x00000001408F5B10

struct Inner_1408E7A70
{
    Element_1408F5B10* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned

    __forceinline void Destroy()
    {
        sub_00000001408F5B10(pData, pData + nCount);
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<GlobalAllocator_1408E7A70*>(&g_0000000141D0CEA0)->Free(pData);
            pData = nullptr;
        }
    }
};

struct Outer_1408E7A70
{
    void* pUnknown00;                       // 0x00
    Inner_1408E7A70 tItems;                 // 0x08
};

struct Array_1408E7A70
{
    Outer_1408E7A70* pData;                 // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

// Destroys an array of entries, each holding its own array, then frees the outer storage when owned.
// 0x00000001408E7A70
void sub_00000001408E7A70(Array_1408E7A70* pArray)
{
    Outer_1408E7A70* pEnd = pArray->pData + pArray->nCount;
    for (Outer_1408E7A70* p = pArray->pData; p != pEnd; ++p)
        p->tItems.Destroy();
    if (pArray->nCapacity >= 0)
    {
        if (pArray->pData)
            reinterpret_cast<GlobalAllocator_1408E7A70*>(&g_0000000141D0CEA0)->Free(pArray->pData);
        pArray->pData = nullptr;
    }
}
