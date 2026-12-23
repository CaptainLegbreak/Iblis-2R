#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2SkillIdStrc
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillIdStrc* pSkillsTxt;              // 0x00
    char unk0x08[0x20];
    int nParam2;                          // 0x28
};
struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x17];
    int nSkillId;                           // 0x18
    char unk0x1C[0x1C];
    UnitEvent* next;                        // 0x38
};
struct D2StatListStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwMode;                             // 0x00C
    char unk0x10[0x4C];
    int nCurrentFramePrecise;                         // 0x05C
    int nPreviousFramePrecise;                         // 0x060
    char unk0x64[0x24];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x4];
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    float fExpireFrame;                     // 0x24
};
struct Record_1401B7560
{
    char unk0x00[0x80];
    char unk0x80[0x110];
    int nCalc0x190;                         // 0x190
};
struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D4[0xE8C];
    int nMissilesTxtRecordCount;            // 0x1160
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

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
    char unk0x48[0x14];
    int nFrames;                            // 0x5C
    char unk0x60[0x8];
    int nCastId;                            // 0x68
    char unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char unk0x78[0x20];
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
struct D2MissileStrc;
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x0000000140407790

inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020

struct Linked_14006CB50
{
    char unk0x00[0x108];
    unsigned char nAttackDelay;             // 0x108
};
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750

inline int D2_Max(int a, int b)
{
    return a < b ? b : a;
}

inline bool DATATBLS_IsMissile(D2GameStrc* pGame, int nMissile)
{
    return nMissile >= 0 && nMissile < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMissilesTxtRecordCount;
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount)
        return false;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList || pStatList->dwFlags >= 0)
        return false;
    return (reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xB30)[nState >> 5] & (1u << (nState & 31))) != 0;
}

inline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType)
{
    if (!pUnit)
        return;
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->next;
        if (pEvent->type == nEventType)
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}

inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    return pUnit->pSkills->pUsedSkill;
}

// Lets out one more piece of a skill that goes on while it is used, a stream of missiles towards the target place, and keeps a monster in
// its attack until the skill's end frame.
// 0x0000000140442CE0
int sub_0000000140442CE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nMissileId)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt || !DATATBLS_IsMissile(pGame, nMissileId))
        return 0;
    int nX;
    int nY;
    if (!sub_00000001403B4750(pGame, pUnit, &nX, &nY))
        return 0;
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
        return 0;
    const int nFrames = D2_Max(sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->nCalc0x190, nSkillId, nSkillLevel), 1);
    MissileParams tParams = {};
    tParams.dwFlags = 0x8020;
    tParams.pOwner = pUnit;
    tParams.pOrigin = pUnit;
    tParams.nMissile = nMissileId;
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nTargetX = nX;
    tParams.nTargetY = nY;
    tParams.nFrames = nFrames;
    Create(pGame, reinterpret_cast<D2MissileStrc*>(&tParams));
    if (UNITS_GetUnitType(pUnit) == 1)
    {
        pUnit->nCurrentFramePrecise = 0xB00;
        pUnit->nPreviousFramePrecise = 0xB00;
        if (pGame->dwGameFrame < pSkill->nParam2 && STATES_CheckState(pUnit, 12))
        {
            D2GAME_EVENTS_Delete(pGame, pUnit, 1);
            Event(pGame, pUnit, 0, pGame->dwGameFrame + 2, nullptr, 4, 0, 0);
        }
        else
        {
            int nDelay = 1;
            sub_000000014029D1C0(pUnit, 12, 0);
            D2GAME_EVENTS_Delete(pGame, pUnit, 0);
            Linked_14006CB50* pRecord = sub_000000014006CB50(pGame->nItemsTxtVersion, pUnit->dwClassId);
            if (pRecord)
                nDelay = pRecord->nAttackDelay;
            Event(pGame, pUnit, 1, pGame->dwGameFrame + nDelay, nullptr, 0, 0, 0);
        }
    }
    return 1;
}
