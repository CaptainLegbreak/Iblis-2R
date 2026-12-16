struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1400B0B60
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aTail[0x10];                       // 0x18
};

struct BufferArray_1400B0B60
{
    Buffer_1400B0B60* pItems;               // 0x00
    unsigned long long nCount;              // 0x08
};

// Frees every owned buffer of the array (a negative capacity marks a borrowed one) and empties it.
// 0x00000001400B0B60
void sub_00000001400B0B60(BufferArray_1400B0B60* pArray)
{
    Buffer_1400B0B60* pFirst = pArray->pItems;
    Buffer_1400B0B60* pLast = pFirst + pArray->nCount;
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nCapacity >= 0)
        {
            void* pData = pFirst->pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    pArray->nCount = 0;
}
