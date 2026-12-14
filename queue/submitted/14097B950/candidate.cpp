struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct GlobalAllocator_14097B950
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Element_14097B950
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    char pad18[0x58 - 0x18];
};

struct Array_14097B950
{
    Element_14097B950* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
};

// Frees each element's owned storage, then the array's own storage when it owns it.
// 0x000000014097B950
void sub_000000014097B950(Array_14097B950* pArray)
{
    Element_14097B950* pBegin = pArray->pData;
    Element_14097B950* pEnd = pBegin + pArray->nCount;
    for (; pBegin != pEnd; ++pBegin)
    {
        if (pBegin->nHandle >= 0)
        {
            void* pMemory = pBegin->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    if (pArray->nHandle >= 0)
    {
        if (pArray->pData)
            reinterpret_cast<GlobalAllocator_14097B950*>(&g_0000000141D0CEA0)->Free(pArray->pData);
        pArray->pData = nullptr;
    }
}
