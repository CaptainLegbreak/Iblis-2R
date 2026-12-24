struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141360110(Pair* pOut);   // 0x0000000141360110

// 0x0000000141361240
Pair* sub_0000000141361240(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141360110(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
