struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_000000014138B790(Pair* pOut);   // 0x000000014138B790

// 0x000000014138B960
Pair* sub_000000014138B960(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014138B790(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
