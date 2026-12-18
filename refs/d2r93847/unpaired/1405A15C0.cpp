// 0x00000001405A15C0  Source/D2Game/Quests/a2q4.cpp
// Based on Iblis-Codex ACT2Q4_OpenPalace (Source/D2Game/QUESTS/a2q4.cpp): opens the palace (and the harem blocker,
// which D2R leaves its collision path in place for) and updates every player's quest state.
struct D2GameStrc;
struct D2UnitStrc;

struct D2QuestDataStrc
{
    char _unk0x00[0x8];
    D2GameStrc* pGame;                               // +0x08
};

struct D2Act2Quest4Strc
{
    char _unk0x00[0x12];
    unsigned char bPalaceOpen;                       // +0x12
    char _unk0x13[0x2];
    unsigned char bHaremBlockerInitialized;          // +0x15
    char _unk0x16[0x26];
    int nHaremBlockerGUID;                           // +0x3C
    char _unk0x40[0x4];
    unsigned short nHaremBlockerObjectMode;          // +0x44
    char _unk0x46[0x4];
    unsigned char bIsHaremBlockerNeutral;            // +0x4A
};

typedef int (*SUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, SUNITITERATE pfIterate);   // 0x0000000140490DE0
int sub_00000001405A4CF0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A4CF0
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0

// 0x00000001405A15C0
void ACT2Q4_OpenPalace(D2QuestDataStrc* pQuestData, D2Act2Quest4Strc* pQuestDataEx)
{
    pQuestDataEx->bPalaceOpen = 1;
    if (pQuestDataEx->nHaremBlockerObjectMode == 0)
    {
        pQuestDataEx->bIsHaremBlockerNeutral = 1;
    }
    pQuestDataEx->nHaremBlockerObjectMode = 2;

    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405A4CF0);

    if (pQuestDataEx->bHaremBlockerInitialized != 1)
    {
        return;
    }

    D2UnitStrc* pHaremBlocker = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nHaremBlockerGUID);
    if (!pHaremBlocker)
    {
        return;
    }

    UNITS_ChangeAnimMode(pHaremBlocker, 2);
}
