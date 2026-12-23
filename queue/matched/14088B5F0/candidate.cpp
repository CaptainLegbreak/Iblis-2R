struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Object_88BA30;
Object_88BA30*sub_000000014088BA30(Object_88BA30*p,unsigned int flags);   // 0x000000014088BA30

struct Element_14088B5F0 { char aData[0x88]; };

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14088B5F0
{
    Element_14088B5F0* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Destroys every element, frees the storage if the array owns it, and clears the data pointer.
// 0x000000014088B5F0
void sub_000000014088B5F0(Array_14088B5F0* pArray)
{
    Element_14088B5F0* pEnd = pArray->pData + pArray->nCount;
    for (Element_14088B5F0* p = pArray->pData; p != pEnd; ++p)
        sub_000000014088BA30((Object_88BA30*)p, 0);
    if (!pArray->bNotOwned)
    {
        void* pOld = pArray->pData;
        sub_0000000140BB4BD0()->Free(pOld);
        pArray->pData = 0;
    }
}
