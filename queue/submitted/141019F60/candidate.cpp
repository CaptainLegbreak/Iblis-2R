// 0x0000000141019F60: when the first list is not empty, passes it on with its count tripled, together with the two strided streams.

struct List_141019F60
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};

struct Stream_141019F60
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

void sub_000000014107AB90(void* pOut, const List_141019F60* pList, void* pSecond, unsigned int nSecondStride, void* pThird, unsigned int nThirdStride, int nFlags, int nOffset);   // 0x000000014107AB90

// 0x0000000141019F60
void sub_0000000141019F60(const List_141019F60* pList, const Stream_141019F60* pSecond, const Stream_141019F60* pThird, void* pOut)
{
    List_141019F60 tList = *pList;
    Stream_141019F60 tSecond = *pSecond;
    Stream_141019F60 tThird = *pThird;
    if (tList.nCount)
    {
        List_141019F60 tScaled;
        tScaled.pData = tList.pData;
        tScaled.nCount = tList.nCount * 3;
        sub_000000014107AB90(pOut, &tScaled, tSecond.pData, tSecond.nStride, tThird.pData, tThird.nStride, 0, 0);
    }
}
