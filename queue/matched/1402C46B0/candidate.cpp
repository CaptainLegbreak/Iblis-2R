struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1402C46B0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = 0;
        }
    }
};

struct Element_1402C46B0
{
    char _unk0x00[0x8];
    Buffer_1402C46B0 tBuffer;   // 0x08
    char _unk0x20[0x3E0 - 0x20];
};

struct Array_1402C46B0
{
    Element_1402C46B0* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned

    void Release()
    {
        if (nCapacity >= 0)
        {
            Element_1402C46B0* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = 0;
        }
    }
};

// Frees each element's buffer, then the array's own storage.
// 0x00000001402C46B0
void sub_00000001402C46B0(Array_1402C46B0* pArray)
{
    Element_1402C46B0* pEnd = pArray->pData + pArray->nCount;
    for (Element_1402C46B0* p = pArray->pData; p != pEnd; ++p)
        p->tBuffer.Release();
    pArray->Release();
}
