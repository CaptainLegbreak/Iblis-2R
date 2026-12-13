struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141405AA0(Pair* pOut);   // 0x0000000141405AA0

// 0x00000001414065B0
Pair* sub_00000001414065B0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141405AA0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
