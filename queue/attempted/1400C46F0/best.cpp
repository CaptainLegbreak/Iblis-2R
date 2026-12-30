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
struct Length
{
    union
    {
        size_t n;
        State_BC9CC0 tState;
    };
};
// Places of parameters that the link knew the values of (1, 8 and null) and gave to locals; its one caller leaves them unset.
struct PlaceOfCount { size_t n; };
struct PlaceOfState { State_BC9CC0 tState; unsigned int nUnused; };
struct PlaceOfPointer { const void* p; };
int sub_00000001400C5390(Text<const unsigned short>* pInput, Counter* pOutput, State_BC9CC0* pState, int nFlags);   // 0x00000001400C5390
int sub_00000001400C4F90(Text<const unsigned short>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags);   // 0x00000001400C4F90
int sub_00000001400C51A0(Span<const unsigned short>* pInput, Counter* pOutput, State_BC9CC0* pState, int nFlags);   // 0x00000001400C51A0
int sub_00000001400C4D80(Span<const unsigned short>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags);   // 0x00000001400C4D80
int sub_00000001400C4B90(const unsigned int* pSource, Length nSource, char* pDest, size_t nDest, size_t* pnWritten, int nFlags);   // 0x00000001400C4B90

__forceinline int Has(int nFlags, int nMask) { return nFlags & nMask; }
// One run of a converter, with the number of bytes in *pnWritten.
__forceinline int Convert(const unsigned short* pSource, size_t nSource, char* pDest, size_t nDest, size_t* pnWritten, size_t* pnRead, State_BC9CC0* pState, int nFlags, size_t& nCount, PlaceOfPointer& tPlace)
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
    size_t& nWritten = nCount;
    nWritten = 0;
    int nResult;
    switch (nFlags & (4 | 2))
    {
    case 0:
    {
        Span<const unsigned short> tSource = { pSource, pSource + nSource };
        Span<char> tDest = { pDest, pDest + nDest };
        nResult = sub_00000001400C4D80(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        nWritten = tDest.pCur - pDest;
        break;
    }
    case 4:
    {
        Text<const unsigned short>& tSource = (Text<const unsigned short>&)tPlace;
        tSource.pCur = pSource;
        Span<char> tDest = { pDest, pDest + nDest };
        nResult = sub_00000001400C4F90(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        nWritten = tDest.pCur - pDest;
        break;
    }
    case 2:
    {
        Span<const unsigned short> tSource = { pSource, pSource + nSource };
        Counter& tDest = (Counter&)tPlace;
        tDest.pCount = &nWritten;
        nResult = sub_00000001400C51A0(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        break;
    }
    default:
    {
        Text<const unsigned short> tSource = { pSource };
        Counter& tDest = (Counter&)tPlace;
        tDest.pCount = &nWritten;
        nResult = sub_00000001400C5390(&tSource, &tDest, pState, nFlags);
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
__forceinline int WriteReplacement(char* pDest, size_t nDest, size_t& nWritten, int nFlags)
{
    const unsigned int nReplacement = 0xFFFD;
    Length tOne;
    tOne.n = 1;
    return sub_00000001400C4B90(&nReplacement, tOne, pDest + nWritten, nDest - nWritten, &nWritten, nFlags);
}
// Writes a UTF-16 unit as UTF-8 to a buffer of 8 bytes. The flags are those of 0x00000001400C4B90.
// 0x00000001400C46F0
int sub_00000001400C46F0(const unsigned short* pSource, PlaceOfCount nSource, char* pDest, PlaceOfState nDest, PlaceOfPointer pnWritten, int nFlags)
{
    size_t& nWritten = nSource.n;
    State_BC9CC0& tState = nDest.tState;
    tState = {};
    int nResult = Convert(pSource, 1, pDest, 8, WrittenPtr(&nWritten), nullptr, &tState, nFlags, nWritten, pnWritten);
    if (nResult == 1)
    {
        if (nFlags & 1)
        {
            const unsigned int nReplacement = 0xFFFD;
            Length tOne;
            tOne.n = sizeof(nReplacement) / 4;
            nResult = sub_00000001400C4B90(&nReplacement, tOne, pDest + nWritten, 8 - nWritten, &nWritten, nFlags);
        }
        else
            nResult = 3;
    }
    return nResult;
}
