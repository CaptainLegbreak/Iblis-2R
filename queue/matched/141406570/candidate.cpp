struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141405640(Pair* pOut);   // 0x0000000141405640

// 0x0000000141406570
Pair* sub_0000000141406570(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141405640(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
