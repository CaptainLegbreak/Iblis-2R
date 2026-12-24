struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141380900(Pair* pOut);   // 0x0000000141380900

// 0x0000000141380C10
Pair* sub_0000000141380C10(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141380900(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
