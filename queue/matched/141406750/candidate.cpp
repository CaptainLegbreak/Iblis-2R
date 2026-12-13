struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001414057C0(Pair* pOut);   // 0x00000001414057C0

// 0x0000000141406750
Pair* sub_0000000141406750(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001414057C0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
