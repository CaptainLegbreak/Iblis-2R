struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413F8AD0(Pair* pOut);   // 0x00000001413F8AD0

// 0x00000001413F8EA0
Pair* sub_00000001413F8EA0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413F8AD0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
