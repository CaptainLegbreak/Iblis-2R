struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141376D80(Pair* pOut);   // 0x0000000141376D80

// 0x0000000141377710
Pair* sub_0000000141377710(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141376D80(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
