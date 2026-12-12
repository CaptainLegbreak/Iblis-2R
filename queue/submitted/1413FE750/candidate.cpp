struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413FE1E0(Pair* pOut);   // 0x00000001413FE1E0

// 0x00000001413FE750
Pair* sub_00000001413FE750(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413FE1E0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
