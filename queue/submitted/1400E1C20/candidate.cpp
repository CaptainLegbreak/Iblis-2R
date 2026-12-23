// GFX_DrawItemCel
// After Iblis-Codex's GFX_DrawItemCel (1.14d 0x0046EE80, Source/D2Client/ENGINE/Gfx.cpp). D2R takes the gold pile size
// from a helper, can centre the item on the point and reports success as a bool.

struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x10
};

struct D2CelStrc
{
    int unk0x00;                            // 0x00
    unsigned int nWidth;                    // 0x04
    unsigned int nHeight;                   // 0x08
    int nOffsetX;                           // 0x0C
    int nOffsetY;                           // 0x10
};

struct Request_140114860
{
    int nKind;                              // 0x00
    int pad04;                              // 0x04
    char b08;                               // 0x08
    bool b09;                               // 0x09
    short pad0A;                            // 0x0A
    int pad0C;                              // 0x0C
    int n10;                                // 0x10
    int pad14;                              // 0x14
    int n18;                                // 0x18
    int pad1C;                              // 0x1C
    void* pad20[3];                         // 0x20
    int nNumber;                            // 0x38
    int pad3C;                              // 0x3C
    void* p40;                              // 0x40
    void* pad48;                            // 0x48
    D2CelStrc* pCel;                        // 0x50
    int nUnit;                              // 0x58
    int pad5C;                              // 0x5C
};

extern int g_000000014198C3C0;   // 0x000000014198C3C0
extern int g_000000014198C3C4;   // 0x000000014198C3C4

void sub_00000001400DE880(D2UnitStrc* pUnit, unsigned int nLayer, int nFlags, int nX, int nY, int nUnused);   // 0x00000001400DE880
int sub_0000000140113060(void* p0, Request_140114860* pRequest, void* pResult, int nIndex);   // 0x0000000140113060
int sub_000000014026E730(D2UnitStrc* unit);   // 0x000000014026E730
void* sub_00000001402742C0(D2UnitStrc* pPlayer, D2UnitStrc* pItem, unsigned char* pColor, int nTransType);   // 0x00000001402742C0
void sub_0000000140526D80(Request_140114860* pRequest, int nX, int nY, unsigned int nUnused, int nDrawMode, void* pPalette);   // 0x0000000140526D80
int sub_0000000140C9DDB0(Request_140114860* pRequest, void* p1, int n2);   // 0x0000000140C9DDB0

inline int GFXUTIL_IsCelOnScreen(D2CelStrc* pCel, int nX, int nY, int bFlag)
{
    int nHeight = pCel->nHeight;
    int nBottom = pCel->nOffsetY + nY;
    int nLeft = pCel->nOffsetX + nX;
    int nWidth = pCel->nWidth;
    if (bFlag)
    {
        nLeft -= nHeight;
        nWidth += nHeight;
    }

    if (nLeft > g_000000014198C3C0)
        return 0;

    if (nLeft + nWidth < 0)
        return 0;

    if (nBottom - nHeight > g_000000014198C3C4)
        return 0;

    return nBottom + nHeight >= 0;
}

inline unsigned int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

// 0x00000001400E1C20
bool GFX_DrawItemCel(D2UnitStrc* pItem, int nX, int nY, bool bCentered)
{
    if (!pItem || pItem->dwUnitType != 4)
        return false;

    int nSize = 0;
    switch (sub_000000014026E730(pItem))
    {
    case 0:
        nSize = 0;
        break;
    case 1:
        nSize = 1;
        break;
    case 2:
        nSize = 2;
        break;
    case 3:
        nSize = 3;
        break;
    }

    Request_140114860 tContext = {};
    tContext.nUnit = nSize;
    tContext.nKind = 0;
    tContext.b09 = true;
    unsigned char nShift;
    if (!sub_0000000140113060(pItem, &tContext, &nShift, -1) || !sub_0000000140C9DDB0(&tContext, nullptr, 1))
        return false;

    D2CelStrc* pCel = tContext.pCel;
    const unsigned int nWidth = pCel->nWidth;
    const unsigned int nHeight = pCel->nHeight;
    if (bCentered)
    {
        nX -= nWidth >> 1;
        nY -= nHeight >> 1;
    }

    if (!GFXUTIL_IsCelOnScreen(pCel, nX, nY + nHeight, 0))
        return false;

    void* pPalette = sub_00000001402742C0(nullptr, pItem, &nShift, 1);
    int nDrawMode = 5;
    if (ITEMS_CheckItemFlag(pItem, 0x400000))
        nDrawMode = 1;
    sub_0000000140526D80(&tContext, nX, nY + nHeight, 0xFFFFFFFFu, nDrawMode, pPalette);
    sub_00000001400DE880(pItem, 0xFFFFFFFFu, 0, nX + (nWidth >> 1), nY + (nHeight >> 1), 0);
    return true;
}
