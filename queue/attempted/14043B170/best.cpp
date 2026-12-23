#include "D2Assert.h"

struct D2ActionNode;
struct D2ActionList
{
    D2ActionNode* pFirst;                   // 0x00
    D2ActionNode* pLast;                    // 0x08
    long long nCount;                       // 0x10
};
struct IGameHost
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void* GetContext();
};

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
    unsigned char nDifficulty;              // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
    char p21E0[0x3620];
    unsigned long long nTick;               // 0x5800
    D2ActionNode* pFirstAction;             // 0x5808
    D2ActionNode* pLastAction;              // 0x5810
    long long nActions;                     // 0x5818
    char p5820[0x13C10];
    IGameHost* pHost;                       // 0x19430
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
    unsigned short nNPCNo;                  // 0x028
    char p02A[0x6];
    unsigned short nMessageIndex;           // 0x030
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};
struct D2Act3Quest3Strc
{
    char p000[0x1];
    bool bHratliActivated;                  // 0x001
    char p002[0x5];
    bool bGidbinnBroughtToOrmus;            // 0x007
    char p008[0x14];
    int nGidbinnsInGame;                    // 0x01C
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x1];
    unsigned char nLastState;               // 0x013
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
    D2QuestDataStrc* pNext;                 // 0x310
};
using UnitCallback = int (*)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2QuestEventStrc
{
    unsigned char nValue;                   // 0x00
    bool bSet;                              // 0x01
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
void sub_0000000140367870(D2QuestDataStrc* pQuestData, int nState, void* pArg, UnitCallback pfnCallback, char nIterate);   // 0x0000000140367870
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x0000000140378CE0
void sub_0000000140366FF0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, D2QuestEventStrc* pEvent);   // 0x0000000140366FF0
void sub_000000014037E200(D2GameStrc* pGame, unsigned short nPartyId, UnitCallback pfnCallback, void* pArg);   // 0x000000014037E200
unsigned short sub_000000014037E960(void* pParty, D2UnitStrc* pPlayer);   // 0x000000014037E960
Inventory* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
D2UnitStrc* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x000000014032D450
struct QuestAction
{
    int nUnitId;                            // 0x00
    D2GameStrc* pGame;                      // 0x08
    int nValue;                             // 0x10
};
struct D2ActionNode
{
    D2ActionNode* pNext;                    // 0x00
    D2ActionNode* pPrev;                    // 0x08
    void* pContext;                         // 0x10
    const void* pTable;                     // 0x18
    QuestAction tAction;                    // 0x20
    char p38[8];
};
struct IAllocator_415AEB00;
struct AllocatorVtbl_415AEB00
{
    void* pfn00;                            // 0x00
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_415AEB00* pVtbl;          // 0x00
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
void sub_0000000140312DB0(D2GameStrc* pGame);   // 0x0000000140312DB0
int sub_000000014043B090(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014043B090
int sub_000000014043AFF0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014043AFF0
int sub_000000014043A9B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014043A9B0
extern const void* g_0000000141733DF0;   // 0x0000000141733DF0
void D2GAME_NPC_AssignMercenary(D2GameStrc* pGame, D2UnitStrc* pPlayer, short nVendorId);   // 0x00000001403C3450

// 0x000000014165ABB0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline D2Act3Quest3Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act3Quest3Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

__forceinline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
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

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

__forceinline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pList, int nPlayerGUID)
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
    const unsigned char nDifficulty = pGame->nDifficulty;
    Inventory* pInventory = sub_000000014027D6D0(pPlayer);
    return ITEMS_FindQuestItemInInventory(pInventory, dwCode, nDifficulty);
}

inline void QUESTS_DeleteItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    D2QuestEventStrc tEvent;
    tEvent.bSet = false;
    sub_0000000140366FF0(pGame, pPlayer, dwCode, &tEvent);
}

inline unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer)
{
    if (pPlayer && pPlayer->pUnkD8 && pPlayer->dwUnitType == 0)
        return sub_000000014037E960(pPlayer->pUnkD8, pPlayer);
    return 0xFFFF;
}

inline void GAME_UpdateTick(D2GameStrc* pGame)
{
    sub_0000000140312DB0(pGame);
    pGame->nTick = GetTickCount64();
}

inline void GAME_QueueAction(D2ActionList* pList, void* pContext, const QuestAction& tAction, const void* pTable)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    D2ActionNode* pNode = static_cast<D2ActionNode*>(pfnAllocate(pAllocator, sizeof(D2ActionNode), 16));
    pNode->pContext = pContext;
    pNode->tAction = tAction;
    pNode->pTable = pTable;
    pNode->pNext = pList->pFirst;
    pNode->pPrev = reinterpret_cast<D2ActionNode*>(pList);
    pList->pFirst = pNode;
    pNode->pNext->pPrev = pNode;
    ++pList->nCount;
}

// ACT3Q3_Callback11_ScrollMessage (1.14d, body from Iblis-Codex).
// 0x000000014043B170
void sub_000000014043B170(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act3Quest3Strc* pQuestDataEx = GetDataEx(pQuestData);
    const unsigned short nNpcNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 19, 0) == 1)
        return;
    if (nNpcNo == 255)
    {
        if (nMessageIndex == 587)
        {
            if (ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20333367) && QUESTRECORD_GetQuestState(pQuestFlags, 19, 5) && !QUESTRECORD_GetQuestState(pQuestFlags, 19, 8))
            {
                pQuestDataEx->bGidbinnBroughtToOrmus = true;
                QUESTS_DeleteItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20333367);
                --pQuestDataEx->nGidbinnsInGame;
                QUESTRECORD_SetQuestState(pQuestFlags, 19, 6);
                const unsigned short nPartyId = SUNIT_GetPartyId(pQuestArg->pPlayer);
                if (nPartyId != 0xFFFF)
                    sub_000000014037E200(pQuestData->pGame, nPartyId, sub_000000014043B090, nullptr);
                SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014043AFF0);
            }
            if (pQuestData->bNotIntro)
                QUESTS_SetGlobalState(pQuestArg->pGame, 19, 13);
            pQuestData->nStatusFlags = 0;
            sub_0000000140367870(pQuestData, 13, nullptr, sub_000000014043A9B0, 0);
            if (!pQuestData->bNotIntro || pQuestData->fState == 5)
                return;
            QUESTS_StateDebug(pQuestData, 5);
            pQuestData->pfSeqFilter(pQuestData);
        }
        else if (nMessageIndex == 593 && QUESTRECORD_GetQuestState(pQuestFlags, 19, 6) && !QUESTRECORD_GetQuestState(pQuestFlags, 19, 8))
        {
            QUESTS_DeleteItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20333367);
            QUESTRECORD_SetQuestState(pQuestFlags, 19, 8);
            int nItemLevel = 21;
            switch (pQuestArg->pGame->nDifficulty)
            {
            case 1:
                nItemLevel = 35;
                break;
            case 2:
                nItemLevel = 75;
                break;
            }
            if (QUESTRECORD_GetQuestState(pQuestFlags, 19, 7))
            {
                QUESTRECORD_SetQuestState(pQuestFlags, 19, 13);
                QUESTRECORD_SetQuestState(pQuestFlags, 19, 0);
                QUESTS_AddPlayerGUID(&pQuestData->tPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer));
            }
            void* pContext = pQuestArg->pGame->pHost->GetContext();
            GAME_UpdateTick(pQuestArg->pGame);
            QuestAction tAction;
            tAction.pGame = pQuestArg->pGame;
            tAction.nUnitId = UNITS_GetUnitId(pQuestArg->pPlayer);
            tAction.nValue = nItemLevel;
            GAME_QueueAction(reinterpret_cast<D2ActionList*>(&pQuestArg->pGame->pFirstAction), pContext, tAction, &g_0000000141733DF0);
        }
    }
    else if (nNpcNo == 253)
    {
        if (nMessageIndex == 571)
        {
            QUESTS_StateDebug(pQuestData, 2);
            pQuestDataEx->bHratliActivated = true;
        }
    }
    else if (nNpcNo == 252)
    {
        if (nMessageIndex != 589 || QUESTRECORD_GetQuestState(pQuestFlags, 19, 7))
            return;
        QUESTS_DeleteItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20333367);
        QUESTRECORD_SetQuestState(pQuestFlags, 19, 7);
        D2GAME_NPC_AssignMercenary(pQuestData->pGame, pQuestArg->pPlayer, 252);
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 19, 8))
            return;
        QUESTRECORD_SetQuestState(pQuestFlags, 19, 13);
        QUESTRECORD_SetQuestState(pQuestFlags, 19, 0);
        QUESTS_AddPlayerGUID(&pQuestData->tPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer));
    }
}
