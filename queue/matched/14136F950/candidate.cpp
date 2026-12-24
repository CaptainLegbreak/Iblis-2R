struct Pair
{
    void* pFirst;
    void* pSecond;
};
struct Shared_14136F3E0;
Shared_14136F3E0* sub_000000014136F3E0(Shared_14136F3E0* pResult);   // 0x000000014136F3E0

// 0x000000014136F950
Pair* sub_000000014136F950(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014136F3E0((Shared_14136F3E0*)&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
