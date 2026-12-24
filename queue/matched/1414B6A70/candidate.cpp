typedef void (*PFN1414B6A70)();

void sub_00000001414F7728();   // 0x00000001414F7728

extern PFN1414B6A70 g_0000000141C761F8;   // 0x0000000141C761F8

// Installs the handler, or the default one when none is given.
// 0x00000001414B6A70
void sub_00000001414B6A70(PFN1414B6A70 pfnHandler)
{
    g_0000000141C761F8 = pfnHandler == nullptr ? sub_00000001414F7728 : pfnHandler;
}
