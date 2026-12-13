struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413EEDE0(Pair* pOut);   // 0x00000001413EEDE0

// 0x00000001413F0100
Pair* sub_00000001413F0100(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413EEDE0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
