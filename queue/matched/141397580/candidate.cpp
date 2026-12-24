struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141397420(Pair* pOut);   // 0x0000000141397420

// 0x0000000141397580
Pair* sub_0000000141397580(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141397420(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
