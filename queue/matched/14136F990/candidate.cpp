struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_000000014136F330(Pair* pOut);   // 0x000000014136F330

// 0x000000014136F990
Pair* sub_000000014136F990(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014136F330(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
