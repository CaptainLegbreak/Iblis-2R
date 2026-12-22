#include "D2Assert.h"

struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nDifficulty;              // 0x104
};
struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];         // 0x40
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
void sub_0000000140366FF0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, D2QuestEventStrc* pEvent);   // 0x0000000140366FF0
// iblis: differs the verified tree names the game struct both Game and D2GameStrc; this unit uses D2GameStrc
void* GetPlayerData(D2UnitStrc*); // 0x14027D6D0
void* FindItem(void*, int, unsigned char); // 0x14032D450

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

inline D2BitBufferStrc* PLAYER_GetQuestFlags(D2UnitStrc* pUnit, int nDifficulty)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    D2BitBufferStrc* pQuestFlags = pUnit->pPlayerData->pQuestData[nDifficulty];
    D2_ASSERT(pQuestFlags);
    return pQuestFlags;
}

struct QuestEvent_14043B770
{
    unsigned char nDifficulty;
    unsigned char bRemove;
    QuestEvent_14043B770(int nDifficulty_, bool bRemove_) { bRemove = bRemove_; nDifficulty = (unsigned char)nDifficulty_; }
};
inline void RemoveQuestItem_14043B770(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, const QuestEvent_14043B770& tEvent)
{
    sub_0000000140366FF0(pGame, pUnit, dwCode, (D2QuestEventStrc*)&tEvent);
}

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    void* _unk0x08;
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
};

struct QuestData_14043B770
{
    char unk0x00[0x3C];
    int nCarriers;                          // 0x3C
    bool bPending;                          // 0x40

    void OnPlayer(D2QuestArgStrc* pArgs);
};

// Quest 19 ('g33 ', the Gidbinn): for every difficulty where states 0, 7 or 8 are set the player's copies are
// removed; a player still carrying one at the game's difficulty is counted, and the first one clears the pending flag.
// 0x000000014043B770
void QuestData_14043B770::OnPlayer(D2QuestArgStrc* pArgs_)
{
    D2QuestArgStrc* pArgs = pArgs_;
    QuestData_14043B770* pQuest = this;
    for (int i = 0; i < 3; ++i)
    {
        D2BitBufferStrc* pQuestFlags = PLAYER_GetQuestFlags(pArgs->pPlayer, i);
        if (QUESTRECORD_GetQuestState(pQuestFlags, 19, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 19, 7)
            || QUESTRECORD_GetQuestState(pQuestFlags, 19, 8))
            RemoveQuestItem_14043B770(pArgs->pGame, pArgs->pPlayer, ' 33g', QuestEvent_14043B770(i, true));
    }

    unsigned char nDifficulty = pArgs->pGame->nDifficulty;
    void* pData = GetPlayerData(pArgs->pPlayer);
    if (FindItem(pData, ' 33g', nDifficulty))
        ++pQuest->nCarriers;
    if (pQuest->bPending && pQuest->nCarriers == 1)
        pQuest->bPending = false;
}
