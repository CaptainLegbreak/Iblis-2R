#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct UnitHolder;
struct D2StaticPathStrc;
struct StatRecord;
struct D2TextHeaderStrc;
struct D2ClientStrc;
struct StatList;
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
    unsigned char nSlot;              // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestData[3];         // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
    int dwInteractId;                       // 0x0F8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x70];
    StatList* stats;                        // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0xDD];
    unsigned char tableIndex;               // 0x1BD
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    D2TextHeaderStrc* pTextControl;         // 0x028
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};
struct D2Act3Quest5Strc
{
    char p000[0xC];
    bool bOrbSmashed;                       // 0x00C
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x2];
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                 // 0x310
};

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same object, seen through the types this unit names
Inventory* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int dwCode, unsigned char nSlot);   // 0x00000001402E4180
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, unsigned short nNpcId, int nIndex);   // 0x000000014031AB20

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline D2Act3Quest5Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act3Quest5Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    const unsigned char nSlot = pGame->nSlot;
    Inventory* pInventory = sub_0000000140236970(pPlayer);
    return ITEMS_FindQuestItemInInventory(pInventory, dwCode, nSlot);
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(nQuestId >= 0);
    if (!pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuestId)
            return pQuestData;
    }
    return nullptr;
}

inline bool ACT3Q5_IsOrbNotSmashed(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 19);
    D2Act3Quest5Strc* pQuestDataEx = GetDataEx(pQuestData);
    if (!pQuestData)
        return true;
    return !pQuestDataEx->bOrbSmashed;
}


// ACT3Q2_Callback00_NpcActivate (1.14d, body from Iblis-Codex): picks what Cain says about Khalim's flail.
// 0x00000001403ED1D0
void sub_00000001403ED1D0(D2QuestDataStrc* p_pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2QuestDataStrc* pQuestData = p_pQuestData;
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    const unsigned short nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    if (nNpcId != 245)
        return;
    if (pQuestData->fState >= 1 && !QUESTRECORD_GetQuestState(pQuestFlags, 18, 2))
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 0);
        return;
    }
    int nParts = 0;
    int bCubedFlail = 0;
    int bBaseFlail = 0;
    int bEye = 0;
    int bHeart = 0;
    int bBrain = 0;
    if (ITEMS_FindQuestItem(pQuestData->pGame, pQuestArg->pPlayer, 0x20326671))
    {
        bCubedFlail = 1;
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 18, 7) && ACT3Q5_IsOrbNotSmashed(pQuestData->pGame))
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 5);
            return;
        }
    }
    if (ITEMS_FindQuestItem(pQuestData->pGame, pQuestArg->pPlayer, 0x20316671))
    {
        ++nParts;
        bBaseFlail = 1;
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 18, 5))
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 4);
            return;
        }
    }
    if (ITEMS_FindQuestItem(pQuestData->pGame, pQuestArg->pPlayer, 0x20796571))
    {
        ++nParts;
        bEye = 1;
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 18, 3))
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 1);
            return;
        }
    }
    if (ITEMS_FindQuestItem(pQuestData->pGame, pQuestArg->pPlayer, 0x20726871))
    {
        ++nParts;
        bHeart = 1;
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 18, 6))
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 2);
            return;
        }
    }
    if (ITEMS_FindQuestItem(pQuestData->pGame, pQuestArg->pPlayer, 0x20726271))
    {
        ++nParts;
        bBrain = 1;
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 18, 4))
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 3);
            return;
        }
    }
    if (nParts > 0)
    {
        if (bBaseFlail)
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 10);
            return;
        }
        if (bHeart)
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 8);
            return;
        }
        if (bEye)
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 7);
            return;
        }
        if (bBrain)
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 9);
            return;
        }
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 6);
        return;
    }
    if (bCubedFlail)
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 11);
        return;
    }
    if (QUESTRECORD_GetQuestState(pQuestFlags, 18, 2))
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 245, 6);
}
