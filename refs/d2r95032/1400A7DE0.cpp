extern "C" int abs(int nValue);
#pragma intrinsic(abs)

struct D2GlobalStateStrc
{
    char pad0x0000[0x66D0];
    unsigned char nLevel_66D0;              // 0x66D0
    char pad0x66D1[0x6740 - 0x66D1];
    int nSetting_6740;                      // 0x6740
    char pad0x6744[0x16098 - 0x6744];
    unsigned char nApplied_16098;           // 0x16098
    char pad0x16099[0x129040 - 0x16099];
    unsigned char bDirty_129040;            // 0x129040
    char pad0x129041[0x1290A0 - 0x129041];
    unsigned char nDifficultyMode;          // 0x1290A0
};

D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs other units call it only for its side effects and declare it void(); this caller writes the setting fields through the returned state pointer

// Applies a new setting value: stores 5 - value, then (when |5 - value| <= 4) the level and marks it
// dirty when it changed outside difficulty modes 0-2; keeps the raw value at +0x6740.
// 0x00000001400A7DE0
void sub_00000001400A7DE0(void* pThis, const int* pValue)
{
    int nValue = *pValue;
    sub_000000014085BA30()->nLevel_66D0 = (unsigned char)(5 - nValue);
    D2GlobalStateStrc* pState = sub_000000014085BA30();
    unsigned char nLevel = (unsigned char)abs(5 - nValue);
    if (nLevel <= 4)
    {
        pState->nLevel_66D0 = nLevel;
        if (nLevel != pState->nApplied_16098)
        {
            pState->bDirty_129040 = 1;
            pState->nApplied_16098 = nLevel;
            if (pState->nDifficultyMode <= 2)
                pState->bDirty_129040 = 0;
        }
    }
    sub_000000014085BA30()->nSetting_6740 = nValue;
}
