struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_1402BE910
{
    unsigned char a[0x4c];
};

struct Array_1402BE910
{
    Entry_1402BE910* pData;     // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

// Copies the array's entries out to pDest, then frees its storage when it owns it.
// 0x00000001402BE910
void sub_00000001402BE910(Array_1402BE910* pArray, Entry_1402BE910* pDest)
{
    Entry_1402BE910* pEnd = pArray->pData + pArray->nSize;
    for (Entry_1402BE910* p = pArray->pData; p != pEnd; ++p, ++pDest)
        *pDest = *p;
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = 0;
    }
}
