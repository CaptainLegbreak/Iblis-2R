#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2QuestInfoStrc
{
    char unk0x00[0x24];
    D2SeedStrc tSeed;                       // 0x24
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2TextHeaderStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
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
    uint16_t nGUIDCount;                    // 0x80
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x14 - 0x12];
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x32 - 0x15];
    bool b32;                               // 0x32
    char unk0x33[0x1E8 - 0x33];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char unk0x26C[0x2F0 - 0x26C];
    int nQuest;                             // 0x2F0
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void sub_0000000140365F90(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, uint16_t nNpcId, int nStartIndex);   // 0x0000000140365F90

static const int gnTextIndices[] = { -1, 0, 1, 2, 3, 4 };
static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    return nClassId;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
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

// Quest 12 text. NPC 331 gets text 7, or 8 to 10 at random once 0x32 is set. Others get 4 at state 1, 5 when the
// player is on the quest's list; otherwise, past the intro and unless done, the index for the quest's init step
// (steps 5 and up only with state 13).
// 0x000000014040DCA0
void sub_000000014040DCA0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const uint16_t nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    int nIndex;
    if (nNpcId == 331)
    {
        D2QuestInfoStrc* pQuestControl = pQuestData->pGame->pQuestControl;
        D2_ASSERT(pQuestControl);
        if (pQuestData->b32)
            nIndex = SEED_RollRandomNumber(&pQuestControl->tSeed) % 3 + 8;
        else
            nIndex = 7;
    }
    else
    {
        D2_ASSERT(pQuestFlags);
        if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 1))
        {
            nIndex = 4;
        }
        else
        {
            int nGUID = -1;
            if (pQuestArg->pPlayer)
                nGUID = pQuestArg->pPlayer->id;
            if (QUESTS_CheckPlayerGUID(&pQuestData->tPlayerGUIDs, nGUID))
            {
                nIndex = 5;
            }
            else
            {
                if (!pQuestData->nInitNo || !pQuestData->bNotIntro || QUESTRECORD_GetQuestState(pQuestFlags, 12, 0))
                    return;
                if (pQuestData->nInitNo >= 5 && !QUESTRECORD_GetQuestState(pQuestFlags, 12, 13))
                    return;
                nIndex = gnTextIndices[pQuestData->nInitNo];
                if (nIndex == -1 || (unsigned int)nIndex >= 12)
                    return;
            }
        }
    }
    sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}
