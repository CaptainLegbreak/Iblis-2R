struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_000000014136F1D0(Pair* pOut);   // 0x000000014136F1D0

// 0x000000014136FA10
Pair* sub_000000014136FA10(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014136F1D0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
