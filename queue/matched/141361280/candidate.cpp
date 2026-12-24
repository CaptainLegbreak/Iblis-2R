struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141360060(Pair* pOut);   // 0x0000000141360060

// 0x0000000141361280
Pair* sub_0000000141361280(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141360060(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
