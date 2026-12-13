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
    char unk0x15[0x2C - 0x15];
    bool b2C;                               // 0x2C
    char unk0x2D[0x1E8 - 0x2D];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char unk0x26C[0x2F0 - 0x26C];
    int nQuest;                             // 0x2F0
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void sub_0000000140365F90(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, uint16_t nNpcId, int nStartIndex);   // 0x0000000140365F90

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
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


static const int gnTextIndices[] = { -1, 0, 1, 2, 3, 4, 5, 6 };

// Quest 21 text: index 5 at the quest's state 4 (unless flagged at 0x2C); once quest 21 is done, only for a player in
// the quest's GUID list. Then index 6 from init step 6 on with state 13, or the step's index after the intro.
// 0x000000014043DC00
void sub_000000014043DC00(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    const int nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    const int bDone = QUESTRECORD_GetQuestState(pQuestFlags, 21, 0);
    const int bState13 = QUESTRECORD_GetQuestState(pQuestFlags, 21, 13);

    int nIndex;
    if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 4))
    {
        if (pQuestData->b2C)
            return;
        nIndex = 5;
    }
    else
    {
        if (bDone && !QUESTS_CheckPlayerGUID(&pQuestData->tPlayerGUIDs, !pQuestArg->pPlayer ? -1 : pQuestArg->pPlayer->dwUnitId))
            return;
        if (pQuestData->nInitNo >= 6)
        {
            if (!bState13)
                return;
            nIndex = 6;
        }
        else
        {
            if (!pQuestData->bNotIntro)
                return;
            nIndex = gnTextIndices[pQuestData->nInitNo];
            if (nIndex == -1 || (unsigned int)nIndex >= 8)
                return;
        }
    }
    sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}
