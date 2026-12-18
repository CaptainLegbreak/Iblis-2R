// 0x00000001401B4AC0  Source/D2Client/Unit/Missile.cpp
// D2R-only client missile do function 73 (missiles.txt pCltDoFunc), used by flamewaveunveiling; the client twin of
// server do 42 (0x1404550F0): the record's sub-missile (+0x40) is laid out by 0x1403BEDE0 into a vector of
// missile-create parameters, each is created client side (0x1401B7760), and the missile moves as client do 1
// does. Without a usable record, path or sub-missile it runs 0x1401B8500 instead.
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

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nId);   // 0x0000000140166040
// iblis: differs this caller zero-extends the data set again (movzx ecx, bpl), so it sees an unsigned char parameter
struct D2DynamicPathStrc;
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
D2UnitStrc* sub_000000014009A7B0(D2UnitStrc* pMissile);   // 0x000000014009A7B0
bool sub_00000001403BEDE0(unsigned char nDataSet, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissile, int nSubMissile, D2MissileParamVector* pParams);   // 0x00000001403BEDE0
D2UnitStrc* sub_00000001401B7760(D2MissileStrc* pParams, int nParam);   // 0x00000001401B7760
void sub_00000001401B8500(D2UnitStrc* pMissile);   // 0x00000001401B8500
void sub_00000001403BD340(D2UnitStrc* pMissile);   // 0x00000001403BD340
void sub_00000001401B5380(D2UnitStrc* pMissile, float fFrames);   // 0x00000001401B5380

// 0x00000001401B4AC0
void sub_00000001401B4AC0(D2UnitStrc* pMissile, float fFrames)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pMissile);
#line 7425 "D2Client\\src\\Unit\\Missile.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (pMissilesTxtRecord && pMissilesTxtRecord->wSubMissile40 >= 0 && sub_000000014034AE80(pMissile))
    {
        const int nSubMissile = pMissilesTxtRecord->wSubMissile40;
        if (nSubMissile >= 0 && nSubMissile < sub_00000001401B89A0_GetMissilesTxtCount(nDataSet))
        {
            const D2MissilesTxt* pSubMissileTxtRecord = DATATBLS_GetMissilesTxtRecord(nDataSet, nSubMissile);
            if (pSubMissileTxtRecord)
            {
                const int nNextMissile = pSubMissileTxtRecord->wSubMissile40;
                D2UnitStrc* pOwner = sub_000000014009A7B0(pMissile);
                D2MissileParamVector tParams;
                if (sub_00000001403BEDE0(nDataSet, pMissile, pOwner, nSubMissile, nNextMissile, &tParams))
                {
                    D2MissileStrc* const pEnd = tParams.pData + tParams.nSize;
                    for (D2MissileStrc* pParam = tParams.pData; pParam != pEnd; ++pParam)
                    {
                        sub_00000001401B7760(pParam, 0);
                    }
                }

                sub_00000001403BD340(pMissile);
                sub_00000001401B5380(pMissile, fFrames);
                return;
            }
        }
    }

    sub_00000001401B8500(pMissile);
}
