struct D2PairStrc
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

void sub_0000000140006830(void* pFirst, void* pSecond, void* pArg);   // 0x0000000140006830

// Forwards the pair's two members and the argument.
// 0x0000000140DDD830
void sub_0000000140DDD830(D2PairStrc* pPair, void* pArg)
{
    sub_0000000140006830(pPair->pFirst, pPair->pSecond, pArg);
}
