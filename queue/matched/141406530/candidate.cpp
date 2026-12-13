struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141405B90(Pair* pOut);   // 0x0000000141405B90

// 0x0000000141406530
Pair* sub_0000000141406530(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141405B90(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
