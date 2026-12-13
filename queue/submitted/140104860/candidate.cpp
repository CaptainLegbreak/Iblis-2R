// Copies the byte array's bytes to pDest, then frees its storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ByteArray_0000000140104860
{
    unsigned char* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x0000000140104860
void sub_0000000140104860(ByteArray_0000000140104860* pArray, unsigned char* pDest)
{
    for (unsigned char* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        *pDest++ = *p;
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
