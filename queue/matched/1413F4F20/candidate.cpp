struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413F4C60(Pair* pOut);   // 0x00000001413F4C60

// 0x00000001413F4F20
Pair* sub_00000001413F4F20(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413F4C60(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
