#include "D2Assert.h"
extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

void sub_0000000140174090(unsigned char nMode);   // 0x0000000140174090
// iblis: differs the callee ignores its argument; this caller passes its own byte straight through
void sub_0000000140148C10(unsigned char nId, int nArg2, unsigned short wArg3, int nArg4);   // 0x0000000140148C10
extern int g_0000000141EDAF5C;   // 0x0000000141EDAF5C
extern unsigned short g_000000014198C8A4;   // 0x000000014198C8A4
extern int g_0000000141D705CC;   // 0x0000000141D705CC
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
struct D2UnitStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
D2UnitStrc* sub_0000000140172100();   // 0x0000000140172100
void sub_000000014027E820(D2UnitStrc* pUnit, D2CoordStrc* pCoords);   // 0x000000014027E820
struct Layout_140151020
{
    unsigned nFlags;                        // 0x00
    char pad04[0x24 - 0x04];
    int nOffsetX;                           // 0x24
    int nOffsetY;                           // 0x28
};
extern Layout_140151020* g_0000000141D68290;   // 0x0000000141D68290
void sub_00000001401A0330(int nX, int nY, void* pArg3, void* pArg4, int nFlag);   // 0x00000001401A0330
bool sub_0000000140174200();   // 0x0000000140174200
extern void* g_0000000141EDAFA8;   // 0x0000000141EDAFA8
extern unsigned int g_0000000141EDAF8C;   // 0x0000000141EDAF8C
extern unsigned int g_0000000141EDAF88;   // 0x0000000141EDAF88
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
extern void* g_00000001419F0968;   // 0x00000001419F0968

typedef void (*DialogFn_14017E3D0)();
struct DialogLine_14017E3D0
{
    char szText[0x78];                      // 0x00
    int nColor;                             // 0x78
    int nAlign;                             // 0x7C
    DialogFn_14017E3D0 pfnSelect;           // 0x80
    int bSelectable;                        // 0x88
};
struct Dialog_14017E3D0
{
    char pad00[0x18];
    int nSelectable;                        // 0x18
    int nLines;                             // 0x1C
    char pad20[0x30 - 0x20];
    DialogLine_14017E3D0 aLines[1];         // 0x30
};

inline void* OpenDialog_140174210(int nX, int nY, bool (*pfnClose)())
{
    // The tree declares the dialog opener as void; this caller keeps the dialog it returns.
    using Fn = void* (*)(int, int, void*, void*, int);
    return reinterpret_cast<Fn>(sub_00000001401A0330)(nX, nY, (void*)pfnClose, nullptr, 0);
}

static __forceinline void AddTextLine(Dialog_14017E3D0* pDialog, const char* szText, int nColor, int nAlign, DialogFn_14017E3D0 pfnSelect, int bSelectable)
{
    DialogLine_14017E3D0* pLine = &pDialog->aLines[pDialog->nLines++];
    pLine->nColor = nColor;
    pLine->nAlign = nAlign;
    pLine->pfnSelect = pfnSelect;
    pLine->bSelectable = bSelectable;
    unsigned long long nCopy = 0x77;
    unsigned long long nLength = strlen(szText);
    if (nLength < 0x77)
        nCopy = nLength;
    memcpy(pLine->szText, szText, nCopy);
    pLine->szText[nCopy] = 0;
    pLine->szText[0x77] = 0;
    if (bSelectable)
        ++pDialog->nSelectable;
}

// Opens the "please wait" box over the NPC the player is talking to, for a minute.
// 0x0000000140174210
bool sub_0000000140174210(unsigned char nMode)
{
    sub_0000000140174090(nMode);
    sub_0000000140148C10(0x52, g_0000000141EDAF5C, g_000000014198C8A4, g_0000000141D705CC);
    g_0000000141EDAEA4 = 7;
    int nY = 0;
    D2CoordStrc tCoords;
    tCoords.nX = 0;
    tCoords.nY = nY;
    int nX = 0;
    if (sub_0000000140172100())
    {
        sub_000000014027E820(sub_0000000140172100(), &tCoords);
        Layout_140151020* pLayout = g_0000000141D68290;
        D2_ASSERT(pLayout);
        nY = tCoords.nY;
        nX = tCoords.nX;
        nY += -150 - pLayout->nOffsetY;
        nX -= pLayout->nOffsetX;
        if (nY < 20)
            nY = 20;
    }
    g_0000000141EDAFA8 = OpenDialog_140174210(nX, nY, sub_0000000140174200);
    const unsigned int nTimeout = GetTickCount() + 60000;
    g_0000000141EDAF8C = 0;
    g_0000000141EDAF88 = nTimeout;
    AddTextLine((Dialog_14017E3D0*)g_0000000141EDAFA8, (const char*)sub_00000001404C3B50(0xD19, g_00000001419F0968), 1, 0, nullptr, 0);
    return true;
}
