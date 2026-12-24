struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141329230(Pair* pOut);   // 0x0000000141329230

// 0x0000000141329950
Pair* sub_0000000141329950(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141329230(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
