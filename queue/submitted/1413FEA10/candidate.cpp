struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413FDDB0(Pair* pOut);   // 0x00000001413FDDB0

// 0x00000001413FEA10
Pair* sub_00000001413FEA10(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413FDDB0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
