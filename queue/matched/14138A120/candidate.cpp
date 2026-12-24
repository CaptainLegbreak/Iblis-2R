struct Pair
{
    void* pFirst;
    void* pSecond;
};
struct Shared_141389EB0;
Shared_141389EB0* sub_0000000141389EB0(Shared_141389EB0* pResult);   // 0x0000000141389EB0

// 0x000000014138A120
Pair* sub_000000014138A120(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141389EB0((Shared_141389EB0*)&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
