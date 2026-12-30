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
// The verified encoder, kept in the unit so that the compiler knows which registers it leaves alone.
// 0x0000000140B4F920
static __declspec(noinline) int sub_0000000140B4F920(unsigned int code,char*out,State_BC9CC0*state){auto&current=*state;if(!current.phase){if(code<0x80){*out=(char)code;return 0;}if(code>=0x110000)return 3;if(code<0x10000&&((unsigned short)code&0xf800)==0xd800)return 3;if((code&0xfffe)==0xfffe)return 3;if(code-0xfdd0<=0x1f)return 3;current.value=code;current.phase=1;unsigned int remaining;if(code<0x800)remaining=1;else remaining=code<0x10000?2:3;current.remaining=remaining;switch(current.remaining){case 1:*out=(char)((current.value>>6)|0xc0);return 2;case 2:*out=(char)((current.value>>12)|0xe0);return 2;case 3:*out=(char)((current.value>>18)|0xf0);return 2;default:break;}}
--current.remaining;if(current.remaining){++current.phase;*out=(char)(((current.value>>(6*current.remaining))&0x3f)|0x80);return 2;}current.phase=0;*out=(char)((current.value&0x3f)|0x80);return 0;}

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

// Converts UTF-32 text that ends with a 0 to UTF-8: 0 when all is done, 1 when the source ends inside a character, 2 when the output is full,
// 3 for a bad character (written as U+FFFD instead when flag 1 is set).
// 0x00000001400C5760
int sub_00000001400C5760(Text<unsigned int>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags)
{
    int nResult = pState->reserved ? 1 : pState->phase ? 2 : 0;
    if (pState->pending)
    {
        const int nWritten = WriteReplacement(pSource, pDest, pState, nFlags);
        if (nWritten != 0)
            return nWritten;
        nResult = 0;
    }
    while (*pSource->pCur != 0)
    {
        pState->consume = pState->reserved == 0;
        const State_BC9CC0 tSaved = *pState;
        char ch;
        nResult = sub_0000000140B4F920(*pSource->pCur, &ch, pState);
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
