struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413FE130(Pair* pOut);   // 0x00000001413FE130

// 0x00000001413FE790
Pair* sub_00000001413FE790(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413FE130(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
