struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413E31D0(Pair* pOut);   // 0x00000001413E31D0

// 0x00000001413E3980
Pair* sub_00000001413E3980(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413E31D0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
