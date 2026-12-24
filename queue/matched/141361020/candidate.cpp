struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141360540(Pair* pOut);   // 0x0000000141360540

// 0x0000000141361020
Pair* sub_0000000141361020(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141360540(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
