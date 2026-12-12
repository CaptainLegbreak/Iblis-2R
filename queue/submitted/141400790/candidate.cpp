struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141400620(Pair* pOut);   // 0x0000000141400620

// 0x0000000141400790
Pair* sub_0000000141400790(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141400620(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
