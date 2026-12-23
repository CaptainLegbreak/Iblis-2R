struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Vector_1406393A0
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10, top bit set when the buffer is not owned
};

void sub_0000000140639430(Vector_1406393A0* pDst, Vector_1406393A0* pSrc);   // 0x0000000140639430

// The list's copy-assignment, inlined into the record's.
inline void AssignList_1406393A0(Vector_1406393A0* pDst, Vector_1406393A0* pSrc)
{
    if (pDst != pSrc)
    {
        if (pDst->nCapacity >= 0)
        {
            void* pData = pDst->pData;
            sub_0000000140BB4BD0()->Free(pData);
            pDst->pData = nullptr;
        }
        sub_0000000140639430(pDst, pSrc);
    }
}

struct Record_1406393A0
{
    unsigned char nType;    // 0x00
    int n04;                // 0x04
    int n08;                // 0x08
    int n0C;                // 0x0C
    int n10;                // 0x10
    Vector_1406393A0 tList; // 0x18
};

// Copy-assigns a record: the plain fields, then the list (freeing an owned buffer before the copy).
// 0x00000001406393A0
Record_1406393A0* sub_00000001406393A0(Record_1406393A0* pDst, Record_1406393A0* pSrc)
{
    pDst->nType = pSrc->nType;
    pDst->n04 = pSrc->n04;
    pDst->n08 = pSrc->n08;
    pDst->n0C = pSrc->n0C;
    pDst->n10 = pSrc->n10;
    AssignList_1406393A0(&pDst->tList, &pSrc->tList);
    return pDst;
}
