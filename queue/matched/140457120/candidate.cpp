#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

struct D2ActiveRoomStrc;
struct Record_1401B7560
{
    char unk0x00[0x70];
    unsigned int dwAuraFilter;              // 0x70
    char unk0x74[0x10];
    int auraRange;                    // 0x84
    char unk0x88[0x1A];
    short nAuraState;                       // 0xA2
    char unk0xA4[0xEC];
    int nCalc0x190;                         // 0x190
};
struct D2DamageStrc
{
    unsigned int dwHitFlags;                // 0x000
    unsigned short wResultFlags;            // 0x004
    char unk0x006[0x12];
    int nTickCount;                    // 0x018
    int unk0x01C;
    int dwFireDamage;                        // 0x020
    int nBurnDamage;                        // 0x024
    int unk0x028;
    int dwLtngDamage;                   // 0x02C
    int nMagicDamage;                       // 0x030
    int dwColdDamage;                        // 0x034
    int dwPoisDamage;                      // 0x038
    char unk0x03C[0xF8];
    int nAmount;                       // 0x134
};
struct SharedDamageArgs
{
    D2UnitStrc* pAttacker;                  // 0x00
    D2DamageStrc* pDamage;                  // 0x08
    int nState;                             // 0x10
    int nCastId;                            // 0x14
    float fShare;                           // 0x18
};
struct D2AuraPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct D2AuraCallbackStrc;
typedef int (*AuraCallback)(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);
struct Object_1402019A0;
struct StatList;
struct StatRecord;
struct Unit_140254A60;
struct Entry_140254A60;
struct List;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60
unsigned short sub_0000000140456D30(unsigned char nVersion, StatList* pStatList, int nFrame, int nCastId);   // 0x0000000140456D30
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x0000000140253270
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
struct Game;
struct Skill;
bool sub_00000001403ACF10(Game* pGame, Object_1402019A0* pUnit, Skill* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x00000001403ACF10
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AuraPositionStrc tPosition, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags, const char* pUnused9, int nUnused10);   // 0x00000001403ACFE0
int sub_0000000140456E60(D2AuraCallbackStrc const* pAuraCallback, D2UnitStrc* pTarget);   // 0x0000000140456E60

inline int STATLIST_GetBaseStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline bool SUNITDMG_HasDamage(const D2DamageStrc* pDamage)
{
    return pDamage->nAmount > 0 || pDamage->nTickCount > 0 || pDamage->dwFireDamage > 0 || pDamage->nBurnDamage > 0 || pDamage->dwLtngDamage > 0
        || pDamage->nMagicDamage > 0 || pDamage->dwColdDamage > 0 || pDamage->dwPoisDamage > 0;
}

inline void SKILLS_FindTargetsAtPosition(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags)
{
    if (!pUnit)
        return;
    D2AuraPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    // the callee never reads its last two arguments and the image stores neither: what was passed isn't known
    SKILLS_IterateAuraTargets(pGame, pUnit, tPosition, nRange, dwFilter, pfCallback, pArgs, nFlags, nullptr, 0);
}

// Shares a hit on a unit that carries the skill's state with the others around it, for the one who cast the state. A state whose
// caster is gone comes off.
// 0x0000000140457120
int sub_0000000140457120(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pAttacker, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
    if (!pAttacker || !pDamage)
        return 0;
    if ((pDamage->wResultFlags & 0x21) != 1 || !SUNITDMG_HasDamage(pDamage))
        return 1;
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    const short nState = pSkillsTxt->nAuraState;
    if (nState < 0 || nState >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
        return 0;
    D2StatListStrc* pStatList = reinterpret_cast<D2StatListStrc*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(pUnit), nState));
    if (!pStatList)
        return 0;
    const int nCastId = pAttacker->dwOwnerGUID;
    if (!sub_0000000140456D30(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), pGame->dwGameFrame, nCastId))
        return 0;
    const int nCasterType = STATLIST_GetBaseStatValue(pGame->nItemsTxtVersion, pStatList, 353, 0);
    const int nCasterId = STATLIST_GetBaseStatValue(pGame->nItemsTxtVersion, pStatList, 354, 0);
    D2UnitStrc* pCaster = sub_00000001403772D0(pGame, nCasterType, nCasterId);
    if (!pCaster)
    {
        sub_0000000140252850(UNITS_GetItemsTxtVersion(pUnit), pStatList);
        if (pStatList->dwFlags >= 0)
            STATLIST_FreeStatList(pGame->nItemsTxtVersion, reinterpret_cast<List*>(pStatList));
        return 0;
    }
    const int nRange = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pCaster), pSkillsTxt->auraRange, nSkillId, nSkillLevel);
    SharedDamageArgs tArgs;
    tArgs.pAttacker = pAttacker;
    tArgs.pDamage = pDamage;
    tArgs.nState = pSkillsTxt->nAuraState;
    tArgs.nCastId = nCastId;
    tArgs.fShare = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pCaster), pSkillsTxt->nCalc0x190, nSkillId, nSkillLevel) / 100.0f;
    if (!sub_00000001403ACF10(reinterpret_cast<Game*>(pGame), reinterpret_cast<Object_1402019A0*>(pAttacker), reinterpret_cast<Skill*>(pSkillsTxt), nSkillId, nSkillLevel))
    {
        const unsigned int dwFilter = pSkillsTxt->dwAuraFilter;
        SKILLS_FindTargetsAtPosition(pGame, pCaster, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit), nRange, dwFilter, reinterpret_cast<int(*)(D2AuraCallbackStrc*, D2UnitStrc*)>(sub_0000000140456E60), &tArgs, 0);
    }
    return 1;
}
