struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_000000014141A5B0(Pair* pOut);   // 0x000000014141A5B0

// 0x000000014141A780
Pair* sub_000000014141A780(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014141A5B0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
