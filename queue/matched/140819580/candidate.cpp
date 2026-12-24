struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_00000001407DBB70(void* pData);   // 0x00000001407DBB70

struct Element_140819580
{
    void* pData;                                // 0x00
    unsigned long long nValue;                  // 0x08
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140819580
{
    Element_140819580* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Releases each element's data, frees the storage if the array owns it, and clears the data pointer.
// 0x0000000140819580
void sub_0000000140819580(Array_140819580* pArray)
{
    Element_140819580* pEnd = pArray->pData + pArray->nCount;
    for (Element_140819580* p = pArray->pData; p != pEnd; ++p)
    {
        if (p->pData)
            sub_00000001407DBB70(p->pData);
    }
    if (!pArray->bNotOwned)
    {
        void* pOld = pArray->pData;
        sub_0000000140B3AC60()->Free(pOld);
        pArray->pData = 0;
    }
}
