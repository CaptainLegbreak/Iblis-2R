struct Pair
{
    void* pFirst;
    void* pSecond;
};
struct Shared_1413FE1E0;
Shared_1413FE1E0* sub_00000001413FE1E0(Shared_1413FE1E0* pResult);   // 0x00000001413FE1E0

// 0x00000001413FE750
Pair* sub_00000001413FE750(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413FE1E0((Shared_1413FE1E0*)&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
