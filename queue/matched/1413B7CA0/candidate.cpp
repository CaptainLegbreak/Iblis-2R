struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413B7680(Pair* pOut);   // 0x00000001413B7680

// 0x00000001413B7CA0
Pair* sub_00000001413B7CA0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413B7680(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
