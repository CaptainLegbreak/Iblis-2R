#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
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
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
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
    unsigned short nNPCNo;                  // 0x028
    char p02A[0x6];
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
    char p012[0x2];
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nQuestFilter;                             // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x5];
    bool bBossKilled;             // 0x022
    bool timerStarted;               // 0x023
    char p024[0x10];
    D2QuestGUIDStrc tRewardGUIDs;           // 0x034
    char p0B8[0x4];
    int nLevelId;                  // 0x0BC
    char p0C0[0x1];
    bool bStartingPlayerHasMalus;           // 0x0C1
    char p0C2[0x126];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                 // 0x310
};
using UnitCallback = int (*)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2QuestEventStrc
{
    unsigned char nValue;                   // 0x00
    bool bSet;                              // 0x01
};

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same object, seen through the types this unit names
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;             // 0x08
    char unk0x10[0x4];
    unsigned char nState;                   // 0x14
};
// Inlined here: it had its own body in build 95032.
__forceinline void QUESTS_SetState_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
void sub_0000000140320230(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140320230
void sub_00000001403130A0(D2ClientStrc* pClient, void* pUnused, unsigned char nType, unsigned int nId, D2BitBufferStrc* pQuestFlags);   // 0x00000001403130A0
// iblis: differs the same object, seen through the types this unit names
void QUESTS_DeleteItemEx(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, D2QuestEventStrc* pEvent);   // 0x000000014031BC90
// iblis: differs the same object, seen through the types this unit names
void IterateParty(D2GameStrc* pGame, unsigned short nPartyId, int (*pfnCallback)(D2GameStrc*, D2UnitStrc*), void* pArg);   // 0x0000000140332B40
unsigned short sub_00000001403330E0(void* pParty, D2UnitStrc* pPlayer);   // 0x00000001403330E0
Inventory* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* ITEMS_FindQuestItem(Inventory* pInventory, unsigned int dwCode, unsigned char nSlot);   // 0x00000001402E4180
void sub_00000001403CA290(D2GameStrc* arg1, D2UnitStrc* arg2, void* arg3);   // 0x00000001403CA290

// 0x0000000141578EC0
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

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    QUESTRECORD_SetQuestState(pGame->pQuestControl->pQuestFlags, nQuest, nState);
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

inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

inline void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame, pPlayer);
    sub_00000001403130A0(UNITS_GetClient(pPlayer), nullptr, 6, 0, pQuestFlags);
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    unsigned int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}

inline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pList, int nPlayerGUID)
{
    if (pList->nGUIDCount >= 32)
        return;
    for (int i = 0; i < pList->nGUIDCount; ++i)
    {
        if (pList->dwPlayerGUIDs[i] == nPlayerGUID)
            return;
    }
    pList->dwPlayerGUIDs[pList->nGUIDCount] = nPlayerGUID;
    ++pList->nGUIDCount;
}

inline D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    const unsigned char nSlot = pGame->nSlot;
    Inventory* pInventory = sub_0000000140236970(pPlayer);
    return ITEMS_FindQuestItem(pInventory, dwCode, nSlot);
}

inline void QUESTS_DeleteItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    D2QuestEventStrc tEvent;
    tEvent.bSet = false;
    QUESTS_DeleteItemEx(pGame, pPlayer, dwCode, &tEvent);
}

inline unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer)
{
    if (pPlayer && pPlayer->pUnkD8 && pPlayer->dwUnitType == 0)
        return sub_00000001403330E0(pPlayer->pUnkD8, pPlayer);
    return 0xFFFF;
}

struct D2Act1Quest3Strc
{
    char p00[0x2];
    bool bBossKilled;             // 0x02
    bool timerStarted;               // 0x03
    char p04[0x10];
    D2QuestGUIDStrc tRewardGUIDs;           // 0x14
    char p98[0x4];
    int nLevelId;                  // 0x9C
    char pA0[0x1];
    bool bStartingPlayerHasMalus;           // 0xA1
};

inline D2Act1Quest3Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act1Quest3Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

// ACT1Q3_Callback11_ScrollMessage (1.14d 0x00591490, body from Iblis-Codex): what a player has just heard from Charsi. Her last message takes the
// Malus and opens the reward for the party, her first one starts the quest.
// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x00000001403CA330
void sub_00000001403CA330(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    ScopeObject tScope;   // non-original: no code, see ScopeObject
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2UnitStrc* pItem = ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, ' mdh');
    D2Act1Quest3Strc* pQuestDataEx = GetDataEx(pQuestData);
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    if (nNPCNo != 154)
        return;
    if (nMessageIndex == 163)
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 3, 0))
            return;
        QUESTS_AddPlayerGUID(&pQuestDataEx->tRewardGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer));
        if (pItem)
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 3, 13);
            QUESTRECORD_SetQuestState(pQuestFlags, 3, 1);
            QUESTS_UpdatePlayerFlags(pQuestData->pGame, pQuestArg->pPlayer);
            QUESTS_DeleteItem(pQuestArg->pGame, pQuestArg->pPlayer, ' mdh');
            --pQuestDataEx->nLevelId;
            const unsigned short nPartyId = SUNIT_GetPartyId(pQuestArg->pPlayer);
            if (nPartyId != 0xFFFF)
                IterateParty(pQuestArg->pGame, nPartyId, reinterpret_cast<int (*)(D2GameStrc*, D2UnitStrc*)>(sub_00000001403CA290), nullptr);
            if (pQuestData->bNotIntro)
            {
                if (pQuestData->fState == 4)
                {
                    QUESTS_SetState_Inline(pQuestData, 5);
                    pQuestDataEx->timerStarted = true;
                    QUESTS_SetGlobalState(pQuestData->pGame, 3, 13);
                    pQuestData->pfSeqFilter(pQuestData);
                }
                else if (pQuestDataEx->bStartingPlayerHasMalus)
                {
                    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pQuestData->pGame, pQuestData->nQuestFilter);
                    if (pQuest)
                        pQuest->pfSeqFilter(pQuest);
                }
            }
        }
        sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
    else if (nMessageIndex == 146)
    {
        QUESTS_SetState_Inline(pQuestData, 2);
        pQuestDataEx->bBossKilled = true;
        sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
}
