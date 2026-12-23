struct Element_1408C9850
{
    char _unk0x00[0x138];
};

struct Array_1408C9850
{
    Element_1408C9850* pData;
    unsigned long long nCount;
    long long nCapacity;
};

struct Record_1408C9850
{
    Array_1408C9850 tArray;
    Element_1408C9850 aStorage[2];         // 0x18
    bool bFlag;                            // 0x288
};

struct Array_1405A37A0;
void sub_00000001405A37A0(Array_1405A37A0* pThis, Array_1405A37A0* pOther);   // 0x00000001405A37A0
struct Entry_1405B70D0;
void sub_00000001405B70D0(Entry_1405B70D0* pFirst, Entry_1405B70D0* pLast);   // 0x00000001405B70D0

// 0x00000001408C9850
Record_1408C9850* sub_00000001408C9850_MoveRange(void*, Record_1408C9850* pFirst, Record_1408C9850* pLast, Record_1408C9850* pDest)
{
    if (pFirst != pLast)
    {
        unsigned long long nOffset = (unsigned long long)pFirst - (unsigned long long)pDest;
        for (; (unsigned long long)pDest + nOffset != (unsigned long long)pLast; ++pDest)
        {
            pDest->tArray.pData = pDest->aStorage;
            pDest->tArray.nCount = 0;
            pDest->tArray.nCapacity = 0x8000000000000002ull;
            sub_00000001405A37A0(reinterpret_cast<Array_1405A37A0*>(&pDest->tArray), (Array_1405A37A0*)(reinterpret_cast<Array_1405A37A0*>(((unsigned long long)pDest + nOffset))));
            pDest->bFlag = reinterpret_cast<Record_1408C9850*>((unsigned long long)pDest + nOffset)->bFlag;
        }
    }
    sub_00000001405B70D0(reinterpret_cast<Entry_1405B70D0*>(pDest), reinterpret_cast<Entry_1405B70D0*>(pDest));
    return pDest;
}
