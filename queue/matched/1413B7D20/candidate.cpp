struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413B7510(Pair* pOut);   // 0x00000001413B7510

// 0x00000001413B7D20
Pair* sub_00000001413B7D20(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413B7510(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
