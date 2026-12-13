#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2QuestInfoStrc
{
    char unk0x00[0x0C];
    int bPickedSet;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    unsigned short nMessage;                // 0x28
    char unk0x2A[0x30 - 0x2A];
    unsigned short nOption;                 // 0x30
};

struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};

struct D2QuestDataStrc
{
    char unk0x00[0x20];
    D2QuestGUIDStrc tGUIDs;                 // 0x20
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// QUESTS_SetGlobalState: sets a state in the game's shared quest record.
inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(pQuestControl->bPickedSet);
    D2_ASSERT(pQuestControl->pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestControl->pQuestFlags, nQuest, nState);
}

// QUESTS_AddPlayerGUID: adds a GUID to a list of at most 32, once.
inline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID)
{
    const int nCount = pGUIDs->nGUIDCount;
    if (nCount >= 32)
        return;
    int i = 0;
    if (nCount)
    {
        const int* pGUID = pGUIDs->dwPlayerGUIDs;
        do
        {
            if (*pGUID == nGUID)
                return;
        }
        while (++pGUID, ++i < nCount);
    }
    pGUIDs->dwPlayerGUIDs[nCount] = nGUID;
    ++pGUIDs->nGUIDCount;
}

// Quest 8 callback 11: on 201/253 sets the player's state 0 and state 13 in the game's shared record; on 244/125
// adds the player to the quest's GUID list.
// 0x0000000140408900
void sub_0000000140408900(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nOption = pQuestArg->nOption;
    const unsigned short nMessage = pQuestArg->nMessage;
    if (nMessage == 201)
    {
        if (nOption != 253)
            return;
        D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
        D2_ASSERT(pQuestFlags);
        QUESTRECORD_SetQuestState(pQuestFlags, 8, 0);
        QUESTS_SetGlobalState(pQuestArg->pGame, 8, 13);
    }
    else if (nMessage == 244 && nOption == 125)
    {
        QUESTS_AddPlayerGUID(&pQuestData->tGUIDs, !pQuestArg->pPlayer ? -1 : pQuestArg->pPlayer->dwUnitId);
    }
}
