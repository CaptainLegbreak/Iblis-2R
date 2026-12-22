struct Element_140710380
{
    char _unk0x00[0x04];
};

struct Array_140710380
{
    Element_140710380* pData;
    unsigned long long nCount;
    long long nCapacity;
};

struct Record_140710380
{
    Array_140710380 tArray;
    Element_140710380 aStorage[4];
};

struct Array_140956050;
void sub_000000014024D5D0(Array_140956050* pThis, Array_140956050* pRight);   // 0x000000014024D5D0
struct Element_140597360;
void sub_0000000140597360(Element_140597360* pFirst, Element_140597360* pLast);   // 0x0000000140597360

// 0x0000000140710380
Record_140710380* sub_0000000140710380_MoveRange(void*, Record_140710380* pFirst, Record_140710380* pLast, Record_140710380* pDest)
{
    if (pFirst != pLast)
    {
        unsigned long long nOffset = (unsigned long long)pFirst - (unsigned long long)pDest;
        for (; (unsigned long long)pDest + nOffset != (unsigned long long)pLast; ++pDest)
        {
            pDest->tArray.pData = pDest->aStorage;
            pDest->tArray.nCount = 0;
            pDest->tArray.nCapacity = 0x8000000000000004ull;
            sub_000000014024D5D0(reinterpret_cast<Array_140956050*>(&pDest->tArray), reinterpret_cast<Array_140956050*>(((unsigned long long)pDest + nOffset)));
        }
    }
    sub_0000000140597360(reinterpret_cast<Element_140597360*>(pDest), reinterpret_cast<Element_140597360*>(pDest));
    return pDest;
}
