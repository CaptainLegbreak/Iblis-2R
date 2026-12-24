extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct Gap_1408A9740 { unsigned long long* pFirst; unsigned long long* pSecond; unsigned long long* p10; unsigned long long* p18; };

struct Vector_1408A9740
{
    unsigned long long* pStorage;            // 0x00
    unsigned long long nUsed;  // 0x08

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) Gap_1408A9740 InsertGap(unsigned long long* pPosition, unsigned long long n);   // 0x00000001408A9740

    void Append(const unsigned long long* pBegin, const unsigned long long* pEnd);
};

static inline unsigned long long* Copy_14093B7D0(const unsigned long long* pFirst, const unsigned long long* pLast, unsigned long long* pDest)
{
    memcpy(pDest, pFirst, (pLast - pFirst) * sizeof(unsigned long long));
    return pDest + (pLast - pFirst);
}

inline void Vector_1408A9740::Append(const unsigned long long* pBegin, const unsigned long long* pEnd)
{
    Gap_1408A9740 tSpans = InsertGap(pStorage + nUsed, pEnd - pBegin);
    unsigned long long nFirst = tSpans.pSecond - tSpans.pFirst;
    if (nFirst)
    {
        Copy_14093B7D0(pBegin, pBegin + nFirst, tSpans.pFirst);
        pBegin += nFirst;
    }
    Copy_14093B7D0(pBegin, pEnd, tSpans.pSecond);
}

struct Range_14093B7D0
{
    const unsigned long long* pBegin;       // 0x00
    const unsigned long long* pEnd;         // 0x08
};
struct Owner_14093B7D0
{
    char unk0x00[0xA0];
    Vector_1408A9740 tValues;               // 0xA0
};

// Appends a range of values to the list at +0xA0 and returns the owner.
// 0x000000014093B7D0
Owner_14093B7D0* sub_000000014093B7D0(Owner_14093B7D0* pThis, const Range_14093B7D0* pRange)
{
    pThis->tValues.Append(pRange->pBegin, pRange->pEnd);
    return pThis;
}
