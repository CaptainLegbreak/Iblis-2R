struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_000000014140F720(Pair* pOut);   // 0x000000014140F720

// 0x000000014140FA30
Pair* sub_000000014140FA30(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014140F720(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
