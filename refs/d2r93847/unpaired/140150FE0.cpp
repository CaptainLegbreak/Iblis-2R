// 0x0000000140150FE0  D2Client\src\Engine\Gfx.cpp
// Adapted from Iblis-Codex GFX_DrawSimpleUnitShadow (1.14d 0x00471450). D2R reads the unit's type and class through
// the accessors and the objects.txt record with the unit's data set.
struct D2UnitStrc;

struct D2ObjectsTxt
{
    char _unk0x00[0xD8];
    unsigned char nBlocksLight[8];                     // +0xD8
    char _unk0xE0[0x28];
    int nXOffset;                                      // +0x108
    int nYOffset;                                      // +0x10C
    unsigned char bDraw;                               // +0x110
};

struct D2GfxDataStrc
{
    void* pData[12];
};

extern int gnScreenWidth_00000001422A0D68;   // 0x00000001422A0D68

int sub_000000014034FFE0(D2UnitStrc* pUnit);   // 0x000000014034FFE0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
int UNITS_GetAnimOrSeqMode(D2UnitStrc* pUnit);   // 0x00000001403494F0
void D2COMMON_11013_ConvertMode(D2UnitStrc* pUnit, int* pUnitType, int* pClassId, int* pMode, const char* szFile, int nLine);   // 0x000000014033A1F0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int sub_0000000140901D90();   // 0x0000000140901D90
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
int PLAYER_GetScreenOffsetX();   // 0x00000001400B9B20
int UNITS_GetClientCoordX(const D2UnitStrc* pUnit);   // 0x000000014034AF60
int sub_0000000140193710(D2UnitStrc* pUnit);   // 0x0000000140193710
int PLAYER_GetScreenOffsetY();   // 0x00000001400B9B70
int UNITS_GetClientCoordY(const D2UnitStrc* pUnit);   // 0x000000014034AFB0
int sub_0000000140193730(D2UnitStrc* pUnit);   // 0x0000000140193730
int sub_00000001400B9B80();   // 0x00000001400B9B80
int sub_0000000140152390(D2UnitStrc* pUnit, int nX, int nY, int nArg1, int nArg2);   // 0x0000000140152390
int UNITS_GetDirection(const D2UnitStrc* pUnit);   // 0x0000000140349B20
void UNITS_GetShiftedFrameMetrics(D2UnitStrc* ptUnit, int* pFrameNo, int* pFrameCount);   // 0x0000000140349E70
int sub_0000000140194ED0(D2GfxDataStrc* pContext, D2UnitStrc* pUnit, int nArg, int nDirection, int nFrameNo, int* pOut, int nArg2, int nArg3);   // 0x0000000140194ED0
void sub_0000000140656540(D2GfxDataStrc* pContext, int nX, int nY);   // 0x0000000140656540

// 0x0000000140150FE0
int GFX_DrawSimpleUnitShadow(D2UnitStrc* pUnit)
{
    if (sub_000000014034FFE0(pUnit) || STATES_CheckState(pUnit, 0x92))
    {
        return 0;
    }

    int nType = UNITS_GetUnitType(pUnit);
#line 2422 "D2Client\\src\\Engine\\Gfx.cpp"
    int nClass = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    int nMode = UNITS_GetAnimOrSeqMode(pUnit);
#line 2424 "D2Client\\src\\Engine\\Gfx.cpp"
    D2COMMON_11013_ConvertMode(pUnit, &nType, &nClass, &nMode, __FILE__, __LINE__);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const int bPerspective = sub_0000000140901D90();
    int nOffsetX = 0;
    int nOffsetY = 0;
    if (nType == 2)
    {
        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(nDataSet, nClass);
        if (!pObjectsTxtRecord->bDraw || !pObjectsTxtRecord->nBlocksLight[nMode])
        {
            return 0;
        }
        nOffsetX = pObjectsTxtRecord->nXOffset;
        nOffsetY = pObjectsTxtRecord->nYOffset;
    }

    int nX = nOffsetX - PLAYER_GetScreenOffsetX() + UNITS_GetClientCoordX(pUnit) + sub_0000000140193710(pUnit);
    int nY = nOffsetY - PLAYER_GetScreenOffsetY() + UNITS_GetClientCoordY(pUnit) + sub_0000000140193730(pUnit);
    if (bPerspective)
    {
        switch (sub_00000001400B9B80())
        {
        case 1:
            nX += -(gnScreenWidth_00000001422A0D68 / 4);
            break;
        case 2:
            nX += gnScreenWidth_00000001422A0D68 / 4;
            break;
        }
        nY += 16;
    }

    if (!sub_0000000140152390(pUnit, nX, nY, 0, 1))
    {
        return 0;
    }

    const int nDirection = (unsigned char)UNITS_GetDirection(pUnit);
    int nFrameNo;
    int nFrameCount;
    UNITS_GetShiftedFrameMetrics(pUnit, &nFrameNo, &nFrameCount);
    D2GfxDataStrc tContext = {};
    int nOut;
    if (!sub_0000000140194ED0(&tContext, pUnit, 0, nDirection, nFrameNo, &nOut, 1, -1))
    {
        return 0;
    }

    sub_0000000140656540(&tContext, nX + 2, nY);
    return 1;
}
