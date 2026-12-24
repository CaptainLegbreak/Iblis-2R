struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141327460(Pair* pOut);   // 0x0000000141327460

// 0x00000001413278B0
Pair* sub_00000001413278B0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141327460(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
