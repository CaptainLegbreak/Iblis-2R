struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140472380
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = 0;
        }
    }
};

struct Element_140472380
{
    char _unk0x00[0x8];
    Buffer_140472380 tBuffer;   // 0x08
    char _unk0x20[0x50 - 0x20];
};

struct Array_140472380
{
    Element_140472380* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned

    void Release()
    {
        if (nCapacity >= 0)
        {
            Element_140472380* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = 0;
        }
    }
};

// Frees each element's buffer, then the array's own storage.
// 0x0000000140472380
void sub_0000000140472380(Array_140472380* pArray)
{
    Element_140472380* pEnd = pArray->pData + pArray->nCount;
    for (Element_140472380* p = pArray->pData; p != pEnd; ++p)
        p->tBuffer.Release();
    pArray->Release();
}
