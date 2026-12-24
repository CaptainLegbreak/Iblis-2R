struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141369E70(Pair* pOut);   // 0x0000000141369E70

// 0x000000014136A030
Pair* sub_000000014136A030(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141369E70(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
