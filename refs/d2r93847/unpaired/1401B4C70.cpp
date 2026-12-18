// 0x00000001401B4C70  Source/D2Client/Unit/Missile.cpp
// D2R-only client missile do function 71 (missiles.txt pCltDoFunc), used by flamewave; the client twin of server
// do 38 (0x140455290): 0x1403BE8C0 lays out the record's missile (+0x40, or +0x42 when set) into missile-create
// parameters (each given the record's +0x7C), and every missile created client side takes the wave's direction,
// precise position and 0x140193750 value. Then the wave moves as client do 1 does.
// The inline-storage vector follows the verified AiPetEntryVector (0x1405D83E0).
#include "D2Assert.h"

struct D2UnitStrc;
struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);           // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct D2MissilesTxt
{
    char _unk0x00[0x40];
    short wSubMissile40;                             // +0x40
    short wSubMissile42;                             // +0x42
    char _unk0x44[0x38];
    int n7C;                                         // +0x7C
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    int nLoops;
    unsigned char pad0048[0x20];
    int nCastId;
    unsigned char pad006c[0x2c];
};

struct D2MissileParamVector
{
    D2MissileStrc* pData;                            // +0x00
    unsigned long long nSize;                        // +0x08
    unsigned long long nCapacity : 63;               // +0x10
    unsigned long long bInline : 1;                  // the top bit: inline storage
    D2MissileStrc aInline[16];                       // +0x18

    __forceinline D2MissileParamVector()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 16;
        bInline = 1;
    }

    __forceinline ~D2MissileParamVector()
    {
        if (!bInline)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nId);   // 0x0000000140166040
// iblis: differs this caller zero-extends the data set again (movzx ecx, bpl), so it sees an unsigned char parameter
struct D2DynamicPathStrc;
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2UnitStrc* CUNIT_GetOwnerUnit(D2UnitStrc* pMissile);   // 0x000000014009A7B0
bool sub_00000001403BE8C0(unsigned char nDataSet, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissile, int nSubMissile, D2MissileParamVector* pParams);   // 0x00000001403BE8C0
D2UnitStrc* sub_00000001401B7760(D2MissileStrc* pParams, int nParam);   // 0x00000001401B7760
unsigned char PATH_GetDirection(const struct D2DynamicPathStrc* pPath);   // 0x0000000140341950
// iblis: differs the caller zero-extends the result at its definition (movzx ebx, al), so the return is a byte here
void sub_0000000140341800(D2DynamicPathStrc* pPath, unsigned char nDirection);   // 0x0000000140341800
int UNITS_GetPrecisionX(const D2UnitStrc* pUnit);   // 0x0000000140349D90
int UNITS_GetPrecisionY(const D2UnitStrc* pUnit);   // 0x0000000140349DE0
void sub_0000000140342900(D2DynamicPathStrc* pPath, int nPrecisionX);   // 0x0000000140342900
void sub_0000000140342910(D2DynamicPathStrc* pPath, int nPrecisionY);   // 0x0000000140342910
int sub_0000000140193750(D2UnitStrc* pUnit);   // 0x0000000140193750
// iblis: differs this caller passes the missile in rcx (mov rcx, rsi before the call); the verified definition takes no argument
void sub_0000000140193A80(D2UnitStrc* pUnit, int nParam1, int nParam2, int nParam3);   // 0x0000000140193A80
void MISSILE_StampElapsedFrame(D2UnitStrc* pMissile);   // 0x00000001403BD340
void MISSILE_CltDoCommon(D2UnitStrc* pMissile, float fFrames);   // 0x00000001401B5380

// 0x00000001401B4C70
void sub_00000001401B4C70(D2UnitStrc* pMissile, float fFrames)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pMissile);
#line 7476 "D2Client\\src\\Unit\\Missile.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wSubMissile40 < 0)
    {
        MISSILE_CltDoCommon(pMissile, fFrames);
        return;
    }

    const int nMissile = pMissilesTxtRecord->wSubMissile40;
    const short nNext = pMissilesTxtRecord->wSubMissile42;
    D2UnitStrc* pOwner = CUNIT_GetOwnerUnit(pMissile);
    D2MissileParamVector tParams;
    const int nSubMissile = nNext >= 0 ? nNext : nMissile;
    if (sub_00000001403BE8C0(nDataSet, pMissile, pOwner, nMissile, nSubMissile, &tParams))
    {
        D2MissileStrc* const pEnd = tParams.pData + tParams.nSize;
        for (D2MissileStrc* pParam = tParams.pData; pParam != pEnd; ++pParam)
        {
            pParam->nLoops = pMissilesTxtRecord->n7C;
            D2UnitStrc* pCreated = sub_00000001401B7760(pParam, 0);
            if (pCreated)
            {
                const unsigned char nDirection = PATH_GetDirection(sub_000000014034AE80(pMissile));
                D2DynamicPathStrc* pPath = sub_000000014034AE80(pCreated);
                sub_0000000140341800(pPath, nDirection);
                const int nPrecisionX = UNITS_GetPrecisionX(pMissile);
                pPath = sub_000000014034AE80(pCreated);
                sub_0000000140342900(pPath, nPrecisionX);
                const int nPrecisionY = UNITS_GetPrecisionY(pMissile);
                pPath = sub_000000014034AE80(pCreated);
                sub_0000000140342910(pPath, nPrecisionY);
                sub_0000000140193A80(pCreated, 0, 0, sub_0000000140193750(pMissile));
            }

            MISSILE_StampElapsedFrame(pMissile);
        }
    }

    MISSILE_CltDoCommon(pMissile, fFrames);
}
