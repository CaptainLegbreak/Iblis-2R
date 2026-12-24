// 0x0000000140F95A80: when the first list is not empty, passes it on together with the two strided streams.

struct List_140F95A80
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};

struct Stream_140F95A80
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

void sub_0000000140FF6730(void* pOut, const List_140F95A80* pList, void* pSecond, unsigned int nSecondStride, void* pThird, unsigned int nThirdStride, int nFlags, int nOffset);   // 0x0000000140FF6730

// 0x0000000140F95A80
void sub_0000000140F95A80(const List_140F95A80* pList, const Stream_140F95A80* pSecond, const Stream_140F95A80* pThird, void* pOut)
{
    List_140F95A80 tList = *pList;
    Stream_140F95A80 tSecond = *pSecond;
    Stream_140F95A80 tThird = *pThird;
    if (tList.nCount)
    {
        List_140F95A80 tScaled;
        tScaled.pData = tList.pData;
        tScaled.nCount = tList.nCount;
        sub_0000000140FF6730(pOut, &tScaled, tSecond.pData, tSecond.nStride, tThird.pData, tThird.nStride, 0, 0);
    }
}
