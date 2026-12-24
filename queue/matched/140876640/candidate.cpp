struct GlobalAllocator_140876640
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_1408846E0
{
    char aData[0x50];
};

void sub_00000001408846E0(Element_1408846E0* pFirst, Element_1408846E0* pLast);   // 0x00000001408846E0

struct Inner_140876640
{
    Element_1408846E0* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned

    __forceinline void Destroy()
    {
        sub_00000001408846E0(pData, pData + nCount);
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<GlobalAllocator_140876640*>(&g_0000000141C1DCD0)->Free(pData);
            pData = nullptr;
        }
    }
};

struct Outer_140876640
{
    void* pUnknown00;                       // 0x00
    Inner_140876640 tItems;                 // 0x08
};

struct Array_140876640
{
    Outer_140876640* pData;                 // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

// Destroys an array of entries, each holding its own array, then frees the outer storage when owned.
// 0x0000000140876640
void sub_0000000140876640(Array_140876640* pArray)
{
    Outer_140876640* pEnd = pArray->pData + pArray->nCount;
    for (Outer_140876640* p = pArray->pData; p != pEnd; ++p)
        p->tItems.Destroy();
    if (pArray->nCapacity >= 0)
    {
        if (pArray->pData)
            reinterpret_cast<GlobalAllocator_140876640*>(&g_0000000141C1DCD0)->Free(pArray->pData);
        pArray->pData = nullptr;
    }
}
