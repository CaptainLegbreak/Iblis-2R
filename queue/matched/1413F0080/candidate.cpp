struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_00000001413EEF40(Pair* pOut);   // 0x00000001413EEF40

// 0x00000001413F0080
Pair* sub_00000001413F0080(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413EEF40(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
