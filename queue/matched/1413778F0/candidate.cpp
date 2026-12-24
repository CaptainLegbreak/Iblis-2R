struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141376A60(Pair* pOut);   // 0x0000000141376A60

// 0x00000001413778F0
Pair* sub_00000001413778F0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141376A60(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
