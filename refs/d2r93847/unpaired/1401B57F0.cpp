// 0x00000001401B57F0  Source/D2Client/Unit/Missile.cpp
// Adapted from Iblis-Codex's MISSILE_CltDoOnScreen (1.14d, Source/D2Client/Unit/Missile.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc;

struct D2MissilesTxt
{
    char _unk0x00[0x1B4];
    unsigned char nUnk1B4;                           // +0x1B4
};

extern int gnAutomapWidth;    // 0x00000001422A0D70
extern int gnAutomapHeight;   // 0x00000001422A0D74

int UNITS_GetAnimationLimitFlag(const D2UnitStrc* pUnit);   // 0x000000014034F500
void CUNIT_MarkUnitDead(D2UnitStrc* pUnit);   // 0x000000014009B5E0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void PATH_SetVelocity(D2DynamicPathStrc* pPath, int nVelocity, const char* szFile, int nLine);   // 0x0000000140342AE0
// iblis: differs the call passes the source file and line in r8 and r9d
int UNITS_GetClientCoordX(const D2UnitStrc* pUnit);   // 0x000000014034AF60
int UNITS_GetClientCoordY(const D2UnitStrc* pUnit);   // 0x000000014034AFB0
int PLAYER_GetScreenOffsetX();   // 0x00000001400B9B20
int PLAYER_GetScreenOffsetY();   // 0x00000001400B9B70
void sub_00000001403BD450(D2UnitStrc* pMissile, int nFrames);   // 0x00000001403BD450
void MISSILE_CltDoCommon(D2UnitStrc* pMissile, float fArg);   // 0x00000001401B5380
int sub_000000014034F8D0(D2UnitStrc* pUnit);   // 0x000000014034F8D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nId);   // 0x0000000140166040
// iblis: differs the caller loads the record id into edx before zero-extending the data set (as 0x1403BB260)
D2UnitStrc* sub_000000014009A7B0(D2UnitStrc* pMissile);   // 0x000000014009A7B0
bool sub_00000001401B8E60(D2UnitStrc* pMissile, int nArg2, int nArg3);   // 0x00000001401B8E60
void sub_00000001401B9060(D2UnitStrc* pMissile);   // 0x00000001401B9060

// 0x00000001401B57F0
void MISSILE_CltDoOnScreen(D2UnitStrc* pMissile, float fArg)
{
    if (UNITS_GetAnimationLimitFlag(pMissile))
    {
        CUNIT_MarkUnitDead(pMissile);
#line 138 "D2Client\\src\\Unit\\Missile.cpp"
        PATH_SetVelocity(sub_000000014034AE80(pMissile), 0, __FILE__, __LINE__);
    }

    const int nX = UNITS_GetClientCoordX(pMissile) - PLAYER_GetScreenOffsetX();
    if (nX >= 0 && nX <= gnAutomapWidth)
    {
        const int nY = UNITS_GetClientCoordY(pMissile) - PLAYER_GetScreenOffsetY();
        if (nY >= 0 && nY <= gnAutomapHeight + 0x40)
        {
            sub_00000001403BD450(pMissile, 0x80);
            MISSILE_CltDoCommon(pMissile, fArg);
            return;
        }
    }

    if (!sub_000000014034F8D0(pMissile))
    {
        return;
    }

#line 8324 "D2Client\\src\\Unit\\Missile.cpp"
    const int nMissileId = UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__);
    const unsigned char nDataSet = UNITS_GetDataSet(pMissile);
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(nDataSet, nMissileId);
    sub_000000014009A7B0(pMissile);
    if (pMissile && pMissilesTxtRecord)
    {
        if (!pMissilesTxtRecord->nUnk1B4 || sub_00000001401B8E60(pMissile, 0, 0))
        {
            sub_00000001401B9060(pMissile);
        }
    }
}
