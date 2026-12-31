struct State_BC9CC0
{
    unsigned int value : 24;
    unsigned int phase : 2;                 // set between two units of the encoded form
    unsigned int remaining : 2;
    unsigned int reserved : 2;
    unsigned int pending : 1;               // the replacement character is still to be written
    unsigned int consume : 1;               // and the unit it stands for is still to be skipped
};
int sub_0000000140B4F5E0(unsigned char nUnit, unsigned int* pCode, State_BC9CC0* pState);   // 0x0000000140B4F5E0
// iblis: differs the same objects under the type names this unit uses
int sub_0000000140B4FAA0(unsigned int code, unsigned short* out, State_BC9CC0* state);   // 0x0000000140B4FAA0
// iblis: differs its definition has the state as one number; this unit names the bits of it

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

// Converts a zero-ended UTF-8 text to UTF-16: 0 when all is done, 1 when the source ends inside a character, 2 when the output is full,
// 3 for a bad character (written as U+FFFD instead when flag 1 is set).
// non-original: an argument whose value the link put into the code, 13, and which the image still stores.
struct Flags_140B3B1D0 { int n; };
// 0x0000000140B3B1D0
int sub_0000000140B3B1D0(Span<const unsigned char>* pSource, Span<unsigned short>* pDest, State_BC9CC0* pState, Flags_140B3B1D0 tFlags)
{
    const Flags_140B3B1D0 tCopy = tFlags;
    const int nFlags = 13;
    int nResult = pState->remaining ? 1 : pState->phase ? 2 : 0;
    if (pState->pending)
    {
        const int nWritten = WriteReplacement(pSource, pDest, pState, nFlags);
        if (nWritten != 0)
            return nWritten;
        nResult = 0;
    }
    while (*pSource->pCur)
    {
        pState->consume = pState->remaining == 0;
        const State_BC9CC0 tSaved = *pState;
        unsigned short ch[1];
        nResult = 0;
        if (tSaved.phase == 0)
        {
            unsigned int nCode;
            nResult = sub_0000000140B4F5E0(*pSource->pCur, &nCode, pState);
            if (nResult == 0)
                pState->value = nCode;
        }
        if (nResult == 0)
            nResult = sub_0000000140B4FAA0(pState->value, ch, pState);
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
            *pDest->pCur = ch[0];
            ++pDest->pCur;
            if (nResult == 2)
                continue;
        }
        ++pSource->pCur;
    }
    return nResult;
}
