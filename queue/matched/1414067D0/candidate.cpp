struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141405590(Pair* pOut);   // 0x0000000141405590

// 0x00000001414067D0
Pair* sub_00000001414067D0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141405590(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
