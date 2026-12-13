struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141405D00(Pair* pOut);   // 0x0000000141405D00

// 0x00000001414064B0
Pair* sub_00000001414064B0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141405D00(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
