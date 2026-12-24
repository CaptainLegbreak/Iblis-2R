struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141327520(Pair* pOut);   // 0x0000000141327520

// 0x0000000141327870
Pair* sub_0000000141327870(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141327520(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
