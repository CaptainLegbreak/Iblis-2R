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
struct Record_14069FE40;
void sub_000000014069FE40(Record_14069FE40* pFirst, Record_14069FE40* pLast);   // 0x000000014069FE40

// 0x00000001406A0ED0
Record_1406A0ED0* sub_00000001406A0ED0_MoveRange(void*, Record_1406A0ED0* pFirst, Record_1406A0ED0* pLast, Record_1406A0ED0* pDest)
{
    if (pFirst != pLast)
    {
        unsigned long long nOffset = (unsigned long long)pFirst - (unsigned long long)pDest;
        for (; (unsigned long long)pDest + nOffset != (unsigned long long)pLast; ++pDest)
        {
            pDest->tArray.pData = pDest->aStorage;
            pDest->tArray.nCount = 0;
            pDest->tArray.nCapacity = 0x8000000000000010ull;
            sub_0000000140510310(&pDest->tArray, (Member38_14050F630*)((unsigned long long)pDest + nOffset));
        }
    }
    sub_000000014069FE40((Record_14069FE40*)pDest, (Record_14069FE40*)pDest);
    return pDest;
}
