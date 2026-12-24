void sub_0000000140319210(void* pFirst, void* pItem, int* pThirdPtr, void* pSecond, int nThird, int nFourth);   // 0x0000000140319210

struct Captures_000000014031A650
{
    void* pVtable;
    void** ppFirst;
    void** ppSecond;
    int* pThird;
    int* pFourth;
};

// 0x000000014031A650
void sub_000000014031A650(Captures_000000014031A650* pCaptures, void** ppItem)
{
    sub_0000000140319210(*pCaptures->ppFirst, *ppItem, pCaptures->pThird, *pCaptures->ppSecond, *pCaptures->pThird, *pCaptures->pFourth);
}
