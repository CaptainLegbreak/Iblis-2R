struct Pair
{
    void* pFirst;
    void* pSecond;
};
struct Shared_141418CD0;
Shared_141418CD0* sub_0000000141418CD0(Shared_141418CD0* pResult);   // 0x0000000141418CD0

// 0x0000000141418F40
Pair* sub_0000000141418F40(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141418CD0((Shared_141418CD0*)&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
