struct Element_140858350
{
    char _unk0x00[0x138];
};

struct Array_140858350
{
    Element_140858350* pData;
    unsigned long long nCount;
    long long nCapacity;
};

struct Record_140858350
{
    Array_140858350 tArray;
    Element_140858350 aStorage[2];         // 0x18
    bool bFlag;                            // 0x288
};

struct Array_140534E70;
void sub_0000000140534E70(Array_140534E70* pThis, Array_140534E70* pOther);   // 0x0000000140534E70
struct Entry_140548600;
void sub_0000000140548600(Entry_140548600* pFirst, Entry_140548600* pLast);   // 0x0000000140548600

// 0x0000000140858350
Record_140858350* sub_0000000140858350_MoveRange(void*, Record_140858350* pFirst, Record_140858350* pLast, Record_140858350* pDest)
{
    if (pFirst != pLast)
    {
        unsigned long long nOffset = (unsigned long long)pFirst - (unsigned long long)pDest;
        for (; (unsigned long long)pDest + nOffset != (unsigned long long)pLast; ++pDest)
        {
            pDest->tArray.pData = pDest->aStorage;
            pDest->tArray.nCount = 0;
            pDest->tArray.nCapacity = 0x8000000000000002ull;
            sub_0000000140534E70(reinterpret_cast<Array_140534E70*>(&pDest->tArray), (Array_140534E70*)(reinterpret_cast<Array_140534E70*>(((unsigned long long)pDest + nOffset))));
            pDest->bFlag = reinterpret_cast<Record_140858350*>((unsigned long long)pDest + nOffset)->bFlag;
        }
    }
    sub_0000000140548600(reinterpret_cast<Entry_140548600*>(pDest), reinterpret_cast<Entry_140548600*>(pDest));
    return pDest;
}
