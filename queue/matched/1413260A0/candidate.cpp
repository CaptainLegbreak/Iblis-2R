struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141325F40(Pair* pOut);   // 0x0000000141325F40

// 0x00000001413260A0
Pair* sub_00000001413260A0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141325F40(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
