struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_000000014136F120(Pair* pOut);   // 0x000000014136F120

// 0x000000014136FA50
Pair* sub_000000014136FA50(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014136F120(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
