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
struct Length2 { size_t n; };
struct Length
{
    union
    {
        size_t n;
        State_BC9CC0 tState;
    };
};

int sub_00000001400C5390(Text<const unsigned short>* pInput, Counter* pOutput, State_BC9CC0* pState, int nFlags);   // 0x00000001400C5390
int sub_00000001400C4F90(Text<const unsigned short>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags);   // 0x00000001400C4F90
int sub_00000001400C51A0(Span<const unsigned short>* pInput, Counter* pOutput, State_BC9CC0* pState, int nFlags);   // 0x00000001400C51A0
int sub_00000001400C4D80(Span<const unsigned short>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags);   // 0x00000001400C4D80
int sub_00000001400C4B90(const unsigned int* pSource, Length nSource, char* pDest, size_t nDest, size_t* pnWritten, int nFlags);   // 0x00000001400C4B90

__forceinline int Has(int nFlags, int nMask) { return nFlags & nMask; }
// 0x00000001400C4B90 has it inlined: one run of a converter, with the number of bytes in *pnWritten.
__forceinline int Convert(const unsigned short* pSource, size_t nSource, char* pDest, size_t nDest, size_t* pnWritten, size_t* pnRead, State_BC9CC0* pState, int nFlags)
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
        Span<const unsigned short> tSource = { pSource, pSource + nSource };
        Span<char> tDest = { pDest, pDest + nDest };
        nResult = sub_00000001400C4D80(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        nWritten = tDest.pCur - pDest;
        break;
    }
    case 4:
    {
        Text<const unsigned short> tSource = { pSource };
        Span<char> tDest = { pDest, pDest + nDest };
        nResult = sub_00000001400C4F90(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        nWritten = tDest.pCur - pDest;
        break;
    }
    case 2:
    {
        Span<const unsigned short> tSource = { pSource, pSource + nSource };
        Counter tDest = { &nWritten };
        nResult = sub_00000001400C51A0(&tSource, &tDest, pState, nFlags);
        nRead = tSource.pCur - pSource;
        break;
    }
    default:
    {
        Text<const unsigned short> tSource = { pSource };
        Counter tDest = { &nWritten };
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

// Writes a UTF-16 unit as UTF-8 to a buffer of 8 bytes.
// 0x00000001400C46F0
int sub_00000001400C46F0(const unsigned short* pSource, Length2 nSource, char* pDest, Length nDest, size_t* pnWritten, int nFlags)
{
    size_t& nMore = nSource.n;
    State_BC9CC0& tState = nDest.tState;
    tState = {};
    pnWritten = &nMore;
    int nResult = Convert(pSource, 1, pDest, 8, &nMore, nullptr, &tState, nFlags);
    if (nResult == 1)
    {
        if (nFlags & 1)
        {
            const unsigned int nReplacement = 0xFFFD;
            Length tOne;
            tOne.n = 1;
            return sub_00000001400C4B90(&nReplacement, tOne, pDest + nMore, 8 - nMore, &nMore, nFlags);
        }
        else
            nResult = 3;
    }
    return nResult;
}
