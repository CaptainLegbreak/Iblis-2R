struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413FDE70(Pair* pOut);   // 0x00000001413FDE70

// 0x00000001413FE890
Pair* sub_00000001413FE890(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413FDE70(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
