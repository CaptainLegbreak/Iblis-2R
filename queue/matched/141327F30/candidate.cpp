struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141327E10(Pair* pOut);   // 0x0000000141327E10

// 0x0000000141327F30
Pair* sub_0000000141327F30(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141327E10(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
