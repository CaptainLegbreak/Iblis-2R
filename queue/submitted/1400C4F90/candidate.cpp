// iblis: std:c++17
struct State_BC9CC0
{
    unsigned int value : 24;
    unsigned int phase : 2;                 // set between two units of the encoded form
    unsigned int remaining : 2;
    unsigned int reserved : 2;
    unsigned int pending : 1;               // the replacement character is still to be written
    unsigned int consume : 1;               // and the unit it stands for is still to be skipped
};
int sub_0000000140B4F820(unsigned short nUnit, unsigned int* pCode, State_BC9CC0* pState);   // 0x0000000140B4F820
int sub_0000000140B4F920(unsigned int code, char* out, State_BC9CC0* state);   // 0x0000000140B4F920

template <class T>
struct Text
{
    T* pCur;                                // 0x00: up to a 0
};
template <class T>
struct Span
{
    T* pCur;                                // 0x00
    T* pEnd;                                // 0x08
};
int sub_00000001400C5580(Span<unsigned int>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags);   // 0x00000001400C5580

template <class T>
static __forceinline int WriteReplacement(Text<T>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags)
{
    const bool bConsume = pState->consume;
    pState->pending = 0;
    pState->consume = 0;
    unsigned int nCode = 0xFFFD;
    Span<unsigned int> tSource;
    tSource.pCur = &nCode;
    tSource.pEnd = &nCode + 1;
    const int nResult = sub_00000001400C5580(&tSource, pDest, pState, nFlags);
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

// Converts UTF-16 text that ends with a 0 to UTF-8: 0 when all is done, 1 when the source ends inside a character, 2 when the output is full,
// 3 for a bad character (written as U+FFFD instead when flag 1 is set).
// 0x00000001400C4F90
int sub_00000001400C4F90(Text<const unsigned short>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags)
{
    int nResult = pState->remaining ? 1 : pState->phase ? 2 : 0;
    if (pState->pending)
    {
        const int nWritten = WriteReplacement(pSource, pDest, pState, nFlags);
        if (nWritten != 0)
            return nWritten;
        nResult = 0;
    }
    while (*pSource->pCur != 0)
    {
        pState->consume = pState->remaining == 0;
        const State_BC9CC0 tSaved = *pState;
        char ch[1];
        nResult = 0;
        if (tSaved.phase == 0)
        {
            unsigned int nCode;
            nResult = sub_0000000140B4F820(*pSource->pCur, &nCode, pState);
            if (nResult == 0)
                pState->value = nCode;
        }
        if (nResult == 0)
            nResult = sub_0000000140B4F920(pState->value, ch, pState);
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
