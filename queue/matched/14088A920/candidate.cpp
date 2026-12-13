struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014084CCB0(void* pData);   // 0x000000014084CCB0

struct Element_14088A920
{
    void* pData;                                // 0x00
    unsigned long long nValue;                  // 0x08
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14088A920
{
    Element_14088A920* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Releases each element's data, frees the storage if the array owns it, and clears the data pointer.
// 0x000000014088A920
void sub_000000014088A920(Array_14088A920* pArray)
{
    Element_14088A920* pEnd = pArray->pData + pArray->nCount;
    for (Element_14088A920* p = pArray->pData; p != pEnd; ++p)
    {
        if (p->pData)
            sub_000000014084CCB0(p->pData);
    }
    if (!pArray->bNotOwned)
    {
        void* pOld = pArray->pData;
        sub_0000000140BB4BD0()->Free(pOld);
        pArray->pData = 0;
    }
}
