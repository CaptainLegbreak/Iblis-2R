#include "D2Assert.h"

struct D2LevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char p000[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char p000[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p00C[0xA6];
    unsigned short nSoundId;                // 0x0B2
    char p0B4[0x4];
    D2UnitStrc* pSoundSync;                 // 0x0B8
    char p0C0[0x64];
    unsigned int dwFlagEx;                  // 0x124
};
struct D2Act1Quest5Strc
{
    char p000[0x34];
    unsigned int dwPlayerGUIDs[12];         // 0x34
    unsigned short nPlayers;                // 0x64
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x1C];
    D2Act1Quest5Strc tState;                // 0x020
    char p088[0x288];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char p0000[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer); // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x0000000140237CA0
void sub_0000000140262540(D2UnitStrc* pUnit); // 0x0000000140262540

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
static const int gnQuestStateClearMasks[8] = { ~1, ~2, ~4, ~8, ~16, ~32, ~64, ~128 };

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const int nBit = nQuest * 16 + nState;
    pBuffer[nBit >> 3] |= gnQuestStateMasks[nBit & 7];
}

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const int nBit = nQuest * 16 + nState;
    pBuffer[nBit >> 3] &= gnQuestStateClearMasks[nBit & 7];
}

inline int DUNGEON_GetLevelIdFromRoom(const D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline unsigned int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
    {
        if (pQuest->id == nQuest)
            return pQuest;
    }
    return nullptr;
}

__forceinline void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pSync)
{
    D2_ASSERT(pUnit);
    pUnit->nSoundId = nSoundId;
    pUnit->pSoundSync = pSync;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

inline void ACT1Q5_AddPlayer(D2Act1Quest5Strc* pState, unsigned int dwPlayerGUID)
{
    if (pState->nPlayers < 12)
    {
        pState->dwPlayerGUIDs[pState->nPlayers] = dwPlayerGUID;
        ++pState->nPlayers;
    }
}

// Finishes quest 5 for a player who is in level 25, and marks it as done by others for one who is elsewhere.
// 0x00000001403D1050
int ACT1Q5_UnitIterate_UpdateQuestState(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame, pUnit);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 5, 0) == 1)
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (pRoom)
    {
        if (DUNGEON_GetLevelIdFromRoom(pRoom) == 25)
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 5, 13);
            QUESTRECORD_SetQuestState(pQuestFlags, 5, 0);
            QUESTRECORD_ClearQuestState(pQuestFlags, 5, 1);
            SUNIT_AttachSound(pUnit, 44, pUnit);
            D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 5);
            if (pQuest)
                ACT1Q5_AddPlayer(&pQuest->tState, UNITS_GetUnitId(pUnit));
        }
        else
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 5, 14);
        }
    }
    return 0;
}
