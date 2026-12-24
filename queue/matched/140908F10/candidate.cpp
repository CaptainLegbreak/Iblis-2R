struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct GlobalAllocator_140908F10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_140908F10
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    char pad18[0x58 - 0x18];
};

struct Array_140908F10
{
    Element_140908F10* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
};

// Frees each element's owned storage, then the array's own storage when it owns it.
// 0x0000000140908F10
void sub_0000000140908F10(Array_140908F10* pArray)
{
    Element_140908F10* pBegin = pArray->pData;
    Element_140908F10* pEnd = pBegin + pArray->nCount;
    for (; pBegin != pEnd; ++pBegin)
    {
        if (pBegin->nHandle >= 0)
        {
            void* pMemory = pBegin->pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    if (pArray->nHandle >= 0)
    {
        if (pArray->pData)
            reinterpret_cast<GlobalAllocator_140908F10*>(&g_0000000141C1DCD0)->Free(pArray->pData);
        pArray->pData = nullptr;
    }
}
