#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2GameStrc;
struct D2TextHeaderStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    D2TextHeaderStrc* pTextControl;         // 0x28
};

struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};

struct D2QuestDataStrc
{
    char unk0x00[0x11];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x14 - 0x12];
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x1E8 - 0x15];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
bool sub_000000014040A150(void* pGame, void* pUnit, uint8_t* pResult);   // 0x000000014040A150
// iblis: differs takes the quest data and the player and writes a byte text index, read here as a byte
void sub_0000000140365F90(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, uint16_t nNpcId, int nStartIndex);   // 0x0000000140365F90

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return !pUnit ? -1 : pUnit->dwClassId;
}

inline int QUESTS_CheckPlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID)
{
    const long long nCount = pGUIDs->nGUIDCount;
    if (nCount)
    {
        long long i = 0;
        const int* pGUID = pGUIDs->dwPlayerGUIDs;
        do
        {
            if (*pGUID == nGUID)
                return 1;
            ++i;
            ++pGUID;
        } while (i < nCount);
    }
    return 0;
}


// Quest 10 text for monster 0xF4: index 4 once state 1 is set; otherwise the index sub_000000014040A150 gives,
// 5 for a player in the quest's GUID list, or, before completion, that index with anything above 9 turned into 6
// when state 3 is set.
// 0x000000014040A9B0
void sub_000000014040A9B0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    const int nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    const int bCompleted = QUESTRECORD_GetQuestState(pQuestFlags, 10, 0);
    if ((uint16_t)nNpcId != 0xF4)
        return;

    int nIndex;
    if (QUESTRECORD_GetQuestState(pQuestFlags, 10, 1))
    {
        sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 4);
        return;
    }
    else
    {
        uint8_t nText;
        if (sub_000000014040A150(pQuestData, pQuestArg->pPlayer, &nText) && nText != 0xFF)
        {
            nIndex = nText;
        }
        else if (QUESTS_CheckPlayerGUID(&pQuestData->tPlayerGUIDs, !pQuestArg->pPlayer ? -1 : pQuestArg->pPlayer->dwUnitId))
        {
            nIndex = 5;
        }
        else
        {
            if (bCompleted)
                return;
            if (nText > 9)
            {
                if (!QUESTRECORD_GetQuestState(pQuestFlags, 10, 3))
                    return;
                nText = 6;
            }
            nIndex = nText;
        }
    }
    sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}
