struct Writer_1409E4E60
{
    char aPad000[0x98];
    void* p98;                              // +0x98
};

struct Source_1409E4E60;
struct Item_1409E4E60;
void sub_00000001409E4E60(Writer_1409E4E60* pWriter, const Source_1409E4E60* pSource, unsigned int nSlot, unsigned int nOffset, int nBaseAdd, unsigned int nCount, const Item_1409E4E60* const* ppItems);   // 0x00000001409E4E60

// 0x00000001409D99A0
void sub_00000001409D99A0(Writer_1409E4E60* pContext, int nFirst, int nSecond, int nThird, int nFourth, void* pFifth)
{
    sub_00000001409E4E60(pContext, (const Source_1409E4E60*)pContext->p98, nFirst, nSecond, nThird, nFourth, (const Item_1409E4E60*const*)pFifth);
}
