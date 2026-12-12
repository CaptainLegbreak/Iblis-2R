struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413B77E0(Pair* pOut);   // 0x00000001413B77E0

// 0x00000001413B7C20
Pair* sub_00000001413B7C20(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413B77E0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
