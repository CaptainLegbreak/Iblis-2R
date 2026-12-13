struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413EF0A0(Pair* pOut);   // 0x00000001413EF0A0

// 0x00000001413F0000
Pair* sub_00000001413F0000(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413EF0A0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
