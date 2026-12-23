struct Pair
{
    void* pFirst;
    void* pSecond;
};
struct Shared_1413FA200;
Shared_1413FA200* sub_00000001413FA200(Shared_1413FA200* pResult);   // 0x00000001413FA200

// 0x00000001413FA320
Pair* sub_00000001413FA320(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_00000001413FA200((Shared_1413FA200*)&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
