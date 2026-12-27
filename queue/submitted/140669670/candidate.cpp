struct State_BC9CC0
{
    unsigned int value : 24;
    unsigned int phase : 2;                 // set between two units of the encoded form
    unsigned int reserved : 2;              // set between two units of the source
    unsigned int remaining : 2;
    unsigned int pending : 1;               // the replacement character is still to be written
    unsigned int consume : 1;               // and the unit it stands for is still to be skipped
};
// The verified encoder, kept in the unit so that the compiler knows which registers it leaves alone.
inline bool IsSurrogate_140B4FAA0(unsigned short nUnit)
{
    return (nUnit & 0xF800) == 0xD800;
}

inline bool IsValidCodePoint_140B4FAA0(unsigned nCode)
{
    if (nCode >= 0x110000)
        return false;
    if (nCode < 0x10000 && IsSurrogate_140B4FAA0(static_cast<unsigned short>(nCode)))
        return false;
    if ((nCode & 0xFFFE) == 0xFFFE)
        return false;
    if (nCode - 0xFDD0 <= 0x1F)
        return false;
    return true;
}

// Writes one UTF-16 unit for a code point; a supplementary code point keeps its low surrogate in the state.
// Returns 0 when done, 2 when a low surrogate is pending, 3 for an invalid code point.
// 0x0000000140B4FAA0
static __declspec(noinline) int sub_0000000140B4FAA0(unsigned nCode, unsigned short* pOut, unsigned* pState)
{
    unsigned nState = *pState;
    if ((nState & 0x3000000) == 0)
    {
        if (!IsValidCodePoint_140B4FAA0(nCode))
            return 3;
        unsigned short nUnit = static_cast<unsigned short>(nCode);
        if (nCode < 0x10000)
        {
            if (IsSurrogate_140B4FAA0(nUnit))
                return 3;
            *pOut = nUnit;
            return 0;
        }
        nState = (nCode & 0xFFFFFF) | (nState & 0xDD000000) | 0x11000000;
        *pState = nState;
        *pOut = static_cast<unsigned short>(((static_cast<unsigned short>((nState >> 16) - 1) | 0xFF60) << 6) | ((nState >> 10) & 0x3F));
        return 2;
    }
    nState &= 0xCCFFFFFF;
    *pState = nState;
    *pOut = static_cast<unsigned short>((nState & 0x3FF) | 0xDC00);
    return 0;
}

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

// Converts UTF-32 to UTF-16: 0 when all is done, 1 when the source ends inside a character, 2 when the output is full,
// 3 for a bad character (written as U+FFFD instead when flag 1 is set).
// 0x0000000140669670
int sub_0000000140669670(Span<unsigned int>* pSource, Span<unsigned short>* pDest, State_BC9CC0* pState, int nFlags)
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
            ++pDest->pCur;
            if (nResult == 2)
                continue;
        }
        ++pSource->pCur;
    }
    return nResult;
}
