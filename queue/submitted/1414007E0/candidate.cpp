struct Pair
{
    void* pFirst;
    void* pSecond;
};
void sub_0000000141400550(Pair* pOut);   // 0x0000000141400550

// 0x00000001414007E0
Pair* sub_00000001414007E0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141400550(&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
