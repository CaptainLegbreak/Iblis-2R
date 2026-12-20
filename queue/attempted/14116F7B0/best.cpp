struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14116F7B0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    unsigned long long nReserved;           // 0x18
};

struct Deque_14116F7B0
{
    Element_14116F7B0** ppMap;              // 0x00, blocks of 8 elements
    unsigned long long nMapSize;            // 0x08, a power of two
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18
};

// The deque's destructor: frees each element's owned storage, then every block of the map, then the map.
// 0x000000014116F7B0
void sub_000000014116F7B0(Deque_14116F7B0* pThis)
{
    unsigned long long nBegin = pThis->nOffset;
    unsigned long long nEnd = nBegin + pThis->nSize;
    for (unsigned long long i = nBegin; i != nEnd; ++i)
    {
        Element_14116F7B0* pElement = &pThis->ppMap[(i >> 3) & (pThis->nMapSize - 1)][i & 7];
        if (pElement->nHandle >= 0)
        {
            void* pMemory = pElement->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pElement->pData = 0;
        }
    }
    for (unsigned long long i = 0; i < pThis->nMapSize; ++i)
    {
        void* pBlock = pThis->ppMap[i];
        sub_0000000140BB4BD0()->Free(pBlock);
    }
    void* pMap = pThis->ppMap;
    sub_0000000140BB4BD0()->Free(pMap);
}
