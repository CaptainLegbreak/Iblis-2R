struct Input_1414D1670 { int nSize; };
struct State_1414D1670 { char aPad[8]; int n8; };

void sub_00000001414D4F60(Input_1414D1670* pInput, State_1414D1670* pState);   // 0x00000001414D4F60
void sub_00000001414D6F50(Input_1414D1670* pInput, State_1414D1670* pState);   // 0x00000001414D6F50
void sub_00000001414D6AD0(Input_1414D1670* pInput, State_1414D1670* pState);   // 0x00000001414D6AD0
void sub_00000001414D6D70(Input_1414D1670* pInput, State_1414D1670* pState);   // 0x00000001414D6D70

// Picks one of four routines by size (400 and up, 120 and up, under 256, the rest), then clears the state's count.
// 0x00000001414D1670
void sub_00000001414D1670(Input_1414D1670* pInput, State_1414D1670* pState)
{
    if (pInput->nSize >= 400)
        sub_00000001414D4F60(pInput, pState);
    else if (pInput->nSize >= 120)
        sub_00000001414D6F50(pInput, pState);
    else if (pInput->nSize * 2 < 0x1FF)
        sub_00000001414D6AD0(pInput, pState);
    else
        sub_00000001414D6D70(pInput, pState);
    pState->n8 = 0;
}
