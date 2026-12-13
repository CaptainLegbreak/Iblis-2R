// Copies the int array's elements to pDest, then frees its storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IntArray_00000001402675C0
{
    int* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x00000001402675C0
void sub_00000001402675C0(IntArray_00000001402675C0* pArray, int* pDest)
{
    for (int* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        *pDest++ = *p;
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
