struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141329510(Pair* pOut);   // 0x0000000141329510

// 0x0000000141329850
Pair* sub_0000000141329850(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141329510(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
