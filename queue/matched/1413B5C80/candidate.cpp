struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413B5720(Pair* pOut);   // 0x00000001413B5720

// 0x00000001413B5C80
Pair* sub_00000001413B5C80(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413B5720(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
