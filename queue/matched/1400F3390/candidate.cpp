#include "D2Assert.h"
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char pad004[0x58];
    int nCurrentFramePrecise;                               // 0x05C
};
int sub_0000000140236A20(D2UnitStrc* pUnit);   // 0x0000000140236A20
struct Tile_1400F3390
{
    int n00;                                // 0x00
    int nWidth;                             // 0x04
    int nHeight;                            // 0x08
    int nLeft;                              // 0x0C
    int nTop;                               // 0x10
};
// How a file is asked for; the name comes back in it.
struct Request_1400F55C0
{
    int nKind;                              // 0x00
    int n04;                                // 0x04
    char b08;                               // 0x08
    bool b09;                               // 0x09
    short n0A;                              // 0x0A
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    int nNumber;                            // 0x38
    int n3C;                                // 0x3C
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    Tile_1400F3390* pCel;                  // 0x50
    int nUnit;                              // 0x58
    int n5C;                                // 0x5C
};
int GFXUTIL_ResolveUnitCelContext(void* p0, Request_1400F55C0* pRequest, void* pResult, int nIndex);   // 0x00000001400F3D00
int sub_0000000140C222E0(Request_1400F55C0* pRequest, void* p1, int n2);   // 0x0000000140C222E0
int sub_00000001400CBA30(D2UnitStrc* pUnit, int nX, int nY, int n3, int n4);   // 0x00000001400CBA30
extern int g_000000014189D3E0;   // 0x000000014189D3E0
extern int g_000000014189D3E4;   // 0x000000014189D3E4
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8
extern int g_0000000141DD23BC;   // 0x0000000141DD23BC
extern int g_0000000141DD23C0;   // 0x0000000141DD23C0

inline int GetPanelShift()
{
    switch (g_0000000141DD23B8)
    {
    case 1:
        return -(g_000000014189D3E0 / 4);
    case 2:
        return g_000000014189D3E0 / 4;
    default:
        return 0;
    }
}
inline int GetScreenLeft() { return g_0000000141DD23C0 - GetPanelShift(); }
inline int GetScreenTop() { return g_0000000141DD23BC - 8; }
inline int GetFrame(D2UnitStrc* pUnit) { D2_ASSERT(pUnit); return pUnit->nCurrentFramePrecise; }
inline int IsOnScreen(Tile_1400F3390* pCel, int nX, int nY)
{
    const int nHeight = pCel->nHeight;
    const int nBottom = nY + pCel->nTop;
    const int nLeft = nX + pCel->nLeft;
    const int nWidth = pCel->nWidth;
    if (nLeft > g_000000014189D3E0)
        return 0;
    if (nLeft + nWidth < 0)
        return 0;
    if (nBottom - nHeight > g_000000014189D3E4)
        return 0;
    if (nBottom + nHeight < 0)
        return 0;
    return 1;
}
inline int Ask(Request_1400F55C0* pRequest, D2UnitStrc* pUnit, void* p2, int nUnit, int nKind, void* pResult, bool bFlag, int nIndex)
{
    pRequest->p40 = p2;
    pRequest->nUnit = nUnit;
    pRequest->nKind = nKind;
    pRequest->b09 = bFlag;
    return GFXUTIL_ResolveUnitCelContext(pUnit, pRequest, pResult, nIndex);
}

// Whether the picture of a unit's frame touches the screen when it is drawn at this place.
// 0x00000001400F3390
int sub_00000001400F3390(D2UnitStrc* pUnit, int nWorldX, int nWorldY)
{
    const int nX = nWorldX - GetScreenLeft();
    const int nY = nWorldY - GetScreenTop();
    if (!sub_00000001400CBA30(pUnit, nX, nY, 0, 0))
        return 0;
    const int nFrame = GetFrame(pUnit);
    Request_1400F55C0 tRequest = {};
    const unsigned char nUnit = (unsigned char)sub_0000000140236A20(pUnit);
    int nResult;
    if (!Ask(&tRequest, pUnit, nullptr, nUnit, nFrame >> 8, &nResult, true, -1))
        return 0;
    if (!sub_0000000140C222E0(&tRequest, nullptr, 1))
        return 0;
    if (tRequest.pCel)
        return IsOnScreen(tRequest.pCel, nX, nY);
    return 0;
}
