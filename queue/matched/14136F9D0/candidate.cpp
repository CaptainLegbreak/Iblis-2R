struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_000000014136F280(Pair* pOut);   // 0x000000014136F280

// 0x000000014136F9D0
Pair* sub_000000014136F9D0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014136F280(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
