extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Gap_14091AD50 { unsigned long long* pFirst; unsigned long long* pSecond; unsigned long long* p10; unsigned long long* p18; };

struct Vector_14091AD50
{
    unsigned long long* pStorage;            // 0x00
    unsigned long long nUsed;  // 0x08

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) Gap_14091AD50 InsertGap(unsigned long long* pPosition, unsigned long long n);   // 0x000000014091AD50

    void Append(const unsigned long long* pBegin, const unsigned long long* pEnd);
};

static inline unsigned long long* Copy_1409AE420(const unsigned long long* pFirst, const unsigned long long* pLast, unsigned long long* pDest)
{
    memcpy(pDest, pFirst, (pLast - pFirst) * sizeof(unsigned long long));
    return pDest + (pLast - pFirst);
}

inline void Vector_14091AD50::Append(const unsigned long long* pBegin, const unsigned long long* pEnd)
{
    Gap_14091AD50 tSpans = InsertGap(pStorage + nUsed, pEnd - pBegin);
    unsigned long long nFirst = tSpans.pSecond - tSpans.pFirst;
    if (nFirst)
    {
        Copy_1409AE420(pBegin, pBegin + nFirst, tSpans.pFirst);
        pBegin += nFirst;
    }
    Copy_1409AE420(pBegin, pEnd, tSpans.pSecond);
}

struct Range_1409AE420
{
    const unsigned long long* pBegin;       // 0x00
    const unsigned long long* pEnd;         // 0x08
};
struct Owner_1409AE420
{
    char unk0x00[0xA0];
    Vector_14091AD50 tValues;               // 0xA0
};

// Appends a range of values to the list at +0xA0 and returns the owner.
// 0x00000001409AE420
Owner_1409AE420* sub_00000001409AE420(Owner_1409AE420* pThis, const Range_1409AE420* pRange)
{
    pThis->tValues.Append(pRange->pBegin, pRange->pEnd);
    return pThis;
}
