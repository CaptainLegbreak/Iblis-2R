struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Vector_1405C9A30
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10, top bit set when the buffer is not owned
};

void sub_00000001405C9AC0(Vector_1405C9A30* pDst, Vector_1405C9A30* pSrc);   // 0x00000001405C9AC0
struct Record_1405C9A30;
Record_1405C9A30* sub_00000001405C9A30(Record_1405C9A30* pDst, Record_1405C9A30* pSrc);   // 0x00000001405C9A30

inline void AssignList_1405C9A30(Vector_1405C9A30* pDst, Vector_1405C9A30* pSrc)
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

// A record with eight list entries stored inline.
struct Vector2_1405C8EC0 { float x, y; };
struct Record_1405C8EC0
{
    unsigned char nType;    // 0x00
    Vector2_1405C8EC0 tPos; // 0x04
    int n0C;                // 0x0C
    int n10;                // 0x10
    Vector_1405C9A30 tList; // 0x18
    char aStorage[0x520];   // 0x30
};

struct Owner_1405C8EC0
{
    char aUnk00[0x38];
    Record_1405C8EC0* pFirst;               // 0x38
};

// Swaps two records of the vector through a temporary.
// 0x00000001405C8EC0
void sub_00000001405C8EC0(Owner_1405C8EC0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Record_1405C8EC0* pA = &pThis->pFirst[nFirst];
    Record_1405C8EC0* pB = &pThis->pFirst[nSecond];
    Record_1405C8EC0 tTemp;
    tTemp.tList.nSize = 0;
    tTemp.nType = pA->nType;
    tTemp.tPos = pA->tPos;
    tTemp.n0C = pA->n0C;
    tTemp.n10 = pA->n10;
    tTemp.tList.pData = tTemp.aStorage;
    tTemp.tList.nCapacity = (long long)0x8000000000000008ull;
    sub_00000001405C9AC0(&tTemp.tList, &pA->tList);
    sub_00000001405C9A30((Record_1405C9A30*)pA, (Record_1405C9A30*)pB);
    pB->nType = tTemp.nType;
    pB->tPos = tTemp.tPos;
    pB->n0C = tTemp.n0C;
    pB->n10 = tTemp.n10;
    AssignList_1405C9A30(&pB->tList, &tTemp.tList);
    if (tTemp.tList.nCapacity >= 0)
    {
        void* pData = tTemp.tList.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}
