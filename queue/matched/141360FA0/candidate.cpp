struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413606B0(Pair* pOut);   // 0x00000001413606B0

// 0x0000000141360FA0
Pair* sub_0000000141360FA0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413606B0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
