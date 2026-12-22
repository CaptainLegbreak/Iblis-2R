// Reserves room for at least nRequired 0x28-byte strings: allocates the grown block, moves the strings over,
// destroys the old ones and frees the old block when the array owns it.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// A string: its heap block goes back to the engine allocator unless the capacity is negative.
struct String_14005CCC0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0x10];                         // 0x18
    ~String_14005CCC0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Array_14005CE20
{
    String_14005CCC0* pData;                    // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void* sub_000000014005CE20(Array_14005CE20* pArray, unsigned long long nRequired);   // 0x000000014005CE20
void sub_000000014005CFA0(String_14005CCC0* pFirst, String_14005CCC0* pLast, String_14005CCC0* pDest);   // 0x000000014005CFA0
// 0x000000014005CCC0
void sub_000000014005CCC0(Array_14005CE20* pArray, unsigned long long nRequired)
{
    if (nRequired <= pArray->nCapacity)
        return;
    String_14005CCC0* pNew = static_cast<String_14005CCC0*>(sub_000000014005CE20(pArray, nRequired));
    sub_000000014005CFA0(pArray->pData, pArray->pData + pArray->nCount, pNew);
    for (String_14005CCC0 *p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        p->~String_14005CCC0();
    if (!pArray->bNotOwned)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    pArray->pData = pNew;
    pArray->bNotOwned = 0;
}
