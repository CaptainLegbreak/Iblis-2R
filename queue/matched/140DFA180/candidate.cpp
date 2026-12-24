struct Pair_140DFA180
{
    unsigned long long nFirst;
    unsigned long long nSecond;
};
void sub_0000000140DF9D10(void* pTarget, int nIndex, void* pA, void* pB, void* pC);   // 0x0000000140DF9D10

// 0x0000000140DFA180
void sub_0000000140DFA180(Pair_140DFA180* pPair, int nIndex, void* pA0, void* pB0, void* pC0, void* pA1, void* pB1, void* pC1)
{
    sub_0000000140DF9D10(&pPair->nFirst, nIndex, pA0, pB0, pC0);
    sub_0000000140DF9D10(&pPair->nSecond, nIndex, pA1, pB1, pC1);
}
