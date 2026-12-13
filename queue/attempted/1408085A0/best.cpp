// Draws the next generator word and turns its low 23 bits into a float in [0, 1), regenerating the state when it is spent.
struct Twister_00000001408085A0
{
    char unk0x00[0x18];
    unsigned int* pState;   // 0x18
    unsigned int nIndex;    // 0x20
};

void sub_00000001408088E0(Twister_00000001408085A0* pThis);   // 0x00000001408088E0

// 0x00000001408085A0
float sub_00000001408085A0(Twister_00000001408085A0* pThis)
{
    unsigned int* pWord;
    unsigned int nNext;
    if (pThis->nIndex < 624)
    {
        nNext = pThis->nIndex + 1;
        pWord = &pThis->pState[pThis->nIndex];
    }
    else
    {
        sub_00000001408088E0(pThis);
        pWord = pThis->pState;
        nNext = 1;
    }
    union { unsigned int nBits; float fValue; } tValue;
    tValue.nBits = *pWord & 0x7FFFFF;
    pThis->nIndex = nNext;
    tValue.nBits |= 0x3F800000;
    return tValue.fValue - 1.0f;
}
