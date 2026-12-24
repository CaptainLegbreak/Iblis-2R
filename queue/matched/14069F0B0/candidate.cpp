struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

struct Element_140510D30
{
    char _unk0x00[0x10];
};

struct Member38_14050F630
{
    Element_140510D30* pData;
    unsigned long long nCount;
    long long nCapacity;
};

struct Record_1406A0ED0
{
    Member38_14050F630 tArray;
    Element_140510D30 aStorage[16];
};

void sub_0000000140510310(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510310
Member38_14050F630* sub_0000000140510D30(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510D30

// Destroys the elements and frees owned storage.
inline void Release_14069F0B0(Member38_14050F630* pArray)
{
    sub_00000001404D9940((SharedPtr_1404D9940*)pArray->pData, (SharedPtr_1404D9940*)(pArray->pData + pArray->nCount));
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Owner_14069F0B0
{
    char aUnk00[0x38];
    Record_1406A0ED0* pFirst;               // 0x38
};

// Swaps two entries of the vector of 0x118-byte small arrays through a temporary.
// 0x000000014069F0B0
void sub_000000014069F0B0(Owner_14069F0B0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Record_1406A0ED0* pA = &pThis->pFirst[nFirst];
    Record_1406A0ED0* pB = &pThis->pFirst[nSecond];
    Record_1406A0ED0 tTemp;
    tTemp.tArray.pData = tTemp.aStorage;
    tTemp.tArray.nCount = 0;
    tTemp.tArray.nCapacity = 0x8000000000000010ull;
    sub_0000000140510310(&tTemp.tArray, &pA->tArray);
    sub_0000000140510D30(&pA->tArray, &pB->tArray);
    if (pB != &tTemp)
    {
        Member38_14050F630* pArray = &pB->tArray;
        sub_00000001404D9940((SharedPtr_1404D9940*)pArray->pData, (SharedPtr_1404D9940*)(pArray->pData + pArray->nCount));
        if (pArray->nCapacity >= 0)
        {
            void* pMemory = pArray->pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pArray->pData = nullptr;
        }
        sub_0000000140510310(pArray, &tTemp.tArray);
    }
    Release_14069F0B0(&tTemp.tArray);
}
