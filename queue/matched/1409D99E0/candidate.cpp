struct Writer_1409E4F40
{
    char aPad000[0x98];
    void* p98;                              // +0x98
};

struct Source_1409E4F40;
struct Item_1409E4F40;
void sub_00000001409E4F40(Writer_1409E4F40* pWriter, const Source_1409E4F40* pSource, unsigned int nSlot, unsigned int nOffset, int nBaseAdd, unsigned int nCount, const Item_1409E4F40* pItems);   // 0x00000001409E4F40

// 0x00000001409D99E0
void sub_00000001409D99E0(Writer_1409E4F40* pContext, int nFirst, int nSecond, int nThird, int nFourth, void* pFifth)
{
    sub_00000001409E4F40(pContext, (const Source_1409E4F40*)pContext->p98, nFirst, nSecond, nThird, nFourth, (const Item_1409E4F40*)pFifth);
}
