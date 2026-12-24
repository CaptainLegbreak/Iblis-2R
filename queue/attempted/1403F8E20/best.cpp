// Source/D2Game/Skills/SkillSor.cpp
// Server skill do function 20 (Iblis-Codex SKILLS_SrvDo020_StaticField): every unit in the aura range loses a
// percentage of its life, down to the difficulty's static field floor. Adapted from Iblis-Codex; D2R takes the
// difficulty from the unit's level settings and lets 0x140432C40 handle the skill first.

#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2AuraCallbackStrc;
struct D2DifficultyLevelsTxt;
struct D2GameStrc;
struct D2MonsterDataStrc;
struct D2RoomPositionStrc;
struct D2SkillsTxt;
struct D2StaticFieldCallbackArgStrc;
struct Style_140377340;
struct D2UnitStrc;
struct D2WarlockDamageContext;
struct D2WarlockDamagePayload;

typedef int (*DamageFinderCallback)(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);

struct D2GameStrc
{
    char unk0x00[0x101];
    unsigned char nField101;                // 0x101
    char unk0x102[0x2];
    unsigned char nSlot;              // 0x104
    char unk0x105[0x1];
    unsigned char nSecond;                 // 0x106
    char unk0x107[0x1];
    int nField108;                          // 0x108
};

struct D2StaticFieldCallbackArgStrc
{
    int nMinDamage;                         // 0x00
    int nDamagePct;                         // 0x04
    int nStaticFieldMin;                    // 0x08
    int nElementalLength;                   // 0x0C
    int nElementalType;                     // 0x10
};

struct D2SkillsTxt
{
    char unk0x00[0x70];
    unsigned int dwAuraFilter;              // 0x70
    char unk0x74[0x10];
    int dwAuraRangeCalc;                    // 0x84
    char unk0x88[0x108];
    int dwCalc[2];                          // 0x190
    char unk0x198[0xEC];
    unsigned char nEType;                   // 0x284
};

struct D2DifficultyLevelsTxt
{
    char unk0x00[0x68];
    int dwStaticFieldMin;                   // 0x68
    char unk0x6C[0x18];
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x10
};

struct D2MonsterDataStrc
{
    char unk0x00[0x70];
    unsigned short nFlags;                  // 0x70
};

struct D2RoomPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char nSecond, int nSkill);   // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char nSecond, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240
int sub_000000014024CAB0(unsigned char nSecond, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024CAB0
struct Game;
struct Object_1401B5340;
struct Skill;
bool sub_0000000140361200(Game* pGame, Object_1401B5340* pUnit, Skill* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140361200
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_00000001403612D0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2RoomPositionStrc tPosition, int nRange, unsigned int dwFilter, int(*pfCallback)(D2AuraCallbackStrc*,D2UnitStrc*), void* pArgs, int nFlags, int nUnused9, int nUnused10);   // 0x00000001403612D0
int sub_00000001403F8800(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);   // 0x00000001403F8800

struct Style_140377340
{
    int nField00;                           // 0x00
    unsigned char nFirst;              // 0x04
    unsigned char nSecond;                 // 0x05
    unsigned char nField06;                 // 0x06
};
struct D2DataTables
{
    char unk0x00[0x1518];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt; // 0x1518
    unsigned long long nDifficultyLevelsTxtRecordCount; // 0x1520
};
struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340

inline D2DifficultyLevelsTxt* DATATBLS_GetDifficultyLevelsTxtRecord(unsigned char nVersion, int nFirst)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTables* pDataTables = g_aDataTables[nVersion].pDataTables;
    nFirst = nFirst > 0 ? nFirst : 0;
    const int nMax = static_cast<int>(pDataTables->nDifficultyLevelsTxtRecordCount) - 1;
    nFirst = nFirst < nMax ? nFirst : nMax;
    return &pDataTables->pDifficultyLevelsTxt[nFirst];
}

inline void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int nTargetFilter, DamageFinderCallback pCallback, D2WarlockDamagePayload* pPayload, int nFlags)
{
    if (!pUnit)
        return;
    D2RoomPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    // the image stores neither of the last two arguments (the callee writes both slots before it reads them); what was
    // passed isn't known, 0 and 1 are what the solved callers of the same helper use
    sub_00000001403612D0(pGame, pUnit, tPosition, nRange, nTargetFilter, reinterpret_cast<int(*)(D2AuraCallbackStrc*,D2UnitStrc*)>(pCallback), reinterpret_cast<void*>(pPayload), nFlags, 0, 0);
}

// 0x00000001403F8E20
int SKILLS_SrvDo020_StaticField(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = reinterpret_cast<D2SkillsTxt*>(sub_0000000140067390(pGame->nSecond, nSkillId));
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const Style_140377340 tSettings = sub_0000000140377340(pGame, pUnit);
    D2DifficultyLevelsTxt* pDifficultyLevelsTxtRecord = DATATBLS_GetDifficultyLevelsTxtRecord(pGame->nSecond, tSettings.nFirst);
    if (!pDifficultyLevelsTxtRecord)
    {
        return 0;
    }

    D2StaticFieldCallbackArgStrc staticField;
    staticField.nMinDamage = sub_000000014028D240(pGame->nSecond, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
    staticField.nDamagePct = sub_000000014028D240(pGame->nSecond, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    staticField.nStaticFieldMin = 0;
    if (tSettings.nSecond != 1)
    {
        staticField.nStaticFieldMin = pDifficultyLevelsTxtRecord->dwStaticFieldMin;
    }

    staticField.nElementalLength = sub_000000014024CAB0(pGame->nSecond, pUnit, nSkillId, nSkillLevel);
    staticField.nElementalType = pSkillsTxtRecord->nEType;

    if (!sub_0000000140361200(reinterpret_cast<Game*>(pGame), reinterpret_cast<Object_1401B5340*>(pUnit), reinterpret_cast<Skill*>(pSkillsTxtRecord), nSkillId, nSkillLevel))
    {
        const int nAuraRange = sub_000000014028D240(pGame->nSecond, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
        SKILLS_IterateAuraTargets(pGame, pUnit, 0, 0, nAuraRange, pSkillsTxtRecord->dwAuraFilter, reinterpret_cast<DamageFinderCallback>(sub_00000001403F8800), reinterpret_cast<D2WarlockDamagePayload*>(&staticField), 0);
    }

    return 1;
}
