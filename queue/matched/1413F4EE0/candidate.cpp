struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413F4D10(Pair* pOut);   // 0x00000001413F4D10

// 0x00000001413F4EE0
Pair* sub_00000001413F4EE0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413F4D10(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
