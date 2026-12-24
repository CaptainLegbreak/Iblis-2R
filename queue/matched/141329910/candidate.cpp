struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413292F0(Pair* pOut);   // 0x00000001413292F0

// 0x0000000141329910
Pair* sub_0000000141329910(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413292F0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
