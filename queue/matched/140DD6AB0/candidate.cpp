// Clamps the input's value at +0x1C to [0, 0.1], copies it to the state at +0x7E8, then updates the sub-object at
// +0x1E0 with the state's sum (+0x1C plus +0x14), two fixed factors and the count at +0x878. Always returns false.
struct Input_0000000140DD6AB0
{
    char a00[0x1C];
    float fValue;                           // 0x1C
};

struct State_0000000140DD6AB0
{
    char a00[0x14];
    float fBase;                            // 0x14
    char a18[0x04];
    float fValue;                           // 0x1C
};

struct Part_0000000140DD6AB0
{
    char a00[0x08];
};

void sub_0000000140DF1FA0(Part_0000000140DD6AB0* pPart, float fValue, float fFactor, float fScale, float fCount);   // 0x0000000140DF1FA0

struct Owner_0000000140DD6AB0
{
    char a000[0x1E0];
    Part_0000000140DD6AB0 tPart;            // 0x1E0
    char a1E8[0x7E8 - 0x1E8];
    State_0000000140DD6AB0* pState;         // 0x7E8
    char a7F0[0x878 - 0x7F0];
    int nCount;                             // 0x878
};

// 0x0000000140DD6AB0
bool sub_0000000140DD6AB0(Owner_0000000140DD6AB0* pThis, Input_0000000140DD6AB0* pInput)
{
    if (pInput->fValue < 0.0f)
        pInput->fValue = 0.0f;
    else if (pInput->fValue > 0.1f)
        pInput->fValue = 0.1f;
    pThis->pState->fValue = pInput->fValue;
    sub_0000000140DF1FA0(&pThis->tPart, pThis->pState->fValue + pThis->pState->fBase, 0.0187f, 1.29f, (float)pThis->nCount);
    return false;
}
