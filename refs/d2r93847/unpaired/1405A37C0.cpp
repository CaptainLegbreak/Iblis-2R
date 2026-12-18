// 0x00000001405A37C0  Source/D2Game/Quests/a2q2.cpp
// Based on Iblis-Codex ACT2Q2_Callback09_PlayerDroppedWithQuestItem (Source/D2Game/QUESTS/a2q2.cpp): a player left with
// a staff part, the cube or the amulet; when the Horadric Staff can no longer be made, Duriel's quest is told the staff
// is missing (status 8 in a game of type 3, else 9). In D2R each quest's extra data sits inside its quest object at +0x20.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x101];
    unsigned char nGameType;                         // +0x101
};

struct D2QuestArgStrc
{
    char _unk0x00[0x10];
    D2UnitStrc* pTarget;                             // +0x10
};

struct D2Act2Quest2Strc
{
    char _unk0x00[0x18];
    int nBaseStaffs;                                 // +0x18
    int nCubedStaffs;                                // +0x1C
    int nHoradricCubes;                              // +0x20
    int nAmulets;                                    // +0x24
    unsigned char bHoradricScrollDropped;            // +0x28
    unsigned char bCubeDropped;                      // +0x29
    char _unk0x2A[0x1];
    unsigned char bStaffMissingDetected;             // +0x2B
};

struct D2Act2Quest3Strc
{
    char _unk0x00[0x4];
    unsigned char bAltarDestroyed;                   // +0x04
};

struct D2Act2Quest6Strc
{
    char _unk0x00[0xE];
    unsigned char bStaffItemsRemoved;                // +0x0E
    char _unk0x0F[0x1];
    unsigned char bHoradricStaffIsMissing;           // +0x10
    char _unk0x11[0x3];
    int nQuestStatus;                                // +0x14
};

struct D2QuestDataStrc
{
    char _unk0x00[0x8];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0xE];
    union
    {
        D2Act2Quest2Strc tQuestDataEx;               // +0x20
        D2Act2Quest3Strc tAct2Quest3;                // +0x20
        D2Act2Quest6Strc tAct2Quest6;                // +0x20
    };
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
unsigned int ITEMS_GetBaseCode(D2UnitStrc* hItem);   // 0x000000014036EF50

// 0x00000001405A37C0
void ACT2Q2_Callback09_PlayerDroppedWithQuestItem(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act2Quest2Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    switch (ITEMS_GetBaseCode(pQuestArg->pTarget))
    {
    case ' xob':
        --pQuestDataEx->nHoradricCubes;
        break;
    case ' tsh':
        --pQuestDataEx->nCubedStaffs;
        break;
    case ' piv':
        --pQuestDataEx->nAmulets;
        break;
    case ' fsm':
        --pQuestDataEx->nBaseStaffs;
        break;
    default:
        break;
    }

    if (pQuestDataEx->bStaffMissingDetected || pQuestDataEx->nCubedStaffs)
    {
        return;
    }

    if (!pQuestDataEx->bCubeDropped || pQuestDataEx->nHoradricCubes)
    {
        D2QuestDataStrc* pQuestData10;
        if (pQuestDataEx->nAmulets
            || (pQuestData10 = QUESTS_GetQuestData(pQuestData->pGame, 10)) == nullptr
            || !pQuestData10->tAct2Quest3.bAltarDestroyed)
        {
            if (!pQuestDataEx->bHoradricScrollDropped || pQuestDataEx->nBaseStaffs)
            {
                return;
            }
        }
    }

    D2QuestDataStrc* pQuestData13 = QUESTS_GetQuestData(pQuestData->pGame, 13);
    if (pQuestData13 && pQuestData13->bNotIntro)
    {
        D2Act2Quest6Strc* pQuestDataEx13 = &pQuestData13->tAct2Quest6;
        if (pQuestDataEx13->bStaffItemsRemoved != 1)
        {
            const int nQuestStatus = pQuestData13->pGame->nGameType == 3 ? 8 : 9;
            pQuestDataEx13->bHoradricStaffIsMissing = 1;
            pQuestDataEx13->nQuestStatus = nQuestStatus;
        }
    }
    pQuestDataEx->bStaffMissingDetected = 1;
}
