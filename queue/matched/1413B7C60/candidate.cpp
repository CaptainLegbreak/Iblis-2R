struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413B7730(Pair* pOut);   // 0x00000001413B7730

// 0x00000001413B7C60
Pair* sub_00000001413B7C60(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413B7730(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
