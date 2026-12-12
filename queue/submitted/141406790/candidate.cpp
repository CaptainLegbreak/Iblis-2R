struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141405700(Pair* pOut);   // 0x0000000141405700

// 0x0000000141406790
Pair* sub_0000000141406790(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141405700(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
