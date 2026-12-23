#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
}
;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
}
;
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
}
;
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
}
;
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    float fDelay;                     // 0x24
}
;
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
}
;
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
}
;
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
}
;
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
}
;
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
}
;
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
}
;
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
}
;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
}
;
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Record_1401B7560
{
    char unk0x00[0x80];
    int nAuraLenCalc;                       // 0x80
    char unk0x84[0x1C];
    short nState;                     // 0xA0
    short unk0xA2;
    short nAuraEvents[4];                   // 0xA4
    short nAuraEventFuncs[4];               // 0xAC
}
;
struct SkillEventArg_140470C90
{
    char unk0x00[0x24];
    int nField24;                           // 0x24
    int nField28;                           // 0x28
}
;
struct Object_1402019A0;
struct StatList;
struct StatRecord;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
struct Unit_140254A60;
struct Entry_140254A60;
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60
void sub_0000000140255AD0(D2StatListStrc* pList, void(*)(D2UnitStrc*,int,D2StatListStrc*));   // 0x0000000140255AD0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0
struct Unit140255130;
void sub_000000014029D440(Unit140255130* pUnit, int nState);   // 0x000000014029D440
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
struct Game_14046F800;
void RefreshEvents(Game_14046F800* pGame, Object_1402019A0* pUnit, int nArg3, int nArg4);   // 0x0000000140379610
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pStatList);   // 0x00000001403AEE60
void sub_00000001403B6D00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nOwnerGuid, int nUnused5, int nState, D2UnitStrc* pOwner, const short* pEvents, const short* pFunctions, int nUnused10);   // 0x00000001403B6D00
struct Unit;
struct Record;
void sub_0000000140466D20(Unit* pUnit, StatList* pList, Record* pSkillsTxtRecord, int nSkillId, int nSkillLevel);   // 0x0000000140466D20

inline int STATLIST_GetBaseStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, unsigned short nLayer)
{
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline unsigned int UNITS_GetOwnerGUID(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwOwnerGUID : 0xFFFFFFFF;
}

inline int min(int a, int b)
{
    return a < b ? a : b;
}

// Puts a skill's aura state on its user, or renews it one level higher, up to the level the skill is used at.
// 0x0000000140470C90
int sub_0000000140470C90(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, SkillEventArg_140470C90* pEventArg)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    if (!(pSkillsTxt->nState >= 0 && pSkillsTxt->nState < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount))
        return 1;
    const int nExpireFrame = pGame->dwGameFrame + sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->nAuraLenCalc, nSkillId, nSkillLevel);
    D2StatListStrc* pStatList = reinterpret_cast<D2StatListStrc*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(pUnit), pSkillsTxt->nState));
    if (!pStatList)
    {
        pStatList = AllocState(2, nExpireFrame, !pUnit ? 6 : pUnit->dwUnitType, !pUnit ? 0xFFFFFFFF : pUnit->dwUnitId);
        if (!pStatList)
            return 0;
        pStatList->nState = pSkillsTxt->nState;
        sub_0000000140255AD0(pStatList, reinterpret_cast<void(*)(D2UnitStrc*,int,D2StatListStrc*)>(reinterpret_cast<void(*)(unsigned char, D2UnitStrc*, int, D2StatListStrc*)>(SKILLS_RemoveStateAndRefreshPassives)));
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), 169, 0, 0);
        Merge(pUnit, pStatList, 1);
        sub_000000014029D1C0(pUnit, pSkillsTxt->nState, 1);
    }
    if (nExpireFrame > 0)
        pStatList->dwFlags |= 2;
    pStatList->fDelay = static_cast<float>(nExpireFrame);
    Event(pGame, pUnit, 12, nExpireFrame, nullptr, 0, 0, 0);
    sub_000000014029D440(reinterpret_cast<Unit140255130*>(pUnit), pSkillsTxt->nState);
    const int nLevel = min(STATLIST_GetBaseStatValue(pGame->nItemsTxtVersion, pStatList, 169, 0) + 1, nSkillLevel);
    STATLIST_SetStatValue(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), 169, nLevel, 0);
    sub_0000000140466D20(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<StatList*>(pStatList), reinterpret_cast<Record*>(pSkillsTxt), nSkillId, nLevel);
    const int nState = pSkillsTxt->nState;
    // the callee never reads its sixth and eleventh arguments and the image sets neither: what was passed isn't known
    sub_00000001403B6D00(pGame, pUnit, nSkillId, nLevel, UNITS_GetOwnerGUID(pUnit), 0, nState, nullptr, pSkillsTxt->nAuraEvents, pSkillsTxt->nAuraEventFuncs, 0);
    RefreshEvents(reinterpret_cast<Game_14046F800*>(pGame), reinterpret_cast<Object_1402019A0*>(pUnit), pEventArg->nField24, pEventArg->nField28);
    return 1;
}
