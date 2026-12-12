struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413F8B90(Pair* pOut);   // 0x00000001413F8B90

// 0x00000001413F8E60
Pair* sub_00000001413F8E60(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413F8B90(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
