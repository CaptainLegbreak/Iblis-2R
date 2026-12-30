// Turns UTF-8 text that ends with a 0 into UTF-8 and only counts the bytes. A character that isn't valid is replaced by U+FFFD if that is asked for.
struct State_1400C5940
{
    unsigned int value : 24;                // bits 0 to 23
    unsigned int phase : 2;                 // bits 24 and 25
    unsigned int reserved : 2;              // bits 26 and 27
    unsigned int remaining : 2;             // bits 28 and 29
    unsigned int bReplacing : 1;            // bit 30
    unsigned int bConsume : 1;              // bit 31
};
struct Range_1400C5940
{
    const unsigned int* pCurrent;           // 0x00
    const unsigned int* pEnd;               // 0x08
};
struct Text_140119520
{
    const unsigned char* pCurrent;          // 0x00: up to a 0
};
struct Result_140119520
{
    int n;                                  // 0x00
};
struct Counter_1400C5940
{
    unsigned long long* pCount;             // 0x00
};
// The verified body, here because the link knew it: it keeps no pointer it is given.
// 0x0000000140B4F920
static __declspec(noinline) int sub_0000000140B4F920(unsigned int code,char*out,State_1400C5940*state){ auto&current=*state;if(!current.phase){ if(code<0x80){ *out=(char)code;return 0; }if(code>=0x110000)return 3;if(code<0x10000&&((unsigned short)code&0xf800)==0xd800)return 3;if((code&0xfffe)==0xfffe)return 3;if(code-0xfdd0<=0x1f)return 3;current.value=code;current.phase=1;unsigned int remaining;if(code<0x800)remaining=1;else remaining=code<0x10000?2:3;current.remaining=remaining;switch(current.remaining){ case 1:*out=(char)((current.value>>6)|0xc0);return 2;case 2:*out=(char)((current.value>>12)|0xe0);return 2;case 3:*out=(char)((current.value>>18)|0xf0);return 2;default:break; } }
--current.remaining;if(current.remaining){ ++current.phase;*out=(char)(((current.value>>(6*current.remaining))&0x3f)|0x80);return 2; }current.phase=0;*out=(char)((current.value&0x3f)|0x80);return 0; }

int sub_00000001400C5940(Range_1400C5940* pInput, Counter_1400C5940* pOutput, State_1400C5940* pState, int nFlags);   // 0x00000001400C5940

// A UTF-8 decoder's state between bytes.
struct Utf8State_140B4F5E0
{
    unsigned int nValue : 24;
    unsigned int nUnused : 2;
    unsigned int nIndex : 2;                // continuation bytes read, from 1 once the lead byte is in
    unsigned int nLeft : 2;                 // continuation bytes to come

    int Fail()
    {
        nIndex = 0;
        nLeft = 0;
        return 3;
    }
};

// Takes one byte: 0 when a character is complete (stored in *pCodePoint), 1 when more bytes are needed, 3 for a
// byte or a character that isn't valid.
// 0x0000000140B4F5E0
__declspec(noinline) int sub_0000000140B4F5E0(unsigned char nByte, unsigned int* pCodePoint, int* pState)
{
    Utf8State_140B4F5E0& tState = *(Utf8State_140B4F5E0*)pState;
    switch (tState.nIndex)
    {
    case 0:
        if ((nByte & 0x80) == 0)
        {
            tState.nValue = nByte;
            tState.nLeft = 0;
        }
        else if ((nByte & 0xE0) == 0xC0)
        {
            if (nByte < 0xC2)
                return 3;
            tState.nValue = nByte & 0x1F;
            tState.nLeft = 1;
        }
        else if ((nByte & 0xF0) == 0xE0)
        {
            tState.nValue = nByte & 0x0F;
            tState.nLeft = 2;
        }
        else if ((nByte & 0xF8) == 0xF0)
        {
            if (nByte >= 0xF5)
                return 3;
            tState.nValue = nByte & 0x07;
            tState.nLeft = 3;
        }
        else
        {
            return 3;
        }
        if (!tState.nLeft)
        {
            *pCodePoint = tState.nValue;
            return 0;
        }
        tState.nIndex = 1;
        return 1;
    case 1:
        switch (tState.nLeft)
        {
        case 1:
            if (tState.nValue < 2)
            {
            Bad:
                return tState.Fail();
            }
            break;
        case 2:
            if (tState.nValue == 0 && nByte < 0xA0)
                goto Bad;
            if (tState.nValue == 0xD)
            {
                if (nByte < 0xA0)
                    break;
                goto Bad;
            }
            break;
        case 3:
            if (tState.nValue == 0 && nByte < 0x90)
                goto Bad;
            if (tState.nValue == 4 && nByte >= 0x90)
                goto Bad;
            break;
        }
        break;
    }
    if (tState.nLeft)
    {
        if ((nByte & 0xC0) != 0x80)
        {
            return tState.Fail();
        }
        tState.nValue = tState.nValue << 6 | nByte & 0x3F;
        ++tState.nIndex;
        --tState.nLeft;
        if (tState.nLeft)
            return 1;
    }
    tState.nIndex = 0;
    const unsigned int nChar = tState.nValue;
    if (nChar < 0x110000 && ((nChar & 0xFFFE) == 0xFFFE || nChar >= 0xFDD0 && nChar <= 0xFDEF))
        return 3;
    *pCodePoint = nChar;
    return 0;
}

__forceinline int GetPending(const State_1400C5940* pState)
{
    if (pState->reserved)
        return 1;
    return pState->phase ? 2 : 0;
}
// Writes U+FFFD in place of a code point; state bit 31 says whether the input goes on by one afterwards.
__forceinline int WriteReplacement(Text_140119520* pInput, Counter_1400C5940* pOutput, State_1400C5940* pState, int nFlags)
{
    const bool bConsume = (*(unsigned int*)pState >> 31) != 0;
    pState->bReplacing = 0;
    pState->bConsume = 0;
    unsigned int aReplacement[1];
    aReplacement[0] = 0xFFFD;
    Range_1400C5940 tReplacement;
    tReplacement.pCurrent = aReplacement;
    tReplacement.pEnd = aReplacement + 1;
    const int nResult = sub_00000001400C5940(&tReplacement, pOutput, pState, nFlags);
    if (nResult != 0)
    {
        if (nResult != 3)
        {
            pState->bReplacing = true;
            pState->bConsume = bConsume;
        }
        return nResult;
    }
    if (bConsume)
        ++pInput->pCurrent;
    return 0;
}

// Returns 0 when all went, 1 or 2 when a character is only begun, 3 at one that isn't valid.
// 0x0000000140119520
int sub_0000000140119520(Text_140119520* pInput, Counter_1400C5940* pOutput, State_1400C5940* pState, int nFlags)
{
    Result_140119520 tResult = { GetPending(pState) };
    int& nResult = tResult.n;
    if (pState->bReplacing)
    {
        nResult = WriteReplacement(pInput, pOutput, pState, nFlags);
        if (nResult != 0)
            return nResult;
    }
    while (*pInput->pCurrent != 0)
    {
        pState->bConsume = !pState->reserved;
        nResult = 0;
        if (pState->phase == 0)
        {
            unsigned int nCode;
            nResult = sub_0000000140B4F5E0(*pInput->pCurrent, &nCode, (int*)pState);
            if (nResult == 0)
                pState->value = nCode;
        }
        if (nResult == 0)
        {
            char cOut;
            nResult = sub_0000000140B4F920(pState->value, &cOut, pState);
        }
        if (nResult == 3)
        {
            if (!(nFlags & 1))
                return 3;
            const int nWritten = WriteReplacement(pInput, pOutput, pState, nFlags);
            if (nWritten != 0)
                return nWritten;
            nResult = 0;
        }
        else
        {
            if (nResult != 1)
                ++*pOutput->pCount;
            if (nResult != 2)
                ++pInput->pCurrent;
        }
    }
    return nResult;
}
