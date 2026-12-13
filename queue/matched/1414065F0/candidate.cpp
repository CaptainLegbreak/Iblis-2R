struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001414059E0(Pair* pOut);   // 0x00000001414059E0

// 0x00000001414065F0
Pair* sub_00000001414065F0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001414059E0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
