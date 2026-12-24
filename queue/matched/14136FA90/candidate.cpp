struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_000000014136F070(Pair* pOut);   // 0x000000014136F070

// 0x000000014136FA90
Pair* sub_000000014136FA90(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014136F070(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
