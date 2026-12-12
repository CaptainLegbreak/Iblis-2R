struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413B61A0(Pair* pOut);   // 0x00000001413B61A0

// 0x00000001413B62C0
Pair* sub_00000001413B62C0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413B61A0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
