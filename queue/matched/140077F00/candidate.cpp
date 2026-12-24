// Destroys each 0x78-byte element (0x140078490), then frees the array's storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140078490
{
    unsigned char aData[0x78];
};
void sub_0000000140078490(Object_140078490* pThis);   // 0x0000000140078490

struct Array_0000000140077F00
{
    Object_140078490* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x0000000140077F00
void sub_0000000140077F00(Array_0000000140077F00* pArray)
{
    for (Object_140078490* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        sub_0000000140078490(p);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
