struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413FE080(Pair* pOut);   // 0x00000001413FE080

// 0x00000001413FE7D0
Pair* sub_00000001413FE7D0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413FE080(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
