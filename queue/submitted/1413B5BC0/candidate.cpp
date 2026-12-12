struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413B5960(Pair* pOut);   // 0x00000001413B5960

// 0x00000001413B5BC0
Pair* sub_00000001413B5BC0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413B5960(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
