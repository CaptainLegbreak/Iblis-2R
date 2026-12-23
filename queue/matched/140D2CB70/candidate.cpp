struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_140C49070 { 
    ~Object_140C49070();   // 0x0000000140C49070
char aData[0xD28]; };

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140D2CB70
{
    Object_140C49070* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Destroys every element, frees the storage if the array owns it, and clears the data pointer.
// 0x0000000140D2CB70
void sub_0000000140D2CB70(Array_140D2CB70* pArray)
{
    Object_140C49070* pEnd = pArray->pData + pArray->nCount;
    for (Object_140C49070* p = pArray->pData; p != pEnd; ++p)
        p->~Object_140C49070();
    if (!pArray->bNotOwned)
    {
        void* pOld = pArray->pData;
        sub_0000000140BB4BD0()->Free(pOld);
        pArray->pData = 0;
    }
}
