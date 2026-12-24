struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141329180(Pair* pOut);   // 0x0000000141329180

// 0x0000000141329990
Pair* sub_0000000141329990(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141329180(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
