#include "D2Assert.h"
#include <cstring>

struct Room_140076480;

struct D2UnitStrc
{
    char _unk0x00[0x124];
    unsigned int dwFlags;                   // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1401B7560
{
    char _unk0x00[0x140];
    short wCltMissileA;                     // 0x140
    short wCltMissileB;                     // 0x142
    short wCltMissileC;                     // 0x144
    char _unk0x146[0x160 - 0x146];
    short wTgtSound;                        // 0x160
};

struct Record_14006CAE0;

struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char _unk0x48[0x20];                    // 0x48
    int nCastId;                            // 0x68
    char _unk0x6C[0x04];                    // 0x6C
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char _unk0x78[0x20];                    // 0x78
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1160];
    int nMissilesTxtRecordCount;            // 0x1160
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
D2UnitStrc* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140122C10(D2UnitStrc* pMissile, int nMissile, int nOuterStep, int nInnerStep, int nLoops);   // 0x0000000140122C10
// iblis: differs the same object, seen through the types this unit names
Room_140076480* sub_0000000140076480(D2UnitStrc* pUnit);   // 0x0000000140076480
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    return pUnit->nDataSet;
}

// Creates the client missiles of a skill at a point: the first, a third beside it, and a second as its effect.
// After Iblis-Codex's SKILLSMON_CreateSkillMissiles.
// 0x00000001401FD300
int SKILLSMON_CreateSkillMissiles(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nX, int nY, int nMonsterId)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(nDataSet, nSkillId);
    if (!pSkillsTxt)
    {
        return 0;
    }

    const int nMissile = pSkillsTxt->wCltMissileA;
    if (nMissile < 0 || nMissile >= DATATBLS_GetDataTables(nDataSet)->nMissilesTxtRecordCount)
    {
        return 0;
    }
    if (!sub_000000014006CAE0(nDataSet, nMonsterId))
    {
        return 0;
    }
    if (!nX || !nY)
    {
        return 0;
    }

    if (pUnit)
    {
        pUnit->dwFlags |= 0x40;
    }

    D2MissileStrc tRequest;
    memset(&tRequest, 0, sizeof(tRequest));
    tRequest.dwFlags = 0x2001;
    tRequest.pOwner = pUnit;
    tRequest.nX = nX;
    tRequest.nY = nY;
    tRequest.nSkill = nSkillId;
    tRequest.nSkillLevel = nSkillLevel;
    tRequest.nMissile = nMissile;
    D2UnitStrc* pMissile = sub_00000001401316E0(&tRequest, 0);

    const int nMissileC = pSkillsTxt->wCltMissileC;
    if (nMissileC > 0 && nMissileC < DATATBLS_GetDataTables(nDataSet)->nMissilesTxtRecordCount)
    {
        tRequest.nSkillLevel = 2;
        tRequest.nMissile = nMissileC;
        sub_00000001401316E0(&tRequest, 0);
    }

    if (pMissile)
    {
        const int nMissileB = pSkillsTxt->wCltMissileB;
        if (nMissileB > 0 && nMissileB < DATATBLS_GetDataTables(nDataSet)->nMissilesTxtRecordCount)
        {
            sub_0000000140122C10(pMissile, nMissileB, 0, 2, 0);
        }
        if (!sub_0000000140076480(pUnit) && pSkillsTxt->wTgtSound > 0)
        {
            sub_000000014010F530(pSkillsTxt->wTgtSound, pMissile, nullptr, nullptr, false);
        }
    }
    return 1;
}
