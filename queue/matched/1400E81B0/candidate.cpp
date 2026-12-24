// Copies the byte array's bytes to pDest, then frees its storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct ByteArray_00000001400E81B0
{
    unsigned char* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x00000001400E81B0
void sub_00000001400E81B0(ByteArray_00000001400E81B0* pArray, unsigned char* pDest)
{
    for (unsigned char* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        *pDest++ = *p;
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
