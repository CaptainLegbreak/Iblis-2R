// 0x0000000140F95C90: when the first list is not empty, passes it on with its count tripled, together with the two strided streams.

struct List_140F95C90
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};

struct Stream_140F95C90
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

void sub_0000000140FF68C0(void* pOut, const List_140F95C90* pList, void* pSecond, unsigned int nSecondStride, void* pThird, unsigned int nThirdStride, int nFlags, int nOffset);   // 0x0000000140FF68C0

// 0x0000000140F95C90
void sub_0000000140F95C90(const List_140F95C90* pList, const Stream_140F95C90* pSecond, const Stream_140F95C90* pThird, void* pOut)
{
    List_140F95C90 tList = *pList;
    Stream_140F95C90 tSecond = *pSecond;
    Stream_140F95C90 tThird = *pThird;
    if (tList.nCount)
    {
        List_140F95C90 tScaled;
        tScaled.pData = tList.pData;
        tScaled.nCount = tList.nCount * 3;
        sub_0000000140FF68C0(pOut, &tScaled, tSecond.pData, tSecond.nStride, tThird.pData, tThird.nStride, 0, 0);
    }
}
