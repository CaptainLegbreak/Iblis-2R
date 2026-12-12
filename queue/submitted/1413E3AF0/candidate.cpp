struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413E2FC0(Pair* pOut);   // 0x00000001413E2FC0

// 0x00000001413E3AF0
Pair* sub_00000001413E3AF0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413E2FC0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
