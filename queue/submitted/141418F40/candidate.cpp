struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141418CD0(Pair* pOut);   // 0x0000000141418CD0

// 0x0000000141418F40
Pair* sub_0000000141418F40(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141418CD0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
