// Returns the byte distance between the positions of the two counters within the range, or 0 when they are equal.
struct Range_140614300
{
    void* pBegin;
    void* pEnd;
};

void* sub_00000001404793F0(Range_140614300* pRange, int nCount);   // 0x00000001404793F0

struct Object_1406162E0
{
    char aUnk000[0x558];
    Range_140614300 tRange;                 // 0x558
    char aUnk568[0x6A8 - 0x568];
    int nFirst;                             // 0x6A8
    int nLast;                              // 0x6AC
};

// 0x00000001406162E0
long long sub_00000001406162E0(Object_1406162E0* pThis)
{
    if (pThis->nLast == pThis->nFirst)
        return 0;
    Range_140614300 tLast;
    tLast.pBegin = pThis->tRange.pBegin;
    tLast.pEnd = pThis->tRange.pEnd;
    Range_140614300 tFirst;
    tFirst.pBegin = pThis->tRange.pBegin;
    tFirst.pEnd = pThis->tRange.pEnd;
    char* pLast = static_cast<char*>(sub_00000001404793F0(&tLast, pThis->nLast));
    return pLast - static_cast<char*>(sub_00000001404793F0(&tFirst, pThis->nFirst));
}
