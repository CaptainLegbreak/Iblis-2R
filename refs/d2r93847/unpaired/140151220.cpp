// 0x0000000140151220  D2Client\src\Engine\Gfx.cpp
// iblis: std:c++17
// Adapted from Iblis-Codex GFX_DrawUnitShadow (1.14d 0x00471620). D2R draws the simple shadow only when
// 0x140650690 allows it, reads the unit through accessors and the objects.txt record with the unit's data set, takes
// the display inventory through Engine.h's inline, lets 0x1401943D0 adjust the frame for the layer header, and
// drops the layer-count assert.

struct D2UnitStrc;
struct D2InventoryStrc;
struct D2CelStrc;

struct D2ObjectsTxt
{
    char _unk0x00[0x108];
    int nXOffset;                                      // +0x108
    int nYOffset;                                      // +0x10C
};

struct D2GfxLayerHeaderStrc
{
    unsigned char nLayers;                             // +0x00
    unsigned char nFrames;                             // +0x01
    unsigned char nArg;                                // +0x02
};

struct D2GfxDataStrc
{
    int nFrame;                                        // +0x00
    unsigned char nFlags;                              // +0x04
    unsigned char nUnk05;                              // +0x05
    unsigned short nUnk06;                             // +0x06
    unsigned char nUnk08;                              // +0x08
    unsigned char nComponent;                          // +0x09
    unsigned short nUnk0A;                             // +0x0A
    int nUnk0C;                                        // +0x0C
    int nMode;                                         // +0x10
    int nOverlay;                                      // +0x14
    unsigned int dwUnitToken;                          // +0x18
    unsigned int dwComponentToken;                     // +0x1C
    unsigned int dwArmorType;                          // +0x20
    unsigned int dwModeToken;                          // +0x24
    unsigned int dwWClassToken;                        // +0x28
    const char* szName;                                // +0x30
    int nFrames;                                       // +0x38
    void* pCelFile;                                    // +0x40
    int nDrawFlag;                                     // +0x48
    D2CelStrc* pCel;                                   // +0x50
    int nDirection;                                    // +0x58
    unsigned int dwFlags;                              // +0x5C
};

extern "C" void* memset(void* pDst, int nValue, unsigned long long nSize);

extern int gnScreenWidth_00000001422A0D68;   // 0x00000001422A0D68

int sub_000000014034FFE0(D2UnitStrc* pUnit);   // 0x000000014034FFE0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int sub_0000000140194F60(D2UnitStrc* pUnit);   // 0x0000000140194F60
unsigned char sub_0000000140650690();   // 0x0000000140650690
int GFX_DrawSimpleUnitShadow(D2UnitStrc* pUnit);   // 0x0000000140150FE0
int sub_0000000140901780();   // 0x0000000140901780
int sub_0000000140901D90();   // 0x0000000140901D90
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
int sub_0000000140152940(D2UnitStrc* pUnit);   // 0x0000000140152940
void sub_0000000140901E70(int nMode);   // 0x0000000140901E70
int sub_0000000140193690(void* pObject);   // 0x0000000140193690
int sub_00000001401936B0(void* pObject);   // 0x00000001401936B0
int sub_00000001401936D0(void* pObject);   // 0x00000001401936D0
int sub_00000001401936F0(void* pObject);   // 0x00000001401936F0
int UNITS_GetPrecisionX(const D2UnitStrc* pUnit);   // 0x0000000140349D90
int UNITS_GetPrecisionY(const D2UnitStrc* pUnit);   // 0x0000000140349DE0
int sub_00000001406BBB00(int nX, int nY);   // 0x00000001406BBB00
void sub_00000001406BBC70(int nX, int nY, int nZ, int* pX, int* pY);   // 0x00000001406BBC70
int PLAYER_GetScreenOffsetX();   // 0x00000001400B9B20
int PLAYER_GetScreenOffsetY();   // 0x00000001400B9B70
int sub_00000001400B9B80();   // 0x00000001400B9B80
int UNITS_GetClientCoordX(const D2UnitStrc* pUnit);   // 0x000000014034AF60
int UNITS_GetClientCoordY(const D2UnitStrc* pUnit);   // 0x000000014034AFB0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
int sub_0000000140152390(D2UnitStrc* pUnit, int nX, int nY, int nArg1, int nArg2);   // 0x0000000140152390
int UNITS_GetAnimOrSeqMode(D2UnitStrc* pUnit);   // 0x00000001403494F0
void D2COMMON_11013_ConvertMode(D2UnitStrc* pUnit, int* pUnitType, int* pClassId, int* pMode, const char* szFile, int nLine);   // 0x000000014033A1F0
void UNITS_GetShiftedFrameMetrics(D2UnitStrc* ptUnit, int* pFrameNo, int* pFrameCount);   // 0x0000000140349E70
int sub_000000014034FB00_TestFlag(D2UnitStrc* pUnit, int nFlag);   // 0x000000014034FB00
int STATES_CheckStateMaskOnUnit(D2UnitStrc* pUnit, int nStateMask);   // 0x0000000140336280
D2UnitStrc* CUNIT_GetOwnerUnit(D2UnitStrc* pUnit);   // 0x000000014009A7B0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int COMPOSIT_GetWeaponClassId(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, int* pWeaponClassId, int nAnimMode, int bUseConvertedMode);   // 0x00000001403B6E00
void* sub_0000000140152F50(D2UnitStrc* pUnit, int nWeaponClass, int nArg);   // 0x0000000140152F50
void* sub_0000000140151780(D2UnitStrc* pUnit, int nWeaponClass, int nArg);   // 0x0000000140151780
void* sub_00000001401529D0(D2UnitStrc* pUnit, int nMode);   // 0x00000001401529D0
D2GfxLayerHeaderStrc* sub_00000001400A9BB0(void* pGfx);   // 0x00000001400A9BB0
void sub_00000001401943D0(int nFrames, int* pFrameCount, int* pFrame);   // 0x00000001401943D0
int UNITS_GetDirection(const D2UnitStrc* pUnit);   // 0x0000000140349B20
void sub_0000000140194960(D2UnitStrc* pUnit, int nType, int nClass, int nMode, int* pDirection, int* pComponent, int* pUnused, int nArg, int nFlag);   // 0x0000000140194960
unsigned char* sub_0000000140194740(void* pGfx, int nComponent, int nFrame);   // 0x0000000140194740
int GFXUTIL_GetComponentsMaxHeight(D2UnitStrc* pUnit, unsigned char* pList, unsigned char* pComponents, int* pMax, int nDirection, int nFrame);   // 0x0000000140194620
int sub_0000000140194780(void* pGfx, unsigned char nLayer);   // 0x0000000140194780
int sub_0000000140194ED0(D2GfxDataStrc* pContext, D2UnitStrc* pUnit, int nArg, int nDirection, int nFrameNo, int* pOut, int nArg2, int nArg3);   // 0x0000000140194ED0
void sub_0000000140656540(D2GfxDataStrc* pContext, int nX, int nY);   // 0x0000000140656540

// Engine.h's inventory lookup: a shapeshifted unit with state mask 0x26 shows its owner's inventory.
inline D2InventoryStrc* CLIENT_GetDisplayInventory(D2UnitStrc* pUnit)
{
    if (!sub_000000014034FB00_TestFlag(pUnit, 8))
    {
        return UNITS_GetInventory(pUnit, "D2Client\\include\\D2Client\\Engine.h", 360);
    }

    if (STATES_CheckStateMaskOnUnit(pUnit, 0x26))
    {
        D2UnitStrc* pOwner = CUNIT_GetOwnerUnit(pUnit);
        if (pOwner)
        {
            return UNITS_GetInventory(pOwner, "D2Client\\include\\D2Client\\Engine.h", 372);
        }
    }

    return UNITS_GetInventory(pUnit, "D2Client\\include\\D2Client\\Engine.h", 379);
}

// 0x0000000140151220
int GFX_DrawUnitShadow(D2UnitStrc* pUnit)
{
    if (sub_000000014034FFE0(pUnit) || STATES_CheckState(pUnit, 0x92))
    {
        return 0;
    }

    if (!sub_0000000140194F60(pUnit))
    {
        if (sub_0000000140650690())
        {
            GFX_DrawSimpleUnitShadow(pUnit);
        }
        return 1;
    }

    int nX;
    int nY;
    int bTownMode = 0;
    const int nPrevMode = sub_0000000140901780();
    if (nPrevMode && sub_0000000140901D90() && pUnit == sub_000000014009A480(sub_000000014008B2D0()) && !sub_0000000140152940(pUnit))
    {
        sub_0000000140901E70(0);
        bTownMode = 1;
    }

    const int bPerspective = sub_0000000140901D90();
    if (bPerspective)
    {
        const int nHalf = sub_0000000140193690(pUnit) / 2;
        const int nPrecX = UNITS_GetPrecisionX(pUnit) - nHalf;
        const int nPrecY = UNITS_GetPrecisionY(pUnit) - nHalf;
        if (!sub_00000001406BBB00(nPrecX, nPrecY))
        {
            if (bTownMode)
            {
                sub_0000000140901E70(nPrevMode);
            }
            return 0;
        }

        sub_00000001406BBC70(nPrecX, nPrecY, 0, &nX, &nY);
        nX += PLAYER_GetScreenOffsetX();
        nY += PLAYER_GetScreenOffsetY() + 16;
    }
    else
    {
        const int nHalf = sub_00000001401936F0(pUnit) / 2;
        nX = UNITS_GetClientCoordX(pUnit) + nHalf;
        nY = UNITS_GetClientCoordY(pUnit) + nHalf;
    }

    if (bTownMode)
    {
        nY -= 8;
    }

    nX += sub_00000001401936B0(pUnit);
    nY += sub_00000001401936D0(pUnit);

    int nDrawX = nX - PLAYER_GetScreenOffsetX() - 2;
    int nDrawY = nY - PLAYER_GetScreenOffsetY();
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    if (UNITS_GetUnitType(pUnit) == 2)
    {
#line 2575 "D2Client\\src\\Engine\\Gfx.cpp"
        const D2ObjectsTxt* pObjectsTxt = DATATBLS_GetObjectsTxtRecord(nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
        nDrawX += pObjectsTxt->nXOffset;
        nDrawY += pObjectsTxt->nYOffset;
    }

    if (bPerspective)
    {
        switch (sub_00000001400B9B80())
        {
        case 1:
            nDrawX += -(gnScreenWidth_00000001422A0D68 / 4);
            break;
        case 2:
            nDrawX += gnScreenWidth_00000001422A0D68 / 4;
            break;
        }
    }

    if (!sub_0000000140152390(pUnit, nDrawX, nDrawY, 0, 1))
    {
        if (bTownMode)
        {
            sub_0000000140901E70(nPrevMode);
        }
        return 0;
    }

    int nType = UNITS_GetUnitType(pUnit);
#line 2605 "D2Client\\src\\Engine\\Gfx.cpp"
    int nClass = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    int nMode = UNITS_GetAnimOrSeqMode(pUnit);
#line 2607 "D2Client\\src\\Engine\\Gfx.cpp"
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nMode, __FILE__, __LINE__);

    int nFrame;
    int nFrameCount;
    UNITS_GetShiftedFrameMetrics(pUnit, &nFrame, &nFrameCount);

    const int nAnimMode = nMode;
    D2InventoryStrc* pInventory = CLIENT_GetDisplayInventory(pUnit);
    int nWeaponClassId;
    const int nWeaponClass = COMPOSIT_GetWeaponClassId(pUnit, pInventory, &nWeaponClassId, nAnimMode, 0);
    if (!sub_0000000140152F50(pUnit, nWeaponClass, -1) && !sub_0000000140151780(pUnit, nWeaponClass, -1))
    {
        return 0;
    }

    void* pGfx = sub_00000001401529D0(pUnit, nMode);
    if (!pGfx)
    {
        return 0;
    }

    D2GfxLayerHeaderStrc* pHeader = sub_00000001400A9BB0(pGfx);
    sub_00000001401943D0(pHeader->nFrames, &nFrameCount, &nFrame);
    int nDirection = (unsigned char)UNITS_GetDirection(pUnit);
    int nComponent;
    int nUnused;
    sub_0000000140194960(pUnit, nType, nClass, nMode, &nDirection, &nComponent, &nUnused, pHeader->nArg, 1);
    unsigned char* pOrder = sub_0000000140194740(pGfx, nComponent, nFrame);
    int nVisible = 0;
    if (GFXUTIL_GetComponentsMaxHeight(pUnit, (unsigned char*)pHeader, pOrder, &nVisible, nDirection, nFrame) <= 0)
    {
        if (bTownMode)
        {
            sub_0000000140901E70(nPrevMode);
        }
        return 0;
    }

    for (unsigned int i = 0; i < pHeader->nLayers; i++)
    {
        const int nLayer = pOrder[i];
        if (sub_0000000140194780(pGfx, nLayer))
        {
            D2GfxDataStrc tContext;
            int nOut;
            memset(&tContext, 0, sizeof(tContext));
            if (sub_0000000140194ED0(&tContext, pUnit, 0, nDirection, nFrame, &nOut, nLayer, -1))
            {
                sub_0000000140656540(&tContext, nDrawX + 2, nDrawY);
            }
        }
    }

    if (bTownMode)
    {
        sub_0000000140901E70(nPrevMode);
    }
    return 1;
}
