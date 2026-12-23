#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x120];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x4];
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x84];
    unsigned char nFlag1B4;                 // 0x1B4
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1160];
    int nMissilesTxtRecordCount;            // 0x1160
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

struct Record_1401B7560
{
    char unk0x00[0x68];
    short wSrvMissile[3];                   // 0x68
};

struct MissileParams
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
    char unk0x48[0x20];
    int nCastId;                            // 0x68
    char unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char unk0x78[0x20];
};
struct D2MissileStrc;

Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
struct Unit_1402CAF80;
int sub_00000001402CAF80(Unit_1402CAF80* pUnit, int nX, int nY);   // 0x00000001402CAF80
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
int sub_00000001403B65F0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissileId);   // 0x00000001403B65F0
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x0000000140407790

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline void SUNIT_SetFlagEx(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->dwFlagEx |= nFlag;
}

inline D2UnitStrc* D2GAME_CreateMissile(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nMissileId, int nX, int nY)
{
    if (!pUnit)
        return nullptr;
    if (!nX && !nY)
    {
        sub_00000001403B4750(pGame, pUnit, &nX, &nY);
        if (!nX && !nY)
            return nullptr;
    }
    const int nTargetX = nX;
    const int nTargetY = nY;
    if (static_cast<unsigned int>(sub_00000001402CAF80(reinterpret_cast<Unit_1402CAF80*>(pUnit), nTargetX, nTargetY)) > 100)
        return nullptr;
    MissileParams tParams = {};
    tParams.dwFlags = 1;
    tParams.pOwner = pUnit;
    tParams.nX = nTargetX;
    tParams.nY = nTargetY;
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nCastId = nCastId;
    tParams.nMissile = nMissileId;
    return Create(pGame, reinterpret_cast<D2MissileStrc*>(&tParams));
}

// 0x0000000140445E10
int sub_0000000140445E10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    const int nMissileId = pSkillsTxt->wSrvMissile[0];
    if (nMissileId < 0 || nMissileId >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMissilesTxtRecordCount)
        return 0;
    SUNIT_SetFlagEx(pUnit, 0x40);
    if (!sub_00000001403B65F0(pGame, pUnit, nMissileId))
        return 0;
    if (!pUnit)
        return 0;
    const int nCastId = pUnit->dwOwnerGUID;
    D2UnitStrc* pMissile = D2GAME_CreateMissile(pGame, pUnit, nSkillId, nSkillLevel, nCastId, nMissileId, 0, 0);
    if (!pMissile)
        return 0;
    if (nMissileId == 0x222)
        pMissile->nFlag1B4 = 1;
    return 1;
}
