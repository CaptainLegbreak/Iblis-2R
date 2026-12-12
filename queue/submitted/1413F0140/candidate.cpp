struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413EED30(Pair* pOut);   // 0x00000001413EED30

// 0x00000001413F0140
Pair* sub_00000001413F0140(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413EED30(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
