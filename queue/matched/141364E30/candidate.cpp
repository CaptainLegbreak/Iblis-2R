struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141364BD0(Pair* pOut);   // 0x0000000141364BD0

// 0x0000000141364E30
Pair* sub_0000000141364E30(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141364BD0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
