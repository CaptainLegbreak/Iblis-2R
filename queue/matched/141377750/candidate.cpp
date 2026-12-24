struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141376830(Pair* pOut);   // 0x0000000141376830

// 0x0000000141377750
Pair* sub_0000000141377750(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141376830(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
