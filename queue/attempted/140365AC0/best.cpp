void sub_0000000140364590(void* pFirst, void* pItem, void* pUnused, void* pSecond, int nThird, int nFourth);   // 0x0000000140364590

struct Captures
{
    void* pVtable;
    void** ppFirst;
    void** ppSecond;
    int* pThird;
    int* pFourth;
};

// 0x0000000140365AC0
void sub_0000000140365AC0(Captures* pCaptures, void** ppItem)
{
    sub_0000000140364590(*pCaptures->ppFirst, *ppItem, nullptr, *pCaptures->ppSecond, *pCaptures->pThird, *pCaptures->pFourth);
}
