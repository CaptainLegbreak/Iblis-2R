// 0x00000001401B6C00  Source/D2Client/Unit/Missile.cpp
// D2R-only client missile do function 67 (missiles.txt pCltDoFunc), used by miasmaboltcloudmaker; the client twin
// of server do 37 (0x140454D30): on the frames the record names (+0x7C/+0x80/+0x84) it creates the matching
// client sub-missile (+0x40/+0x42/+0x44, when positive) at the missile's position (0x1401B8430), then moves as
// client do 1 does. Without a record it runs 0x1401B8500.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

struct D2MissilesTxt
{
    char _unk0x00[0x40];
    short wCltSubMissile[3];                         // +0x40
    char _unk0x46[0x36];
    int nCltSubMissileFrame[3];                      // +0x7C
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nId);   // 0x0000000140166040
// iblis: differs this caller zero-extends the data set again (movzx ecx, bl), so it sees an unsigned char parameter
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
D2UnitStrc* sub_000000014009A7B0(D2UnitStrc* pMissile);   // 0x000000014009A7B0
void sub_00000001401B8430(D2UnitStrc* pOwner, int nMissile, int nX, int nY, int nSkillId, int nSkillLevel, int nCastId, int nParam1, int nParam2);   // 0x00000001401B8430
void sub_00000001401B8500(D2UnitStrc* pMissile);   // 0x00000001401B8500
void sub_00000001403BD340(D2UnitStrc* pMissile);   // 0x00000001403BD340
void sub_00000001401B5380(D2UnitStrc* pMissile, float fFrames);   // 0x00000001401B5380

// d2match: context CreateSubMissile
// One of the record's three timed sub-missiles; the original repeats this block for each
static __forceinline void CreateSubMissile(D2UnitStrc* pMissile, const D2MissilesTxt* pMissilesTxtRecord, int i)
{
    if (pMissilesTxtRecord->wCltSubMissile[i] > 0 && MISSILE_GetFramesElapsed(pMissile) == pMissilesTxtRecord->nCltSubMissileFrame[i])
    {
        const int nCastId = GetUnitCastId(pMissile);
        const int nSkillLevel = sub_00000001403BB470(pMissile);
        const int nSkillId = sub_00000001403BC450(pMissile);
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pMissile);
        int nY;
        switch (static_cast<int>(pMissile->dwUnitType))
        {
        case 2:
        case 4:
        case 5:
            nY = pMissile->pStaticPath->nY;
            break;
        default:
            nY = pMissile->pDynamicPath ? PATH_GetYPosition(pMissile->pDynamicPath) : 0;
            break;
        }

        int nX;
        switch (pMissile->dwUnitType)
        {
        case 2:
        case 4:
        case 5:
            nX = pMissile->pStaticPath->nX;
            break;
        default:
            nX = pMissile->pDynamicPath ? PATH_GetXPosition(pMissile->pDynamicPath) : 0;
            break;
        }

        const int nSubMissile = pMissilesTxtRecord->wCltSubMissile[i];
        D2UnitStrc* pOwner = sub_000000014009A7B0(pMissile);
        sub_00000001401B8430(pOwner, nSubMissile, nX, nY, nSkillId, nSkillLevel, nCastId, 0, 0);
    }
}

// 0x00000001401B6C00
void sub_00000001401B6C00(D2UnitStrc* pMissile, float fFrames)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pMissile);
#line 859 "D2Client\\src\\Unit\\Missile.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        sub_00000001401B8500(pMissile);
        return;
    }

    CreateSubMissile(pMissile, pMissilesTxtRecord, 0);
    CreateSubMissile(pMissile, pMissilesTxtRecord, 1);
    CreateSubMissile(pMissile, pMissilesTxtRecord, 2);
    sub_00000001403BD340(pMissile);
    sub_00000001401B5380(pMissile, fFrames);
}
