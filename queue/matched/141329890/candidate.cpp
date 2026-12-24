struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141329450(Pair* pOut);   // 0x0000000141329450

// 0x0000000141329890
Pair* sub_0000000141329890(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141329450(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
