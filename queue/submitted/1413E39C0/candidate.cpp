struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413E3120(Pair* pOut);   // 0x00000001413E3120

// 0x00000001413E39C0
Pair* sub_00000001413E39C0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413E3120(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
