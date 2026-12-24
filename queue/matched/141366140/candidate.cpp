struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141365E80(Pair* pOut);   // 0x0000000141365E80

// 0x0000000141366140
Pair* sub_0000000141366140(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141365E80(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
