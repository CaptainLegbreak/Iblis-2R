struct Pair_141439530 { void* pFirst; void* pSecond; };
void sub_0000000140069E00(void* pTarget, void* pFirst, void* pSecond);   // 0x0000000140069E00

// 0x0000000141439530
void sub_0000000141439530(void* pThis, const Pair_141439530* pPair)
{
    sub_0000000140069E00((char*)pThis + 0xB0, pPair->pFirst, pPair->pSecond);
}
