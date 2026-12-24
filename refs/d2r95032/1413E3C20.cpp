struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413E2E30(Pair* pOut);   // 0x00000001413E2E30

// 0x00000001413E3C20
Pair* sub_00000001413E3C20(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413E2E30(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
