struct Input_141443040 { int nSize; };
struct State_141443040 { char aPad[8]; int n8; };

void sub_0000000141446930(Input_141443040* pInput, State_141443040* pState);   // 0x0000000141446930
void sub_0000000141448920(Input_141443040* pInput, State_141443040* pState);   // 0x0000000141448920
void sub_00000001414484A0(Input_141443040* pInput, State_141443040* pState);   // 0x00000001414484A0
void sub_0000000141448740(Input_141443040* pInput, State_141443040* pState);   // 0x0000000141448740

// Picks one of four routines by size (400 and up, 120 and up, under 256, the rest), then clears the state's count.
// 0x0000000141443040
void sub_0000000141443040(Input_141443040* pInput, State_141443040* pState)
{
    if (pInput->nSize >= 400)
        sub_0000000141446930(pInput, pState);
    else if (pInput->nSize >= 120)
        sub_0000000141448920(pInput, pState);
    else if (pInput->nSize * 2 < 0x1FF)
        sub_00000001414484A0(pInput, pState);
    else
        sub_0000000141448740(pInput, pState);
    pState->n8 = 0;
}
