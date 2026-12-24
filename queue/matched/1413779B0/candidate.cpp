struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141376780(Pair* pOut);   // 0x0000000141376780

// 0x00000001413779B0
Pair* sub_00000001413779B0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141376780(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
