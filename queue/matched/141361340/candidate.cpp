struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_000000014135FE50(Pair* pOut);   // 0x000000014135FE50

// 0x0000000141361340
Pair* sub_0000000141361340(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014135FE50(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
