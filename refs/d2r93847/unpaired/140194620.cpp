// 0x0000000140194620  Source/D2Client/Engine/GfxUtil.cpp
// Adapted from Iblis-Codex's GFXUTIL_GetComponentsMaxHeight (1.14d, Source/D2Client/Engine/GfxUtil.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2CelStrc;

struct D2GfxDataStrc
{
    int nFrame;                                      // +0x00
    int nUnk04;                                      // +0x04
    unsigned char nUnk08;                            // +0x08
    unsigned char nComponent;                        // +0x09
    unsigned short nUnk0A;                           // +0x0A
    int nUnk0C;                                      // +0x0C
    void* pUnk10[8];                                 // +0x10
    D2CelStrc* pCel;                                 // +0x50
    int nDirection;                                  // +0x58
    int nUnk5C;                                      // +0x5C
};

int GFXUTIL_ResolveUnitCelContext(D2UnitStrc* pUnit, D2GfxDataStrc* pToken, int* pItemId, int nMode);   // 0x0000000140195A90
unsigned char sub_0000000140650690();   // 0x0000000140650690
int D2CMPSpriteValidate(D2GfxDataStrc* pContext, int nArg2, int nArg3);   // 0x0000000141457A50
int CelGetOffsetY(D2CelStrc* pCel);   // 0x000000014145FDF0
int PLAYER_GetScreenOffsetY();   // 0x00000001400B9B70
int UNITS_GetClientCoordY(const D2UnitStrc* pUnit);   // 0x000000014034AFB0

// 0x0000000140194620
int GFXUTIL_GetComponentsMaxHeight(D2UnitStrc* pUnit, unsigned char* pList, unsigned char* pComponents, int* pMax, int nDirection, int nFrame)
{
    int nCount = 0;
    for (int i = 0; i < pList[0]; ++i)
    {
        D2GfxDataStrc tToken = {};
        tToken.nDirection = nDirection;
        tToken.nComponent = pComponents[i];
        tToken.nFrame = nFrame;
        int nItemId;
        if (GFXUTIL_ResolveUnitCelContext(pUnit, &tToken, &nItemId, -1) && D2CMPSpriteValidate(&tToken, !sub_0000000140650690(), 1) && tToken.pCel)
        {
            const int nHeight = CelGetOffsetY(tToken.pCel) - PLAYER_GetScreenOffsetY() + UNITS_GetClientCoordY(pUnit);
            if (nHeight > *pMax)
            {
                *pMax = nHeight;
            }
            ++nCount;
        }
    }
    return nCount;
}
