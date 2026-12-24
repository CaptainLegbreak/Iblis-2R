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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// A string: its heap block goes back to the engine allocator unless the capacity is negative.
struct String_14005CCD0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0x10];                         // 0x18
    ~String_14005CCD0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Array_14005CE30
{
    String_14005CCD0* pData;                    // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void* sub_000000014005CE30(Array_14005CE30* pArray, unsigned long long nRequired);   // 0x000000014005CE30
void sub_000000014005CF80(String_14005CCD0* pFirst, String_14005CCD0* pLast, String_14005CCD0* pDest);   // 0x000000014005CF80
// 0x000000014005CCD0
void sub_000000014005CCD0(Array_14005CE30* pArray, unsigned long long nRequired)
{
    if (nRequired <= pArray->nCapacity)
        return;
    String_14005CCD0* pNew = static_cast<String_14005CCD0*>(sub_000000014005CE30(pArray, nRequired));
    sub_000000014005CF80(pArray->pData, pArray->pData + pArray->nCount, pNew);
    for (String_14005CCD0 *p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        p->~String_14005CCD0();
    if (!pArray->bNotOwned)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    pArray->pData = pNew;
    pArray->bNotOwned = 0;
}
