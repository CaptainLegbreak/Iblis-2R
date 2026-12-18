// Adapted from Iblis-Codex ACT5Q3_SpawnDrehyaIcedMonsterOutsideTown (1.14d) and D2MOO's a5q3.cpp (MIT).
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2MapAIStrc
{
    int nPathNodes;                                  // +0x00
    void* pPosition;                                 // +0x08
};

struct D2QuestDataStrc
{
    char _unk0x000[0xAC];
    int nTimerInvocations;                           // +0xAC
    unsigned char bDrehyaIcedMonsterSpawned;         // +0xB0
    char _unk0x0B1[0x7];
    int nDrehyaIcedMonsterGUID;                      // +0xB8
    char _unk0x0BC[0x54];
    int nDrehyaOutsideTownX;                         // +0x110
    int nDrehyaOutsideTownY;                         // +0x114
    char _unk0x118[0x4];
    int nFrozenAnyaObjectGUID;                       // +0x11C
    unsigned char bTimerActive;                      // +0x120
    char _unk0x121[0x7];
    D2MapAIStrc* pDrehyaMapAI;                       // +0x128
    char _unk0x130[0x8];
    unsigned char bDrehyaMapAIChanged;               // +0x138
};

void sub_00000001402EF4D0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001402EF4D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit);   // 0x000000014038EFE0
void sub_00000001403DBB40(D2MapAIStrc** ppPresetMapAI, D2MapAIStrc** ppMapAI);   // 0x00000001403DBB40
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2MapAIStrc** AIGENERAL_GetMapAiFromUnit(D2UnitStrc* pUnit);   // 0x00000001404A5AF0
D2UnitStrc* sub_0000000140518A60(D2GameStrc* pGame, int nX, int nY, D2ActiveRoomStrc* pRoom, int bQuestFlags, short nMonsterId);   // 0x0000000140518A60
void sub_000000014054AB60(D2QuestDataStrc* pQuestData);   // 0x000000014054AB60

// 0x000000014054ABB0
bool ACT5Q3_SpawnDrehyaIcedMonsterOutsideTown(D2GameStrc* pGame, D2QuestDataStrc* pQuestData)
{
    if (pQuestData->bDrehyaIcedMonsterSpawned)
    {
        return false;
    }

    D2UnitStrc* pFrozenDrehya = SUNIT_GetServerUnit(pGame, 2, pQuestData->nFrozenAnyaObjectGUID);
    if (!pQuestData->nTimerInvocations)
    {
        if (pFrozenDrehya)
        {
            UNITS_ChangeAnimMode(pFrozenDrehya, 2);
        }

        pQuestData->nTimerInvocations = 1;
    }
    else if (pQuestData->nTimerInvocations == 1)
    {
        pQuestData->nTimerInvocations = 2;
        if (pFrozenDrehya)
        {
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pFrozenDrehya);
            D2UnitStrc* pDrehya = sub_0000000140518A60(pGame, pQuestData->nDrehyaOutsideTownX, pQuestData->nDrehyaOutsideTownY, pRoom, 1, 527);
            if (pDrehya)
            {
                const int nUnitGUID = UNITS_GetUnitId(pFrozenDrehya, "D2Game\\src\\Quests\\a5q3.cpp", 1835);
                const int nUnitType = UNITS_GetUnitType(pFrozenDrehya);
                D2ActiveRoomStrc* pFrozenRoom = UNITS_GetRoom(pFrozenDrehya);
                sub_00000001402EF4D0(pFrozenRoom, nUnitType, nUnitGUID);
                UNITROOM_RemoveUnitFromRoom(pFrozenDrehya);

                D2MapAIStrc** ppMapAi = AIGENERAL_GetMapAiFromUnit(pDrehya);
                if (pQuestData->pDrehyaMapAI && pQuestData->pDrehyaMapAI->pPosition && !pQuestData->bDrehyaMapAIChanged)
                {
                    sub_00000001403DBB40(&pQuestData->pDrehyaMapAI, ppMapAi);
                    pQuestData->bDrehyaMapAIChanged = 1;
                }

                pQuestData->nDrehyaIcedMonsterGUID = UNITS_GetUnitId(pDrehya, "D2Game\\src\\Quests\\a5q3.cpp", 1844);
                pQuestData->bDrehyaIcedMonsterSpawned = 1;
                sub_000000014054AB60(pQuestData);
                pQuestData->bTimerActive = 0;
                return true;
            }
        }
    }

    return false;
}
