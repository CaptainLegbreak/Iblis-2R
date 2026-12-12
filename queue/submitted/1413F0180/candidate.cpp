struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413EEC80(Pair* pOut);   // 0x00000001413EEC80

// 0x00000001413F0180
Pair* sub_00000001413F0180(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413EEC80(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
