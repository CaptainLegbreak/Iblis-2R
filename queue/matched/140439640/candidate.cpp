#include "D2Assert.h"

struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ClientStrc;
struct Inventory;

struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};

struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestFlags[3];        // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    union
    {
        D2TextHeaderStrc* pTextControl;     // 0x028
        unsigned short nNPCNo;              // 0x028
    };
    unsigned short nMessageIndex;           // 0x030
};

struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};

struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x1];
    unsigned char nState;                   // 0x013
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc players;                // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                  // 0x310
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the same objects under the type names this unit uses
Inventory* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x000000014032D450

// 0x000000014165ABB0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    const unsigned char nDifficulty = pGame->nSlot;
    Inventory* pInventory = sub_000000014027D6D0(pPlayer);
    return ITEMS_FindQuestItemInInventory(pInventory, dwCode, nDifficulty);
}

int sub_000000014026E470(D2UnitStrc* pUnit);   // 0x000000014026E470
void sub_00000001404395B0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg, unsigned char nState);   // 0x00000001404395B0
// iblis: differs the same objects under the type names this unit uses

// ACT3Q2_Callback04_ItemPickedUp (1.14d, body from Iblis-Codex): tells the player which of Khalim's relics to look for next.
// 0x0000000140439640
void ACT3Q2_Callback04_ItemPickedUp(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 15, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 18, 0))
        return;

    const unsigned int dwItemCode = sub_000000014026E470(pQuestArg->pTarget);
    const int bCustom1 = QUESTRECORD_GetQuestState(pQuestFlags, 18, 5);
    const int bCustom3 = QUESTRECORD_GetQuestState(pQuestFlags, 18, 7);

    bool bEyeAvailable = false;
    bool bHeartAvailable = false;
    bool bBrainAvailable = false;
    bool bBaseFlailAvailable = false;
    if (ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20316671))
        bBaseFlailAvailable = true;
    ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20326671);
    if (ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20796571))
        bEyeAvailable = true;
    if (ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20726271))
        bBrainAvailable = true;
    if (ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20726871))
        bHeartAvailable = true;

    if (dwItemCode == 0x20326671)
    {
        if (pQuestData->nState)
            pQuestData->nState = 7;
        if (QUESTRECORD_GetQuestState(pQuestFlags, 15, 0))
            return;
        if (!bCustom3)
        {
            sub_00000001404395B0(pQuestData, pQuestArg, 5);
            return;
        }
        sub_00000001404395B0(pQuestData, pQuestArg, 6);
    }
    else if (dwItemCode == 0x20316671)
    {
        if (!bEyeAvailable)
            sub_00000001404395B0(pQuestData, pQuestArg, 1);
        else if (!bBrainAvailable)
            sub_00000001404395B0(pQuestData, pQuestArg, 2);
        else if (!bHeartAvailable)
            sub_00000001404395B0(pQuestData, pQuestArg, 4);
        else if (bCustom1)
            sub_00000001404395B0(pQuestData, pQuestArg, 7);
        else
            sub_00000001404395B0(pQuestData, pQuestArg, 5);
    }
    else if (dwItemCode == 0x20796571)
    {
        if (!bBrainAvailable)
            sub_00000001404395B0(pQuestData, pQuestArg, 2);
        else if (!bBaseFlailAvailable)
            sub_00000001404395B0(pQuestData, pQuestArg, 3);
        else if (!bHeartAvailable)
            sub_00000001404395B0(pQuestData, pQuestArg, 4);
        else
            sub_00000001404395B0(pQuestData, pQuestArg, 7);
    }
    else if (dwItemCode == 0x20726871)
    {
        if (!bBrainAvailable)
            sub_00000001404395B0(pQuestData, pQuestArg, 2);
        else if (!bBaseFlailAvailable)
            sub_00000001404395B0(pQuestData, pQuestArg, 3);
        else if (!bEyeAvailable)
            sub_00000001404395B0(pQuestData, pQuestArg, 1);
        else
            sub_00000001404395B0(pQuestData, pQuestArg, 7);
    }
    else if (dwItemCode == 0x20726271)
    {
        if (!bHeartAvailable)
            sub_00000001404395B0(pQuestData, pQuestArg, 4);
        else if (!bBaseFlailAvailable)
            sub_00000001404395B0(pQuestData, pQuestArg, 3);
        else if (!bEyeAvailable)
            sub_00000001404395B0(pQuestData, pQuestArg, 1);
        else
            sub_00000001404395B0(pQuestData, pQuestArg, 7);
    }
}
