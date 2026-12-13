struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141405870(Pair* pOut);   // 0x0000000141405870

// 0x0000000141406710
Pair* sub_0000000141406710(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141405870(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
