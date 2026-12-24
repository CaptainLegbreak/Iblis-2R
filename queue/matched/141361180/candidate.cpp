struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141360330(Pair* pOut);   // 0x0000000141360330

// 0x0000000141361180
Pair* sub_0000000141361180(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141360330(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
