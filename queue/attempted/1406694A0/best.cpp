#include <atomic>
struct State_BC9CC0
{
    unsigned int value : 24;
    unsigned int phase : 2;                 // set between two units of the encoded form
    unsigned int reserved : 2;              // set between two units of the source
    unsigned int remaining : 2;
    unsigned int pending : 1;               // the replacement character is still to be written
    unsigned int consume : 1;               // and the unit it stands for is still to be skipped
};
int sub_0000000140B4FAA0(unsigned nCode, unsigned short* pOut, unsigned* pState);   // 0x0000000140B4FAA0

template <class T>
struct Span
{
    T* pCur;                                // 0x00
    T* pEnd;                                // 0x08
};
int sub_0000000140669670(Span<unsigned int>* pSource, Span<unsigned short>* pDest, State_BC9CC0* pState, int nFlags);   // 0x0000000140669670

template <class T>
static __forceinline int WriteReplacement(Span<T>* pSource, Span<unsigned short>* pDest, State_BC9CC0* pState, int nFlags)
{
    const bool bConsume = pState->consume;
    pState->pending = 0;
    pState->consume = 0;
    unsigned int nCode = 0xFFFD;
    Span<unsigned int> tSource;
    tSource.pCur = &nCode;
    tSource.pEnd = &nCode + 1;
    const int nResult = sub_0000000140669670(&tSource, pDest, pState, nFlags);
    if (nResult != 0)
    {
        if (nResult != 3)
        {
            pState->pending = 1;
            pState->consume = bConsume ? 1 : 0;
        }
        return nResult;
    }
    if (bConsume)
        ++pSource->pCur;
    return 0;
}

static __forceinline void Put(Span<unsigned short>* p, const unsigned short& ch) { *p->pCur = ch; ++p->pCur; }
// Converts UTF-32 to UTF-16: 0 when all is done, 1 when the source ends inside a character, 2 when the output is full,
// 3 for a bad character (written as U+FFFD instead when flag 1 is set).
static __forceinline int Convert(Span<unsigned int>* pSource, Span<unsigned short>* pDest, State_BC9CC0* pState, int nFlags)
{
    int nResult = pState->reserved ? 1 : pState->phase ? 2 : 0;
    if (pState->pending)
    {
        const int nWritten = WriteReplacement(pSource, pDest, pState, nFlags);
        if (nWritten != 0)
            return nWritten;
        nResult = 0;
    }
    while (pSource->pCur != pSource->pEnd)
    {
        pState->consume = pState->reserved == 0;
        const State_BC9CC0 tSaved = *pState;
        unsigned short ch;
        nResult = sub_0000000140B4FAA0(*pSource->pCur, &ch, reinterpret_cast<unsigned*>(pState));
        if (nResult == 3)
        {
            if (!(nFlags & 1))
                return 3;
            const int nWritten = WriteReplacement(pSource, pDest, pState, nFlags);
            if (nWritten != 0)
                return nWritten;
            nResult = 0;
            continue;
        }
        if (nResult != 1)
        {
            if (pDest->pCur == pDest->pEnd)
            {
                *pState = tSaved;
                return 2;
            }
            *pDest->pCur = ch;
            pDest->pCur = pDest->pCur + 1;
            if (nResult == 2)
                continue;
        }
        ++pSource->pCur;
    }
    return nResult;
}

inline long long* Null() { return nullptr; }
static __forceinline void Out(long long* p, long long n) { if (p) *p = n; }
struct Result { int nResult; long long n; };
struct Count { long long n; };

// Converts a run of UTF-32 to UTF-16 and tells how many units it wrote.
// 0x00000001406694A0
int sub_00000001406694A0(unsigned int* pText, unsigned long long nText, unsigned short* pOut, unsigned long long nOut,
    long long* pnWritten, long long* pnRead, State_BC9CC0* pState, int nFlags)
{
    Span<unsigned int> tSource = { pText, pText + nText };
    Span<unsigned short> tDest = { pOut, pOut + nOut };
    const int nResult = Convert(&tSource, &tDest, pState, 0);
    unsigned short* const pCur = tDest.pCur;
    for (int nOnce = 1; nOnce < 2; ++nOnce) {}
    if (pnWritten)
        *pnWritten = pCur - pOut;
    return nResult;
}
