// Turns UTF-16 text that ends with a 0 into UTF-8 and only counts the bytes. A character that isn't valid is replaced by U+FFFD if that is asked for.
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
struct Text_1400C5390
{
    const unsigned short* pCurrent;         // 0x00: up to a 0
};
struct Result_1400C5390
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

__forceinline bool IsNoncharacter(unsigned int code)
{
    return code < 0x110000 && ((code & 0xFFFE) == 0xFFFE || code - 0xFDD0 <= 0x1F);
}

// Reads one UTF-16 unit: 0 with a code point in *out, 1 after the first half of a pair, 3 when the unit isn't valid.
// 0x0000000140B4F820
__declspec(noinline) int sub_0000000140B4F820(unsigned short code, unsigned int* out, State_1400C5940* state)
{
    switch (state->reserved)
    {
    case 0:{
        if ((unsigned short)(code & 0xF800) != 0xD800)
        {
            if (IsNoncharacter(code))
                return 3;
            *out = code;
            return 0;
        }
        if ((unsigned short)(code & 0xFC00) == 0xDC00)
            return 3;
        state->value = (code & 0x3FF) + 0x40;
        state->remaining = 1;
        state->reserved = 1;
        return 1;
    }
    case 1:{
        state->remaining = 0;
        state->reserved = 0;
        if ((unsigned short)(code & 0xFC00) != 0xDC00)
            return 3;
        const unsigned int nCode = (state->value << 10) | (code & 0x3FF);
        if (IsNoncharacter(nCode))
            return 3;
        State_1400C5940 tState = *state;
        *out = nCode;
        tState.value = nCode;
        *state = tState;
        return 0;
    }
    }
    return 3;
}

__forceinline int GetPending(const State_1400C5940* pState)
{
    if (pState->reserved)
        return 1;
    return pState->phase ? 2 : 0;
}
// Writes U+FFFD in place of a code point; state bit 31 says whether the input goes on by one afterwards.
__forceinline int WriteReplacement(Text_1400C5390* pInput, Counter_1400C5940* pOutput, State_1400C5940* pState, int nFlags)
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
// 0x00000001400C5390
int sub_00000001400C5390(Text_1400C5390* pInput, Counter_1400C5940* pOutput, State_1400C5940* pState, int nFlags)
{
    Result_1400C5390 tResult = { GetPending(pState) };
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
            nResult = sub_0000000140B4F820(*pInput->pCurrent, &nCode, pState);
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
