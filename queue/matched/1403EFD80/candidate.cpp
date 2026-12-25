#include "D2Assert.h"

struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nSlot;              // 0x104
};
struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestFlags[3];         // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
struct D2QuestEventStrc
{
    unsigned char unk0x00;                  // 0x00
    unsigned char unk0x01;                  // 0x01
};
void QUESTS_DeleteItemEx(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, D2QuestEventStrc* pEvent);   // 0x000000014031BC90
// iblis: differs the verified tree names the game struct both Game and D2GameStrc; this unit uses D2GameStrc
void* GetPlayerData(D2UnitStrc*); // 0x140236970
struct Unit;
struct Inventory;
Unit* ITEMS_FindQuestItem(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x00000001402E4180

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

inline D2BitBufferStrc* PLAYER_GetQuestFlags(D2UnitStrc* pUnit, int nSlot)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    D2BitBufferStrc* pQuestFlags = pUnit->pPlayerData->pQuestFlags[nSlot];
    D2_ASSERT(pQuestFlags);
    return pQuestFlags;
}

struct QuestEvent_1403EFD80
{
    unsigned char nSlot;
    unsigned char bRemove;
    QuestEvent_1403EFD80(int nDifficulty_, bool bRemove_) { bRemove = bRemove_; nSlot = (unsigned char)nDifficulty_; }
};
inline void RemoveQuestItem_1403EFD80(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, const QuestEvent_1403EFD80& tEvent)
{
    QUESTS_DeleteItemEx(pGame, pUnit, dwCode, (D2QuestEventStrc*)&tEvent);
}

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    void* _unk0x08;
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
};

struct QuestData_1403EFD80
{
    char unk0x00[0x3C];
    int nCarriers;                          // 0x3C
    bool bPending;                          // 0x40

    void OnPlayer(D2QuestArgStrc* pArgs);
};

// Quest 19 ('g33 ', the Gidbinn): for every difficulty where states 0, 7 or 8 are set the player's copies are
// removed; a player still carrying one at the game's difficulty is counted, and the first one clears the pending flag.
// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x00000001403EFD80
void QuestData_1403EFD80::OnPlayer(D2QuestArgStrc* pArgs_)
{
    ScopeObject tScope;   // non-original: no code, see ScopeObject
    D2QuestArgStrc* pArgs = pArgs_;
    QuestData_1403EFD80* pQuest = this;
    for (int i = 0; i < 3; ++i)
    {
        D2BitBufferStrc* pQuestFlags = PLAYER_GetQuestFlags(pArgs->pPlayer, i);
        if (QUESTRECORD_GetQuestState(pQuestFlags, 19, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 19, 7)
            || QUESTRECORD_GetQuestState(pQuestFlags, 19, 8))
            RemoveQuestItem_1403EFD80(pArgs->pGame, pArgs->pPlayer, ' 33g', QuestEvent_1403EFD80(i, true));
    }

    unsigned char nSlot = pArgs->pGame->nSlot;
    void* pData = GetPlayerData(pArgs->pPlayer);
    if (ITEMS_FindQuestItem((Inventory*)pData, ' 33g', nSlot))
        ++pQuest->nCarriers;
    if (pQuest->bPending && pQuest->nCarriers == 1)
        pQuest->bPending = false;
}
