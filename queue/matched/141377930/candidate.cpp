struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413769B0(Pair* pOut);   // 0x00000001413769B0

// 0x0000000141377930
Pair* sub_0000000141377930(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413769B0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
