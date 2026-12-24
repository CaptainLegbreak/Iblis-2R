struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141360490(Pair* pOut);   // 0x0000000141360490

// 0x0000000141361060
Pair* sub_0000000141361060(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141360490(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
