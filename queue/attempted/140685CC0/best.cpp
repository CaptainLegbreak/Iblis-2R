// Returns the byte distance between the positions of the two counters within the range, or 0 when they are equal.
struct Range_140683CE0
{
    void* pBegin;
    void* pEnd;
};

void* sub_00000001404C5370(Range_140683CE0* pRange, int nCount);   // 0x00000001404C5370

struct Object_140685CC0
{
    char aUnk000[0x558];
    Range_140683CE0 tRange;                 // 0x558
    char aUnk568[0x6A8 - 0x568];
    int nFirst;                             // 0x6A8
    int nLast;                              // 0x6AC
};

// 0x0000000140685CC0
long long sub_0000000140685CC0(Object_140685CC0* pThis)
{
    if (pThis->nLast == pThis->nFirst)
        return 0;
    Range_140683CE0 tLast;
    tLast.pBegin = pThis->tRange.pBegin;
    tLast.pEnd = pThis->tRange.pEnd;
    Range_140683CE0 tFirst;
    tFirst.pBegin = pThis->tRange.pBegin;
    tFirst.pEnd = pThis->tRange.pEnd;
    char* pLast = static_cast<char*>(sub_00000001404C5370(&tLast, pThis->nLast));
    return pLast - static_cast<char*>(sub_00000001404C5370(&tFirst, pThis->nFirst));
}
