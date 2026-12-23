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
    D2QuestGUIDStrc players;           // 0x1E8
    char unk0x26C[0x2F0 - 0x26C];
    int nQuest;                             // 0x2F0
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, uint16_t nNpcId, int nStartIndex);   // 0x0000000140365F90

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* p) { unsigned int n = -1; if (p) n = p->dwClassId; return n; }

inline unsigned int UNITS_GetUnitId(D2UnitStrc* p) { unsigned int nId = -1; if (p) nId = p->dwUnitId; return nId; }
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

// Quest text for the NPC: index 3 once the player has quest 11's state 1, nothing once they have its state 14, index
// 4 for a player on the quest's GUID list, and otherwise, with the quest past its intro, its init step's index unless
// the player already has the quest's state 0.
// 0x000000014040C5A0
void sub_000000014040C5A0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    static const int gnTextIndices[] = { -1, 0, 1, 2 };

    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const int nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    D2_ASSERT(pQuestFlags);

    int nIndex;
    if (QUESTRECORD_GetQuestState(pQuestFlags, 11, 1))
    {
        nIndex = 3;
    }
    else
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 11, 14))
            return;
        if (QUESTS_CheckPlayerGUID(&pQuestData->players, UNITS_GetUnitId(pQuestArg->pPlayer)))
        {
            nIndex = 4;
        }
        else
        {
            if (!pQuestData->nInitNo || !pQuestData->bNotIntro)
                return;
            if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0))
                return;
            if (pQuestData->nInitNo >= 4)
                return;
            nIndex = gnTextIndices[pQuestData->nInitNo];
            if (nIndex == -1 || (unsigned int)nIndex >= 6)
                return;
        }
    }
    QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}
