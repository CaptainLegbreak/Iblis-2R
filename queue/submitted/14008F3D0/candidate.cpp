#include "D2Assert.h"
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct Rect_14008F3D0
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};
struct Layout_140125EE0
{
    unsigned int nFlags;                    // 0x00
    Rect_14008F3D0 tArea;                   // 0x04
    Rect_14008F3D0 tMargins;                // 0x14
    D2CoordStrc tOrigin;                    // 0x24
};
struct StaticPath_14008F3D0
{
    void* p00;                              // 0x00
    D2CoordStrc tPixel;                     // 0x08
};
struct DynamicPath_14008F3D0
{
    void* p00;                              // 0x00
    int nPixelX;                            // 0x08
    int nPixelY;                            // 0x0C
};
struct D2UnitStrc
{
    int type;                               // 0x00
    char pad04[0x38 - 0x04];
    union
    {
        StaticPath_14008F3D0* pStaticPath;  // 0x38
        DynamicPath_14008F3D0* pDynamicPath;
    };
};
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern Layout_140125EE0* g_0000000141C79070;   // 0x0000000141C79070
extern int g_000000014189D3E0;   // 0x000000014189D3E0
extern int g_000000014189D3E4;   // 0x000000014189D3E4
D2UnitStrc* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
void sub_000000014008E210(D2UnitStrc* pUnit, int* pFirst, int* pSecond, char* pszText);   // 0x000000014008E210

static __forceinline void LAYOUT_GetArea(const Layout_140125EE0* pLayout, int* pLeft, int* pTop, int* pRight, int* pBottom)
{
    D2_ASSERT(pLayout);
    *pLeft = pLayout->tArea.nLeft;
    *pTop = pLayout->tArea.nTop;
    *pRight = pLayout->tArea.nRight;
    *pBottom = pLayout->tArea.nBottom;
}
static __forceinline void LAYOUT_GetOrigin(const Layout_140125EE0* pLayout, int* pX, int* pY)
{
    D2_ASSERT(pLayout);
    *pX = pLayout->tOrigin.nX;
    *pY = pLayout->tOrigin.nY;
}
static __forceinline void UNITS_GetClientCoords(const D2UnitStrc* pUnit, D2CoordStrc* pCoords)
{
    D2_ASSERT(pUnit);
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        *pCoords = pUnit->pStaticPath->tPixel;
        break;
    default:
        pCoords->nX = pUnit->pDynamicPath->nPixelX;
        pCoords->nY = pUnit->pDynamicPath->nPixelY;
        break;
    }
}

// Shows the text over a unit's head while the unit is on the part of the screen that the panels leave free.
// 0x000000014008F3D0
void sub_000000014008F3D0(D2UnitStrc* pUnit)
{
    const int nPanels = g_0000000141DD23B8;
    if (pUnit == sub_000000014006B290(g_PlayerIndex))
        return;
    int nLeft, nTop, nRight, nBottom;
    LAYOUT_GetArea(g_0000000141C79070, &nLeft, &nTop, &nRight, &nBottom);
    int nX, nY;
    LAYOUT_GetOrigin(g_0000000141C79070, &nX, &nY);
    Rect_14008F3D0 tView;
    tView.nLeft = nX;
    tView.nTop = nY;
    tView.nRight = nX + nRight - nLeft;
    tView.nBottom = nY + nBottom - nTop;
    const Rect_14008F3D0 tRect = tView;
    D2CoordStrc tAt;
    UNITS_GetClientCoords(pUnit, &tAt);
    tAt.nY += -tRect.nTop - 70;
    tAt.nX += -tRect.nLeft;
    switch (nPanels)
    {
    case 1:
        tAt.nX -= g_000000014189D3E0 / 4;
        if (tAt.nX > g_000000014189D3E0 / 2)
            return;
        break;
    case 2:
        tAt.nX += g_000000014189D3E0 / 4;
        if (tAt.nX < g_000000014189D3E0 / 2)
            return;
        break;
    }
    if (tAt.nY > 0 && tAt.nY < g_000000014189D3E0 && tAt.nX > -50 && tAt.nX < g_000000014189D3E4 + 50)
    {
        int nFirst, nSecond;
        char szText[1024];
        sub_000000014008E210(pUnit, &nFirst, &nSecond, szText);
    }
}
