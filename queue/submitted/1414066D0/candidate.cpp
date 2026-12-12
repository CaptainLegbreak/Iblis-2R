struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141405920(Pair* pOut);   // 0x0000000141405920

// 0x00000001414066D0
Pair* sub_00000001414066D0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141405920(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
