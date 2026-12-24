struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_000000014136EFB0(Pair* pOut);   // 0x000000014136EFB0

// 0x000000014136FC10
Pair* sub_000000014136FC10(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014136EFB0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
