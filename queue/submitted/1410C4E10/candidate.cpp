// Source by chat 2r-8hy5 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
typedef void (*Fn_1410C4E10)();
void sub_00000001410DE020();   // 0x00000001410DE020
void sub_00000001410DDA80();   // 0x00000001410DDA80
void sub_00000001410DE900();   // 0x00000001410DE900
void sub_00000001410DE770();   // 0x00000001410DE770
void sub_00000001410DD930();   // 0x00000001410DD930
void sub_00000001410DD7C0();   // 0x00000001410DD7C0
void sub_00000001410DEF80();   // 0x00000001410DEF80
void sub_00000001410DEA70();   // 0x00000001410DEA70
void sub_00000001410DF7F0();   // 0x00000001410DF7F0
void sub_00000001410DF5C0();   // 0x00000001410DF5C0
void sub_00000001410DFC40();   // 0x00000001410DFC40
void sub_00000001410DFA10();   // 0x00000001410DFA10

struct Converter_1410C4E10
{
    char a00[0x50];
    int nFormat;                            // 0x50
    char a54[0x0C];
    Fn_1410C4E10 pfnFirst;                  // 0x60
    Fn_1410C4E10 pfnSecond;                 // 0x68
};

static inline void Set_1410C4E10(Converter_1410C4E10* pThis, Fn_1410C4E10 pfnFirst, Fn_1410C4E10 pfnSecond)
{
    pThis->pfnSecond = pfnSecond;
    pThis->pfnFirst = pfnFirst;
}

// Picks the two conversion routines for the format; false when the format has none.
// 0x00000001410C4E10
bool sub_00000001410C4E10(Converter_1410C4E10* pThis)
{
    int nFormat = pThis->nFormat;
    if (nFormat == 4 || nFormat == 5)
        Set_1410C4E10(pThis, sub_00000001410DFC40, sub_00000001410DFA10);
    else if (nFormat == 6 || nFormat == 7)
        Set_1410C4E10(pThis, sub_00000001410DF7F0, sub_00000001410DF5C0);
    else if (nFormat == 8 || nFormat == 9)
        Set_1410C4E10(pThis, sub_00000001410DEF80, sub_00000001410DEA70);
    else if (nFormat == 0x21)
        Set_1410C4E10(pThis, sub_00000001410DE020, sub_00000001410DDA80);
    else if (nFormat == 0x1E)
        Set_1410C4E10(pThis, sub_00000001410DE900, sub_00000001410DE770);
    else if (nFormat == 0x1C)
        Set_1410C4E10(pThis, sub_00000001410DD930, sub_00000001410DD7C0);
    else
        return false;
    return true;
}
