// 0x00000001404550F0  Source/D2Game/Missiles/MissMode.cpp
// D2R-only server missile do function 42 (missiles.txt pSrvDoFunc), used by flamewaveunveiling: the record's
// sub-missile (+0x3A) is laid out by 0x1403BEDE0 into a vector of missile-create parameters (16 inline, the
// D2MissileStrc of 0x140522CD0), each is created, and the missile then moves as 0x140463100 does.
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

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x3A];
    short wSubMissile3A;                             // +0x3A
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
    unsigned char pad0044[0x24];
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

D2UnitStrc* sub_0000000140490300_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
struct D2DynamicPathStrc;
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
bool sub_00000001403BEDE0(unsigned char nDataSet, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissile, int nSubMissile, D2MissileParamVector* pParams);   // 0x00000001403BEDE0
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*); // 0x00000001405371A0
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x00000001404550F0
int sub_00000001404550F0(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    D2UnitStrc* pOwner = sub_0000000140490300_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return 2;
    }

#line 6764 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wSubMissile3A < 0)
    {
        return 2;
    }

    D2DynamicPathStrc* pPath = sub_000000014034AE80(pMissile);
#line 6771 "D2Game\\src\\Missiles\\MissMode.cpp"
    D2_ASSERT(pPath);
    if (!pPath)
    {
        return 2;
    }

    const int nSubMissile = pMissilesTxtRecord->wSubMissile3A;
    if (nSubMissile < 0 || nSubMissile >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
    {
        return 2;
    }

    const D2MissilesTxt* pSubMissileTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, nSubMissile);
    if (!pSubMissileTxtRecord)
    {
        return 2;
    }

    const int nNextMissile = pSubMissileTxtRecord->wSubMissile3A;
    D2MissileParamVector tParams;
    if (sub_00000001403BEDE0(pGame->nDataSet, pMissile, pOwner, nSubMissile, nNextMissile, &tParams))
    {
        D2MissileStrc* const pEnd = tParams.pData + tParams.nSize;
        for (D2MissileStrc* pParam = tParams.pData; pParam != pEnd; ++pParam)
        {
            sub_00000001405371A0(pGame, pParam);
        }
    }

    return sub_0000000140463100(pGame, pMissile);
}
