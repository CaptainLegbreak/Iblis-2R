struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_000000014135FFB0(Pair* pOut);   // 0x000000014135FFB0

// 0x00000001413612C0
Pair* sub_00000001413612C0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014135FFB0(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
