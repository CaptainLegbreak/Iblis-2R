// iblis: std:c++17
struct D2ActiveRoomStrc;
struct D2QuestDataStrc;
struct D2GameStrc;

struct D2AiControlStrc
{
    char unk0x00[0x38];
    unsigned short nAiFlags;                  // 0x38
    char unk0x3A[0x60 - 0x3A];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                            // 0x68
    int dwOwnerTypeEx;                                // 0x6C
};

struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned short nAiFlags;                  // 0x1A
    char unk0x1C[0x38 - 0x1C];
    D2AiControlStrc* pAiControl;            // 0x38
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwMode;                             // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x21D8 - 0x107];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};

// The quest's own data.
struct D2Act3Quest4Strc
{
    unsigned char b20;                      // 0x20
    unsigned char b21;                      // 0x21
    unsigned char bDropPending;                      // 0x22
    unsigned char b23;                      // 0x23
    union
    {
        int nBossId;                        // 0x24
        unsigned char b24;
    };
    char unk0x28[0x04];
    unsigned char b2C;                      // 0x2C
    char unk0x2D[0x03];
};

struct D2QuestDataStrc
{
    int id;                           // 0x00
    char unk0x04[0x04];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x01];
    unsigned char bNotIntro;                // 0x11
    char unk0x12[0x20 - 0x12];
    D2Act3Quest4Strc tData;                 // 0x20
    char unk0x30[0x2B0 - 0x30];
    void* p2B0;                           // 0x2B0
    char unk0x2B8[0x310 - 0x2B8];
    D2QuestDataStrc* next;                 // 0x310
};

struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};

struct Record_14006CAE0
{
    char unk0x00[0x3D];
    unsigned char nFlags3D;                 // 0x3D
};

struct Game_1403D33F0;
void sub_00000001403D33F0(Game_1403D33F0* pGame, D2UnitStrc* pUnit);   // 0x00000001403D33F0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char version, int level);   // 0x00000001402593D0
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
void sub_0000000140365E40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuest);   // 0x0000000140365E40
// iblis: differs the first argument is the game here, read from the quest's own pointer
struct D2QuestArgStrc;
void sub_000000014043D770(D2QuestDataStrc* pQuest, D2QuestArgStrc* pArg);   // 0x000000014043D770

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* p = pGame->pQuestControl->pLastQuest; p; p = p->next)
        if (p->id == nQuest)
            return p;
    return nullptr;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit) { int nId = -1; if (pUnit) nId = pUnit->dwClassId; return nId; }
inline int UNITS_GetUnitId(D2UnitStrc* pUnit) { int nId = -1; if (pUnit) nId = pUnit->dwUnitId; return nId; }

// ACT3Q4_UnitIterate_SetGoldenBirdBoss (Iblis-Codex)
inline void ACT3Q4_SetGoldenBirdBoss(D2QuestDataStrc* pQuest, D2UnitStrc* pUnit)
{
    D2Act3Quest4Strc* pQuestDataEx = &pQuest->tData;
    if (!pQuestDataEx->b2C || pQuestDataEx->b21 != 1)
        return;
    D2QuestDataStrc* pOther = QUESTS_GetQuestData(pQuest->pGame, 17);
    if (pOther && pOther->tData.b24)
        return;
    sub_0000000140365E40(pQuest->pGame, pUnit, 18);
    pQuest->p2B0 = &sub_000000014043D770;
    pQuestDataEx->b21 = 0;
    pQuestDataEx->bDropPending = 1;
    pQuestDataEx->nBossId = UNITS_GetUnitId(pUnit);
}

inline void SetAiOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    int dwOwnerGUIDEx = pUnit->dwUnitId;
    if (pUnit->dwUnitType != 1)
        return;
    D2AiControlStrc* pAi = pUnit->pMonsterData ? pUnit->pMonsterData->pAiControl : nullptr;
    pAi->dwOwnerGUIDEx = dwOwnerGUIDEx;
    pAi->nAiFlags &= ~2;
    pAi->nAiFlags |= 1;
    pAi->dwOwnerTypeEx = 1;
    pAi->pGame = pGame;
}

// QUESTS_SetJadeFigurineBoss (Iblis-Codex): in act III, picks the monster as the boss that holds the jade figurine.
// 0x00000001403D4440
void sub_00000001403D4440(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_00000001403D33F0((Game_1403D33F0*)pGame, pUnit);
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->nAiFlags |= 1;
    if (DATATBLS_GetActFromLevel(pGame->nVersion, DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit))) == 2)
    {
        D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 18);
        Record_14006CAE0* pRecord = sub_000000014006CAE0(pGame->nVersion, UNITS_GetClassId(pUnit));
        if (pRecord && pQuest && pQuest->bNotIntro == 1 && !(pUnit && pUnit->dwClassId == 0x197) && !(pRecord->nFlags3D & 0x40))
            ACT3Q4_SetGoldenBirdBoss(pQuest, pUnit);
    }
    SetAiOwner(pGame, pUnit);
}
