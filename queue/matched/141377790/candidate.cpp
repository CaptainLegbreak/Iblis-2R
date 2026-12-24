struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141376C90(Pair* pOut);   // 0x0000000141376C90

// 0x0000000141377790
Pair* sub_0000000141377790(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141376C90(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
