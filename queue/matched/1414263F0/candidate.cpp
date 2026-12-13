struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141426180(Pair* pOut);   // 0x0000000141426180

// 0x00000001414263F0
Pair* sub_00000001414263F0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141426180(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
