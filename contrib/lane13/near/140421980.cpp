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
    char unk0x26C[0x2F0 - 0x26C];
    int nQuest;                             // 0x2F0
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void sub_0000000140365F90(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, uint16_t nNpcId, int nStartIndex);   // 0x0000000140365F90

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

__forceinline int Bit_QUESTRECORD_GetQuestState(unsigned char* p, const long long& n) { return p[n >> 3] & gnQuestStateMasks[(int)n & 7]; }
__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState) { int nBase = nQuest * 16; return Bit_QUESTRECORD_GetQuestState(pQuestFlags->pBuffer, (long long)nBase + nState) != 0; }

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
        }
        while (i < nCount);
    }
    return 0;
}

static const int gnTextIndices[] = { -1, 0, 1, 2, 3, 4 };

// NPC text for the quest: index 3 once the player has state 1, index 4 for a player on the quest's GUID list, and
// otherwise, without state 0, the index for the quest's init step (-1, 0, 1, 2, 3, 4).
// 0x0000000140421980
void sub_0000000140421980(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    unsigned int nNpcId;
    unsigned int nGUID;
    nGUID = nNpcId = -1;
    if (pQuestArg->pTarget)
        nNpcId = pQuestArg->pTarget->dwClassId;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuestData->nQuest;
    D2_ASSERT(pQuestFlags);
    const int bState0 = QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0);

    int nIndex;
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1))
    {
        nIndex = 3;
    }
    else
    {
        if (pQuestArg->pPlayer)
            nGUID = pQuestArg->pPlayer->dwUnitId;
        if (QUESTS_CheckPlayerGUID(&pQuestData->tPlayerGUIDs, nGUID))
        {
            sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 4);
            return;
        }
        if (!pQuestData->nInitNo || bState0 || pQuestData->nInitNo >= 4)
            return;
        nIndex = gnTextIndices[pQuestData->nInitNo];
        if (nIndex == -1 || (unsigned int)nIndex >= 6)
            return;
    }
    sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}
