struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141369290(Pair* pOut);   // 0x0000000141369290

// 0x0000000141369450
Pair* sub_0000000141369450(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141369290(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
