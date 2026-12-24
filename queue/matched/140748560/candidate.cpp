// 0x0000000140748560: destroys each 0x258-byte element through its virtual destructor, then frees owned storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140748560
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy(int nFlags);

    char aData[0x250];
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140748560
{
    Element_140748560* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x0000000140748560
void sub_0000000140748560(Array_140748560* pArray)
{
    Element_140748560* pEnd = pArray->pData + pArray->nCount;
    for (Element_140748560* p = pArray->pData; p != pEnd; ++p)
        p->Destroy(0);
    if (!pArray->bNotOwned)
    {
        void* pOld = pArray->pData;
        sub_0000000140B3AC60()->Free(pOld);
        pArray->pData = 0;
    }
}
