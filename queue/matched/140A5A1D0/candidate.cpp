extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Entry_140A397D0;
struct Gap_140A397D0 { unsigned long long* pFirst; unsigned long long* pSecond; unsigned long long* p10; unsigned long long* p18; };

struct Vector_140A397D0
{
    Entry_140A397D0* pStorage;            // 0x00
    unsigned long long nUsed;  // 0x08

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) Gap_140A397D0 InsertGap(Entry_140A397D0* pPosition, unsigned long long n);   // 0x0000000140A397D0
    void Assign(const unsigned long long* pBegin, const unsigned long long* pEnd);
};

static inline unsigned long long* Copy_140A5A1D0(const unsigned long long* pFirst, const unsigned long long* pLast, unsigned long long* pDest)
{
    memcpy(pDest, pFirst, (pLast - pFirst) * sizeof(unsigned long long));
    return pDest + (pLast - pFirst);
}

// 0x0000000140A5A1D0
void Vector_140A397D0::Assign(const unsigned long long* pBegin, const unsigned long long* pEnd)
{
    nUsed = 0;
    Gap_140A397D0 tSpans = InsertGap(pStorage, pEnd - pBegin);
    unsigned long long nFirst = tSpans.pSecond - tSpans.pFirst;
    if (nFirst)
    {
        Copy_140A5A1D0(pBegin, pBegin + nFirst, tSpans.pFirst);
        pBegin += nFirst;
    }
    Copy_140A5A1D0(pBegin, pEnd, tSpans.pSecond);
}
