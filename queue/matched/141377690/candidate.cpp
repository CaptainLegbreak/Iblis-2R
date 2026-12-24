struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141376EF0(Pair* pOut);   // 0x0000000141376EF0

// 0x0000000141377690
Pair* sub_0000000141377690(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141376EF0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
