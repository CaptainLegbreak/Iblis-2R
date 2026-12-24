struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_000000014135FF00(Pair* pOut);   // 0x000000014135FF00

// 0x0000000141361300
Pair* sub_0000000141361300(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014135FF00(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
