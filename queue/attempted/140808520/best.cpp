// Random float in [fLow, fHigh) from a raw 624-word generator: the next word's mantissa gives a float in [1, 2).
void sub_00000001408088E0(unsigned int* pState);   // 0x00000001408088E0

struct Random_140808520
{
    char aUnk00[0x18];
    unsigned int* pState;                   // 0x18
    unsigned int nIndex;                    // 0x20

    float RangeF(float fLow, float fHigh);
};

// 0x0000000140808520
float Random_140808520::RangeF(float fLow, float fHigh)
{
    unsigned int nNext;
    unsigned int* pWord;
    if (nIndex < 0x270)
    {
        nNext = nIndex + 1;
        pWord = &pState[nIndex];
    }
    else
    {
        sub_00000001408088E0(pState);
        pWord = pState;
        nNext = 1;
    }
    unsigned int nBits = (*pWord & 0x7fffff) | 0x3f800000;
    nIndex = nNext;
    float fRange = fHigh - fLow;
    float fBase = fLow - fRange;
    return fRange * *(float*)&nBits + fBase;
}
