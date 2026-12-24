struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141360770(Pair* pOut);   // 0x0000000141360770

// 0x0000000141360F60
Pair* sub_0000000141360F60(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141360770(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
