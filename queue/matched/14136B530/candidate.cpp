struct Pair
{
    void* pFirst;
    void* pSecond;
};
struct Shared_14136B410;
Shared_14136B410* sub_000000014136B410(Shared_14136B410* pResult);   // 0x000000014136B410

// 0x000000014136B530
Pair* sub_000000014136B530(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_000000014136B410((Shared_14136B410*)&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
