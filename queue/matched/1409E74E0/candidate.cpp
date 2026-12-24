extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct Entry_1409C6AE0;
struct Gap_1409C6AE0 { unsigned long long* pFirst; unsigned long long* pSecond; unsigned long long* p10; unsigned long long* p18; };

struct Vector_1409C6AE0
{
    Entry_1409C6AE0* pStorage;            // 0x00
    unsigned long long nUsed;  // 0x08

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) Gap_1409C6AE0 InsertGap(Entry_1409C6AE0* pPosition, unsigned long long n);   // 0x00000001409C6AE0
    void Assign(const unsigned long long* pBegin, const unsigned long long* pEnd);
};

static inline unsigned long long* Copy_1409E74E0(const unsigned long long* pFirst, const unsigned long long* pLast, unsigned long long* pDest)
{
    memcpy(pDest, pFirst, (pLast - pFirst) * sizeof(unsigned long long));
    return pDest + (pLast - pFirst);
}

// 0x00000001409E74E0
void Vector_1409C6AE0::Assign(const unsigned long long* pBegin, const unsigned long long* pEnd)
{
    nUsed = 0;
    Gap_1409C6AE0 tSpans = InsertGap(pStorage, pEnd - pBegin);
    unsigned long long nFirst = tSpans.pSecond - tSpans.pFirst;
    if (nFirst)
    {
        Copy_1409E74E0(pBegin, pBegin + nFirst, tSpans.pFirst);
        pBegin += nFirst;
    }
    Copy_1409E74E0(pBegin, pEnd, tSpans.pSecond);
}
