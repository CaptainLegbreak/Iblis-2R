// iblis: std:c++17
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
int sub_00000001400C5B00(Text<const unsigned int>* pInput, Counter* pOutput, State_BC9CC0* pState, int nFlags);   // 0x00000001400C5B00
int sub_00000001400C5760(Text<unsigned int>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags);   // 0x00000001400C5760
int sub_00000001400C5940(Span<const unsigned int>* pInput, Counter* pOutput, State_BC9CC0* pState, int nFlags);   // 0x00000001400C5940
int sub_00000001400C5580(Span<unsigned int>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags);   // 0x00000001400C5580

// The number of code points, always 1; the original keeps its state in the parameter's place once that is known.
struct Length
{
    union
    {
        size_t n;
        State_BC9CC0 tState;
    };
};

__forceinline int Has(int nFlags, int nMask) { return nFlags & nMask; }
// One run of a converter, with the number of bytes in *pnWritten.
__forceinline int Convert(const unsigned int* pSource, size_t nSource, char* pDest, size_t nDest, size_t* pnWritten, size_t* pnRead, State_BC9CC0* pState, int nFlags)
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
    size_t nWritten = 0;
    int nResult;
    switch (nFlags & (4 | 2))
    {
    case 0:
    {
        Span<unsigned int> tSource = { (unsigned int*)pSource, (unsigned int*)pSource + nSource };
        Span<char> tDest = { pDest, pDest + nDest };
        nResult = sub_00000001400C5580(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        nWritten = tDest.pCur - pDest;
        break;
    }
    case 4:
    {
        Text<unsigned int> tSource = { (unsigned int*)pSource };
        Span<char> tDest = { pDest, pDest + nDest };
        nResult = sub_00000001400C5760(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        nWritten = tDest.pCur - pDest;
        break;
    }
    case 2:
    {
        Span<const unsigned int> tSource = { pSource, pSource + nSource };
        Counter tDest = { &nWritten };
        nResult = sub_00000001400C5940(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        break;
    }
    default:
    {
        Text<const unsigned int> tSource = { pSource };
        Counter tDest = { &nWritten };
        nResult = sub_00000001400C5B00(&tSource, &tDest, pState, nFlags);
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

int sub_00000001400C4B90(const unsigned int* pSource, Length nSource, char* const pDest, long long nDest, size_t* pnWritten, int nFlags);   // 0x00000001400C4B90
__forceinline int Again(const unsigned int* pCode, char* pDest, size_t nDest, size_t* pnWritten, int nFlags)
{
    Length tOne;
    tOne.n = 1;
    return sub_00000001400C4B90(pCode, tOne, pDest, nDest, pnWritten, nFlags);
}

// The place for the number of bytes written; the caller may leave it out.
struct WrittenPtr
{
    size_t* p;
    __forceinline WrittenPtr(size_t* pIn) : p(pIn) { }
    __forceinline WrittenPtr(const WrittenPtr& o) : p(o.p) { }
    __forceinline operator size_t*() const { return p; }
};
// Writes a code point as UTF-8 and gives the number of bytes. Flag 1 writes U+FFFD for what isn't valid, 2 only counts,
// 4 says that the source ends with a 0, 8 adds a 0 to the output.
// 0x00000001400C4B90
int sub_00000001400C4B90(const unsigned int* pSource, Length nSource, char* const pDest, long long nDest, size_t* pnWritten, int nFlags)
{

    size_t nMore;
    if (!pnWritten)
        pnWritten = &nMore;
    State_BC9CC0& tState = nSource.tState;
    tState = {};
    int nResult = Convert(pSource, 1, pDest, nDest, WrittenPtr(pnWritten), nullptr, &tState, nFlags);
    if (nResult == 1)
    {
        if (nFlags & 1)
        {
                        const unsigned int nReplacement = 0xFFFD;
            Length tOne;
            tOne.n = 1;
            nResult = sub_00000001400C4B90(&nReplacement, tOne, pDest + *pnWritten, (size_t)(nDest - *pnWritten), &nMore, nFlags);
            *pnWritten += nMore;
        }
        else
            nResult = 3;
    }
    return nResult;
}
