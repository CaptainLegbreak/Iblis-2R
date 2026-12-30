 

struct State_BC9CC0
{
    unsigned int value : 24;
    unsigned int phase : 2;                 // set between two units of the encoded form
    unsigned int reserved : 2;              // set between two units of the source
    unsigned int remaining : 2;
    unsigned int pending : 1;               // the replacement character is still to be written
    unsigned int consume : 1;               // and the unit it stands for is still to be skipped
};
template <class T>
struct Span
{
    T* pCur;                                // 0x00
    T* pEnd;                                // 0x08
};
template <class T>
struct Text
{
    T* pCur;                                // 0x00: up to a 0
};
struct Counter
{
    size_t* pCount;                         // 0x00
};
int sub_0000000140119520(Text<const unsigned char>* pInput, Counter* pOutput, State_BC9CC0* pState, int nFlags);   // 0x0000000140119520
int sub_0000000140119120(Text<const unsigned char>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags);   // 0x0000000140119120
int sub_0000000140119330(Span<const unsigned char>* pInput, Counter* pOutput, State_BC9CC0* pState, int nFlags);   // 0x0000000140119330
int sub_0000000140118F10(Span<const unsigned char>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags);   // 0x0000000140118F10
int sub_00000001400C4B90(const unsigned int* pSource, size_t nSource, char* pDest, size_t nDest, size_t* pnWritten, int nFlags);   // 0x00000001400C4B90

__forceinline int Has(int nFlags, int nMask) { return nFlags & nMask; }
// One run of a converter, with the number of bytes in *pnWritten.
__forceinline int Convert(const unsigned char* pSource, size_t nSource, char* pDest, size_t nDest, size_t* pnWritten, size_t* pnRead, State_BC9CC0* pState, int nFlags)
{
    if ((nFlags & (2 | 8)) == 8)
    {
        if (nDest == 0)
        {
            if (pnWritten)
                *pnWritten = 0;
            if (pnRead)
                *pnRead = 0;
            return pState->reserved ? 1 : 2;
        }
        --nDest;
    }
    size_t nRead = 0;
    size_t nCount = 0;
    size_t& nWritten = nCount;
    int nResult;
    switch (nFlags & (4 | 2))
    {
    case 0:
    {
        Span<const unsigned char> tSource = { pSource, pSource + nSource };
        Span<char> tDest = { pDest, pDest + nDest };
        nResult = sub_0000000140118F10(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        nWritten = tDest.pCur - pDest;
        break;
    }
    case 4:
    {
        Text<const unsigned char> tSource = { pSource };
        Span<char> tDest = { pDest, pDest + nDest };
        nResult = sub_0000000140119120(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        nWritten = tDest.pCur - pDest;
        break;
    }
    case 2:
    {
        Span<const unsigned char> tSource = { pSource, pSource + nSource };
        Counter tDest = { &nWritten };
        nResult = sub_0000000140119330(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        break;
    }
    default:
    {
        Text<const unsigned char> tSource = { pSource };
        Counter tDest = { &nWritten };
        nResult = sub_0000000140119520(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        break;
    }
    }
    if (nFlags & 8)
    {
        if (!(nFlags & 2))
            pDest[nWritten] = 0;
        ++nWritten;
    }
    if (pnWritten)
        *pnWritten = nWritten;
    if (pnRead)
        *pnRead = nRead;
    return nResult;
}

__forceinline int Finish(int nResult, char* pDest, size_t nDest, size_t* pnWritten, int nFlags)
{
    if (nResult != 1)
        return nResult;
    nResult = 3;
    if (nFlags & 1)
    {
        const unsigned int nReplacement = 0xFFFD;
        size_t nMore;
        nResult = sub_00000001400C4B90(&nReplacement, 1, pDest + *pnWritten, nDest - *pnWritten, &nMore, nFlags);
        *pnWritten += nMore;
    }
    return nResult;
}
// The place for the number of bytes written; the caller may leave it out.
struct WrittenPtr
{
    size_t* p;
    __forceinline WrittenPtr(size_t* pIn) : p(pIn) { }
    __forceinline WrittenPtr(const WrittenPtr& o) : p(o.p) { }
    __forceinline operator size_t*() const { return p; }
};
template <class T> __forceinline T CopyOf(const T& o) { struct Holder { T n; __forceinline Holder(const Holder& o) : n(o.n) { } }; return Holder((const Holder&)o).n; }
struct WrittenDummy { size_t n; };
__forceinline size_t* OrDummy(size_t* p, WrittenDummy&& t) { return p ? p : &t.n; }
// Copies UTF-8 text and gives the number of bytes. Flag 1 writes U+FFFD for what isn't valid, 2 only counts,
// 4 says that the source ends with a 0, 8 adds a 0 to the output.
// 0x0000000140118D70
int sub_0000000140118D70(const unsigned char* pSource, size_t nSource, char* pDest, size_t nDest, size_t* pnWritten, int nFlags)
{
    size_t nDummy;
    if (!pnWritten)
        pnWritten = &nDummy;
    State_BC9CC0 tState = {};
    int nResult = Convert(pSource, nSource, pDest, nDest, CopyOf(pnWritten), nullptr, &tState, nFlags);
    if (nResult == 1)
    {
        if (nFlags & 1)
        {
            const unsigned int nReplacement = 0xFFFD;
            for (long long nTwice = 0; nTwice < 1; ++nTwice) { }
            size_t nMore;
            const unsigned int* const pReplacement = &nReplacement;
            nResult = sub_00000001400C4B90(pReplacement, 1, pDest + *pnWritten, nDest - *pnWritten, &nMore, nFlags);
            *pnWritten += nMore;
        }
        else
            nResult = 3;
    }
    return nResult;
}
