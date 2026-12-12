struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413F8C60(Pair* pOut);   // 0x00000001413F8C60

// 0x00000001413F8E20
Pair* sub_00000001413F8E20(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413F8C60(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
