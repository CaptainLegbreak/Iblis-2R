// Source by chat 2r-8hy5 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
typedef void (*Fn_141040B40)();
void sub_0000000141059D50();   // 0x0000000141059D50
void sub_00000001410597B0();   // 0x00000001410597B0
void sub_000000014105A630();   // 0x000000014105A630
void sub_000000014105A4A0();   // 0x000000014105A4A0
void sub_0000000141059660();   // 0x0000000141059660
void sub_00000001410594F0();   // 0x00000001410594F0
void sub_000000014105ACB0();   // 0x000000014105ACB0
void sub_000000014105A7A0();   // 0x000000014105A7A0
void sub_000000014105B520();   // 0x000000014105B520
void sub_000000014105B2F0();   // 0x000000014105B2F0
void sub_000000014105B970();   // 0x000000014105B970
void sub_000000014105B740();   // 0x000000014105B740

struct Converter_141040B40
{
    char a00[0x50];
    int nFormat;                            // 0x50
    char a54[0x0C];
    Fn_141040B40 pfnFirst;                  // 0x60
    Fn_141040B40 pfnSecond;                 // 0x68
};

static inline void Set_141040B40(Converter_141040B40* pThis, Fn_141040B40 pfnFirst, Fn_141040B40 pfnSecond)
{
    pThis->pfnSecond = pfnSecond;
    pThis->pfnFirst = pfnFirst;
}

// Picks the two conversion routines for the format; false when the format has none.
// 0x0000000141040B40
bool sub_0000000141040B40(Converter_141040B40* pThis)
{
    int nFormat = pThis->nFormat;
    if (nFormat == 4 || nFormat == 5)
        Set_141040B40(pThis, sub_000000014105B970, sub_000000014105B740);
    else if (nFormat == 6 || nFormat == 7)
        Set_141040B40(pThis, sub_000000014105B520, sub_000000014105B2F0);
    else if (nFormat == 8 || nFormat == 9)
        Set_141040B40(pThis, sub_000000014105ACB0, sub_000000014105A7A0);
    else if (nFormat == 0x21)
        Set_141040B40(pThis, sub_0000000141059D50, sub_00000001410597B0);
    else if (nFormat == 0x1E)
        Set_141040B40(pThis, sub_000000014105A630, sub_000000014105A4A0);
    else if (nFormat == 0x1C)
        Set_141040B40(pThis, sub_0000000141059660, sub_00000001410594F0);
    else
        return false;
    return true;
}
