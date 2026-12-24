struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141371820(Pair* pOut);   // 0x0000000141371820

// 0x0000000141371990
Pair* sub_0000000141371990(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141371820(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
