struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1405C9AC0
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10, top bit set when the buffer is not owned
};

void sub_00000001405C9AC0(Array_1405C9AC0* pThis, Array_1405C9AC0* pOther);   // 0x00000001405C9AC0

// The list's copy-assignment, inlined into the record's.
inline void AssignList_1405C9A30(Array_1405C9AC0* pDst, Array_1405C9AC0* pSrc)
{
    if (pDst != pSrc)
    {
        if (pDst->nCapacity >= 0)
        {
            void* pData = pDst->pData;
            sub_0000000140B3AC60()->Free(pData);
            pDst->pData = nullptr;
        }
        sub_00000001405C9AC0(pDst, pSrc);
    }
}

struct Record_1405C9A30
{
    unsigned char nType;    // 0x00
    int n04;                // 0x04
    int n08;                // 0x08
    int n0C;                // 0x0C
    int n10;                // 0x10
    Array_1405C9AC0 tList; // 0x18
};

// Copy-assigns a record: the plain fields, then the list (freeing an owned buffer before the copy).
// 0x00000001405C9A30
Record_1405C9A30* sub_00000001405C9A30(Record_1405C9A30* pDst, Record_1405C9A30* pSrc)
{
    pDst->nType = pSrc->nType;
    pDst->n04 = pSrc->n04;
    pDst->n08 = pSrc->n08;
    pDst->n0C = pSrc->n0C;
    pDst->n10 = pSrc->n10;
    AssignList_1405C9A30(&pDst->tList, &pSrc->tList);
    return pDst;
}
