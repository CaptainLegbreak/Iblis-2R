struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413293A0(Pair* pOut);   // 0x00000001413293A0

// 0x00000001413298D0
Pair* sub_00000001413298D0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413293A0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
