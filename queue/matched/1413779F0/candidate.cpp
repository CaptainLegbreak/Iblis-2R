struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413766B0(Pair* pOut);   // 0x00000001413766B0

// 0x00000001413779F0
Pair* sub_00000001413779F0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413766B0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
