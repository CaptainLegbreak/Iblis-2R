struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413F8080(Pair* pOut);   // 0x00000001413F8080

// 0x00000001413F8240
Pair* sub_00000001413F8240(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413F8080(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
