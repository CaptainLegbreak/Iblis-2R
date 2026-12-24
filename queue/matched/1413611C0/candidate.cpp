struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141360270(Pair* pOut);   // 0x0000000141360270

// 0x00000001413611C0
Pair* sub_00000001413611C0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141360270(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
