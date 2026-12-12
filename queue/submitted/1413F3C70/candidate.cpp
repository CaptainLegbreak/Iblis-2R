struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413F3A10(Pair* pOut);   // 0x00000001413F3A10

// 0x00000001413F3C70
Pair* sub_00000001413F3C70(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413F3A10(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
