struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413EF420(Pair* pOut);   // 0x00000001413EF420

// 0x00000001413EFE10
Pair* sub_00000001413EFE10(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413EF420(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
