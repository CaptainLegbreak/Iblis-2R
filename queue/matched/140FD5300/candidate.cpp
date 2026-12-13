struct sub_0000000140FD5300_Pair { void* pFirst; unsigned long long nSecond; sub_0000000140FD5300_Pair() : pFirst(0), nSecond(0) {} };
struct sub_0000000140FD5300_Src { char pad[0x38]; int nId; };
void* sub_0000000140FD4610(sub_0000000140FD5300_Src* pSrc, int nId, int nValue, int nZero, void* pA, void* pC, sub_0000000140FD5300_Pair* pPair, void* pE, void* pF);   // 0x0000000140FD4610
// iblis: differs source object typed by the one field read here (nId at +0x38); result passed through

// 0x0000000140FD5300
void* sub_0000000140FD5300(void* pA, sub_0000000140FD5300_Src* pSrc, void* pC, int nValue, void* pE, void* pF)
{
    sub_0000000140FD5300_Pair pair;
    return sub_0000000140FD4610(pSrc, pSrc->nId, nValue, 0, pA, pC, &pair, pE, pF);
}
