#include "D2Assert.h"

struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nSlot;                    // 0x104, the difficulty
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
};
struct D2TextHeaderStrc;
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char _unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    char _unk0x20[0x8];
    D2TextHeaderStrc* pTextControl;         // 0x28
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                    // 0x00
    unsigned short nGUIDCount;              // 0x80
};
struct D2QuestDataStrc
{
    char _unk0x00[0x14];
    unsigned char fState;                   // 0x14
    char _unk0x15[0x1E8 - 0x15];
    D2QuestGUIDStrc players;           // 0x1E8
};
struct Unit;
struct Inventory;

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void* GetPlayerData(Unit*);   // 0x000000014027D6D0
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, unsigned short nNpcId, int nStartIndex);   // 0x0000000140365F90
extern const int gnAct3Quest3NpcIndices[];   // 0x000000014164E340

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}
inline int UNITS_GetClassId(D2UnitStrc* pUnit) { return !pUnit ? -1 : pUnit->dwClassId; }
inline int UNITS_GetUnitId(D2UnitStrc* pUnit) { return !pUnit ? -1 : pUnit->dwUnitId; }
inline int QUESTS_IsGUIDInList(const D2QuestGUIDStrc* pList, int nUnitId)
{
    const long long nCount = pList->nGUIDCount;
    if (nCount > 0)
    {
        long long i = 0;
        const int* pGUID = pList->dwPlayerGUIDs;
        do
        {
            if (*pGUID == nUnitId)
                return 1;
            ++i;
            ++pGUID;
        } while (i < nCount);
    }
    return 0;
}
inline Unit* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int nCode)
{
    const unsigned char nSlotNo = pGame->nSlot;
    Inventory* pInventory = (Inventory*)GetPlayerData((Unit*)pPlayer);
    return ITEMS_FindQuestItemInInventory(pInventory, nCode, nSlotNo);
}

// Quest 19 (the Gidbinn): picks which text the NPC the player talks to starts with. After D2MOO's
// ACT3Q3_Callback00_NpcActivate.
// 0x000000014043AD60
void ACT3Q3_Callback00_NpcActivate(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    const int bRewardGranted = QUESTRECORD_GetQuestState(pQuestFlags, 19, 0);
    const int nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    if (bRewardGranted)
    {
        if (QUESTS_IsGUIDInList(&pQuestData->players, UNITS_GetUnitId(pQuestArg->pPlayer)))
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 4);
        return;
    }
    Unit* pGidbinn = ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, ' 33g');
    if (pGidbinn && QUESTRECORD_GetQuestState(pQuestFlags, 19, 5) && !QUESTRECORD_GetQuestState(pQuestFlags, 19, 8))
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
        return;
    }
    if (QUESTRECORD_GetQuestState(pQuestFlags, 19, 6))
    {
        const int bAsheara = QUESTRECORD_GetQuestState(pQuestFlags, 19, 7);
        const int bOrmus = QUESTRECORD_GetQuestState(pQuestFlags, 19, 8);
        if ((unsigned short)nNpcId == 252 && !bAsheara)
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 252, 5);
        else if ((unsigned short)nNpcId == 255 && !bOrmus)
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 255, 6);
        else if (!bAsheara)
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 5);
        else if (!bOrmus)
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 6);
        return;
    }
    if (QUESTRECORD_GetQuestState(pQuestFlags, 19, 5))
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 4);
        return;
    }
    if (pQuestData->fState < 4 && !pGidbinn)
    {
        const int nIndex = gnAct3Quest3NpcIndices[pQuestData->fState];
        if (nIndex != -1 && (unsigned int)nIndex < 8)
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
    }
}
