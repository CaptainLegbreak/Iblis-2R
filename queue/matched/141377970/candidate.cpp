struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413768F0(Pair* pOut);   // 0x00000001413768F0

// 0x0000000141377970
Pair* sub_0000000141377970(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413768F0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
