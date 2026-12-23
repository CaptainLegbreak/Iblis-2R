struct Element_14057F740
{
    char _unk0x00[0x10];
};

struct Member38_14057E040
{
    Element_14057F740* pData;
    unsigned long long nCount;
    long long nCapacity;
};

struct Record_140710BD0
{
    Member38_14057E040 tArray;
    Element_14057F740 aStorage[16];
};

void sub_000000014057ED20(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057ED20
struct Record_14070FB40;
void sub_000000014070FB40(Record_14070FB40* pFirst, Record_14070FB40* pLast);   // 0x000000014070FB40

// 0x0000000140710BD0
Record_140710BD0* sub_0000000140710BD0_MoveRange(void*, Record_140710BD0* pFirst, Record_140710BD0* pLast, Record_140710BD0* pDest)
{
    if (pFirst != pLast)
    {
        unsigned long long nOffset = (unsigned long long)pFirst - (unsigned long long)pDest;
        for (; (unsigned long long)pDest + nOffset != (unsigned long long)pLast; ++pDest)
        {
            pDest->tArray.pData = pDest->aStorage;
            pDest->tArray.nCount = 0;
            pDest->tArray.nCapacity = 0x8000000000000010ull;
            sub_000000014057ED20(&pDest->tArray, (Member38_14057E040*)((unsigned long long)pDest + nOffset));
        }
    }
    sub_000000014070FB40((Record_14070FB40*)pDest, (Record_14070FB40*)pDest);
    return pDest;
}
