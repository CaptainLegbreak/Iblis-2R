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
struct Record_1406393A0;
Record_1406393A0* sub_00000001406393A0(Record_1406393A0* pDst, Record_1406393A0* pSrc);   // 0x00000001406393A0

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

// A record with eight list entries stored inline.
struct Vector2_140638830 { float x, y; };
struct Record_140638830
{
    unsigned char nType;    // 0x00
    Vector2_140638830 tPos; // 0x04
    int n0C;                // 0x0C
    int n10;                // 0x10
    Vector_1406393A0 tList; // 0x18
    char aStorage[0x520];   // 0x30
};

struct Owner_140638830
{
    char aUnk00[0x38];
    Record_140638830* pFirst;               // 0x38
};

// Swaps two records of the vector through a temporary.
// 0x0000000140638830
void sub_0000000140638830(Owner_140638830* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Record_140638830* pA = &pThis->pFirst[nFirst];
    Record_140638830* pB = &pThis->pFirst[nSecond];
    Record_140638830 tTemp;
    tTemp.tList.nSize = 0;
    tTemp.nType = pA->nType;
    tTemp.tPos = pA->tPos;
    tTemp.n0C = pA->n0C;
    tTemp.n10 = pA->n10;
    tTemp.tList.pData = tTemp.aStorage;
    tTemp.tList.nCapacity = (long long)0x8000000000000008ull;
    sub_0000000140639430(&tTemp.tList, &pA->tList);
    sub_00000001406393A0((Record_1406393A0*)pA, (Record_1406393A0*)pB);
    pB->nType = tTemp.nType;
    pB->tPos = tTemp.tPos;
    pB->n0C = tTemp.n0C;
    pB->n10 = tTemp.n10;
    AssignList_1406393A0(&pB->tList, &tTemp.tList);
    if (tTemp.tList.nCapacity >= 0)
    {
        void* pData = tTemp.tList.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
