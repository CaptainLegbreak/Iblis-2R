struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14116F730
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    unsigned long long nReserved;           // 0x18
};

struct Deque_14116F730
{
    Element_14116F730** ppMap;              // 0x00, blocks of 8 elements
    unsigned long long nMapSize;            // 0x08, a power of two
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18
};

// Removes the first element of the deque, freeing its owned storage.
// 0x000000014116F730
void sub_000000014116F730(Deque_14116F730* pThis)
{
    Element_14116F730* pFront = &pThis->ppMap[(pThis->nOffset >> 3) & (pThis->nMapSize - 1)][pThis->nOffset & 7];
    if (pFront->nHandle >= 0)
    {
        void* pMemory = pFront->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pFront->pData = 0;
    }
    --pThis->nSize;
    ++pThis->nOffset;
}
