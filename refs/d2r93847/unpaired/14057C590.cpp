// 0x000000014057C590  Source/D2Game/Skills/SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo091_Nest_EvilHutSpawner (1.14d 0x005CBE00). D2R spawns a count of monsters
// (the skill's byte +0x34, asserted non-zero) at the stored spot, each one search ring further out, marks each
// (0x14034E8D0, 0x14034F010), sets the summon overlay, hands it to a demon binder (0x140509590, 0x14051E180) and runs
// the skill's spawn callback (+0x38). It returns whether every spawn succeeded.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
    unsigned char pad0107[0x1D0 - 0x107];
    void* pMonsterRegion1D0;                           // +0x1D0
};

typedef void (*SkillSpawnCallback)(D2GameStrc* pGame, D2UnitStrc* pSummon);

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                       // +0x24
    int nParam2;                                       // +0x28
    int nParam3;                                       // +0x2C
    int nParam4;                                       // +0x30
    unsigned char quantity;                         // +0x34
    char _unk0x35[0x3];
    SkillSpawnCallback pfSpawnCallback;                // +0x38
};

struct D2SkillsTxt
{
    char _unk0x00[0x13C];
    short nPetTeleportOverlay;                                 // +0x13C
};

struct D2DataTables
{
    unsigned char pad0x0000[0x1230];
    unsigned long long nOverlayRecords;         // +0x1230
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
void SUNIT_SetUninterruptable(D2UnitStrc* hUnit, int bSetUninterruptable);   // 0x000000014048E820
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
void COLLISION_ResetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001403636D0
D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags);   // 0x0000000140492CF0
void sub_000000014034E8D0(D2UnitStrc* pUnit, int nValue);   // 0x000000014034E8D0
void sub_000000014034F010(D2UnitStrc* pUnit, int nValue);   // 0x000000014034F010
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nLayer);   // 0x0000000140349020
bool sub_000000014034C260(D2UnitStrc* pUnit);   // 0x000000014034C260
void sub_0000000140509590(void* pRegion, D2UnitStrc* pUnit);   // 0x0000000140509590
void sub_000000014051E180(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pDemon);   // 0x000000014051E180

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x000000014057C590
int SKILLS_SrvDo091_Nest_EvilHutSpawner(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    EVENT_DeleteEvent(pGame, pUnit, 1, 0);
    SUNIT_SetUninterruptable(pUnit, 0);
    const int nX = pSkill->nParam1;
    const int nY = pSkill->nParam2;
    const int nMonsterId = pSkill->nParam3;
    const int nAnimMode = pSkill->nParam4;
    const unsigned int nCount = pSkill->quantity;
#line 810 "D2Game\\src\\Skills\\SkillMonst.cpp"
    D2_ASSERT(nCount);

    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), nX, nY);
    if (!pRoom || !nX || !nY)
    {
        return 0;
    }

    COLLISION_ResetMaskWithPattern(pRoom, nX, nY, 1, 0x100);

    bool bSuccess = true;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        D2UnitStrc* pSummon = SpawnMonster(pGame, pRoom, nX, nY, (short)nMonsterId, nAnimMode, i + 1, 0);
        if (!pSummon)
        {
            bSuccess = false;
            continue;
        }

        sub_000000014034E8D0(pSummon, 1);
        sub_000000014034F010(pSummon, 1);

        if (pSkillsTxtRecord->nPetTeleportOverlay >= 0 && pSkillsTxtRecord->nPetTeleportOverlay < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nOverlayRecords))
        {
            UNITS_SetOverlay(pSummon, pSkillsTxtRecord->nPetTeleportOverlay, 0);
        }

        if (sub_000000014034C260(pUnit))
        {
            sub_0000000140509590(pGame->pMonsterRegion1D0, pSummon);
            sub_000000014051E180(pGame, pUnit, pSummon);
        }

        if (pSkill->pfSpawnCallback)
        {
            pSkill->pfSpawnCallback(pGame, pSummon);
        }
    }

    return bSuccess;
}
