struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_14025C580
{
    unsigned char a[0x60];
};

struct Array_14025C580
{
    Entry_14025C580* pData;     // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

// Copies the array's entries out to pDest, then frees its storage when it owns it.
// 0x000000014025C580
void sub_000000014025C580(Array_14025C580* pArray, Entry_14025C580* pDest)
{
    Entry_14025C580* pEnd = pArray->pData + pArray->nSize;
    for (Entry_14025C580* p = pArray->pData; p != pEnd; ++p, ++pDest)
        *pDest = *p;
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = 0;
    }
}
