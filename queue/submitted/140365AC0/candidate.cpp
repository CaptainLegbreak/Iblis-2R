void sub_0000000140364590(void* pFirst, void* pItem, int* pThirdPtr, void* pSecond, int nThird, int nFourth);   // 0x0000000140364590

struct Captures_0000000140365AC0
{
    void* pVtable;
    void** ppFirst;
    void** ppSecond;
    int* pThird;
    int* pFourth;
};

// 0x0000000140365AC0
void sub_0000000140365AC0(Captures_0000000140365AC0* pCaptures, void** ppItem)
{
    sub_0000000140364590(*pCaptures->ppFirst, *ppItem, pCaptures->pThird, *pCaptures->ppSecond, *pCaptures->pThird, *pCaptures->pFourth);
}
