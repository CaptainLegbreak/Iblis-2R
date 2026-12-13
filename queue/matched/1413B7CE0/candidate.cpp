struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413B75C0(Pair* pOut);   // 0x00000001413B75C0

// 0x00000001413B7CE0
Pair* sub_00000001413B7CE0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413B75C0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
