struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413E3070(Pair* pOut);   // 0x00000001413E3070

// 0x00000001413E3AB0
Pair* sub_00000001413E3AB0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413E3070(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
