struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141365F30(Pair* pOut);   // 0x0000000141365F30

// 0x0000000141366100
Pair* sub_0000000141366100(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141365F30(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
