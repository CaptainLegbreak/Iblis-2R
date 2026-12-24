struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141369DA0(Pair* pOut);   // 0x0000000141369DA0

// 0x000000014136A070
Pair* sub_000000014136A070(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141369DA0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
