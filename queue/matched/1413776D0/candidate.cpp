struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141376E30(Pair* pOut);   // 0x0000000141376E30

// 0x00000001413776D0
Pair* sub_00000001413776D0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141376E30(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
