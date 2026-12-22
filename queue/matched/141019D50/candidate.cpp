// 0x0000000141019D50: when the first list is not empty, passes it on together with the two strided streams.

struct List_141019D50
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};

struct Stream_141019D50
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

void sub_000000014107AA00(void* pOut, const List_141019D50* pList, void* pSecond, unsigned int nSecondStride, void* pThird, unsigned int nThirdStride, int nFlags, int nOffset);   // 0x000000014107AA00

// 0x0000000141019D50
void sub_0000000141019D50(const List_141019D50* pList, const Stream_141019D50* pSecond, const Stream_141019D50* pThird, void* pOut)
{
    List_141019D50 tList = *pList;
    Stream_141019D50 tSecond = *pSecond;
    Stream_141019D50 tThird = *pThird;
    if (tList.nCount)
    {
        List_141019D50 tScaled;
        tScaled.pData = tList.pData;
        tScaled.nCount = tList.nCount;
        sub_000000014107AA00(pOut, &tScaled, tSecond.pData, tSecond.nStride, tThird.pData, tThird.nStride, 0, 0);
    }
}
