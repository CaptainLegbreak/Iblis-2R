struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413EEFF0(Pair* pOut);   // 0x00000001413EEFF0

// 0x00000001413F0040
Pair* sub_00000001413F0040(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413EEFF0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
