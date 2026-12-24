struct Element_1406A0680
{
    char _unk0x00[0x04];
};

struct Array_1406A0680
{
    Element_1406A0680* pData;
    unsigned long long nCount;
    long long nCapacity;
};

struct Record_1406A0680
{
    Array_1406A0680 tArray;
    Element_1406A0680 aStorage[4];
};

struct Array_140208280;
void sub_0000000140208280(Array_140208280* pThis, Array_140208280* pOther);   // 0x0000000140208280
struct Element_140528A30;
void sub_0000000140528A30(Element_140528A30* pFirst, Element_140528A30* pLast);   // 0x0000000140528A30

// 0x00000001406A0680
Record_1406A0680* sub_00000001406A0680_MoveRange(void*, Record_1406A0680* pFirst, Record_1406A0680* pLast, Record_1406A0680* pDest)
{
    if (pFirst != pLast)
    {
        unsigned long long nOffset = (unsigned long long)pFirst - (unsigned long long)pDest;
        for (; (unsigned long long)pDest + nOffset != (unsigned long long)pLast; ++pDest)
        {
            pDest->tArray.pData = pDest->aStorage;
            pDest->tArray.nCount = 0;
            pDest->tArray.nCapacity = 0x8000000000000004ull;
            sub_0000000140208280(reinterpret_cast<Array_140208280*>(&pDest->tArray), reinterpret_cast<Array_140208280*>(((unsigned long long)pDest + nOffset)));
        }
    }
    sub_0000000140528A30(reinterpret_cast<Element_140528A30*>(pDest), reinterpret_cast<Element_140528A30*>(pDest));
    return pDest;
}
