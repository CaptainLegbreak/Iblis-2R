struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413FDFD0(Pair* pOut);   // 0x00000001413FDFD0

// 0x00000001413FE810
Pair* sub_00000001413FE810(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413FDFD0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
