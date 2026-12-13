struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001414054C0(Pair* pOut);   // 0x00000001414054C0

// 0x0000000141406810
Pair* sub_0000000141406810(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001414054C0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
