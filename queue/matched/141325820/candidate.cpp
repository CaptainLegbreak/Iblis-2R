struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141325500(Pair* pOut);   // 0x0000000141325500

// 0x0000000141325820
Pair* sub_0000000141325820(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141325500(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
