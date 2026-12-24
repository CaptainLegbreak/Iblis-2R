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
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
    char p018[0xC];
    D2SeedStrc tSeed;                       // 0x024
};
struct D2GameStrc
{
    char p000[0x101];
    unsigned char nGameType;                // 0x101
    char p102[0x2];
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
struct D2Act5Quest3Strc
{
    char p000[0x84];
    int nDrehyaState;                       // 0x084
    char p088[0x24];
    bool bMalahIntroActivated;              // 0x0AC
    bool bChangeToSpecialObjectModeOutsideTown;// 0x0AD
    char p0AE[0x2A];
    int nDefrostPotionsInGame;              // 0x0D8
    char p0DC[0x7];
    bool bDrehyaIcedRemoved;                // 0x0E3
    char p0E4[0x1D];
    bool bMalahActivated;                   // 0x101
    bool bRewarded;                         // 0x102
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

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x000000014031BB80
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x000000014032D5F0
void sub_0000000140320230(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140320230
void sub_00000001403130A0(D2ClientStrc* pClient, void* pUnused, unsigned char nType, unsigned int nId, D2BitBufferStrc* pQuestFlags);   // 0x00000001403130A0
Inventory* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
D2UnitStrc* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x00000001402E4180
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
void sub_00000001402C9DD0(D2GameStrc* pGame);   // 0x00000001402C9DD0
int sub_000000014033D9C0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014033D9C0
int sub_000000014033D940(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014033D940
int sub_000000014033DBC0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014033DBC0
#pragma pack(push, 1)
struct Packet5D
{
    unsigned char nHeader;                  // 0x00
    unsigned char nQuestId;                 // 0x01
    unsigned char nFlags;                   // 0x02
    unsigned char nState;                   // 0x03
    unsigned short nParam;                  // 0x04
};
#pragma pack(pop)
struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
struct Target_140313930
{
    int nId;                                // 0x00
};
extern char g_0000000141915830[];   // 0x0000000141915830
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
struct D2QuestRewardItemsStrc
{
    unsigned int* pCodes;                   // 0x00
    int nCount;                             // 0x08
};
extern D2QuestRewardItemsStrc g_0000000141C3A490[8];   // 0x0000000141C3A490
extern D2QuestRewardItemsStrc g_0000000141C3A410[8];   // 0x0000000141C3A410
extern D2QuestRewardItemsStrc g_0000000141C3A620[8];   // 0x0000000141C3A620
extern const void* g_0000000141645FD8;   // 0x0000000141645FD8
struct D2Act5Quest3Strc;
D2UnitStrc* sub_000000014031E2A0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, int nLevel, int nQuality, int nFlag);   // 0x000000014031E2A0
void sub_00000001403307F0(D2GameStrc* pGame, void* pUnused, unsigned short nQuestEvent, unsigned char nActs);   // 0x00000001403307F0
void sub_000000014033DDE0(D2QuestDataStrc* pQuestData, D2Act5Quest3Strc* pQuestDataEx);   // 0x000000014033DDE0
void ACT5Q3_RemoveTownNpcs(D2QuestDataStrc* pQuestData);   // 0x000000014033E150

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

// 0x0000000141578E10
const unsigned int g_dwInverseBitMasks[32] =
{
    0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFB, 0xFFFFFFF7, 0xFFFFFFEF, 0xFFFFFFDF, 0xFFFFFFBF, 0xFFFFFF7F,
    0xFFFFFEFF, 0xFFFFFDFF, 0xFFFFFBFF, 0xFFFFF7FF, 0xFFFFEFFF, 0xFFFFDFFF, 0xFFFFBFFF, 0xFFFF7FFF,
    0xFFFEFFFF, 0xFFFDFFFF, 0xFFFBFFFF, 0xFFF7FFFF, 0xFFEFFFFF, 0xFFDFFFFF, 0xFFBFFFFF, 0xFF7FFFFF,
    0xFEFFFFFF, 0xFDFFFFFF, 0xFBFFFFFF, 0xF7FFFFFF, 0xEFFFFFFF, 0xDFFFFFFF, 0xBFFFFFFF, 0x7FFFFFFF
};

inline D2Act5Quest3Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act5Quest3Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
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

__forceinline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] &= g_dwInverseBitMasks[nBit & 7];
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
    // the second argument is never read and the link removed it, so its value here is not known
    sub_00000001403130A0(UNITS_GetClient(pPlayer), nullptr, 6, 0, pQuestFlags);
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    const unsigned char nDifficulty = pGame->nDifficulty;
    Inventory* pInventory = sub_0000000140236970(pPlayer);
    return ITEMS_FindQuestItemInInventory(pInventory, dwCode, nDifficulty);
}

inline int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    return sub_000000014020BB00(pStats, (nStat << 16) + nLayer, pRecord);
}

inline D2SeedStrc* QUESTS_GetGlobalSeed(D2GameStrc* pGame)
{
    D2_ASSERT(pGame->pQuestControl);
    return &pGame->pQuestControl->tSeed;
}

inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, unsigned char nState, void* pArg, UnitCallback pfnCallback, bool bIterate)
{
    pQuestData->nLastState = nState;
    if (bIterate)
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, pArg, pfnCallback);
}

inline int QUESTS_CreateItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode, int nLevel, int nQuality, int bDrop)
{
    return sub_000000014031E2A0(pGame, pPlayer, dwCode, nLevel, nQuality, bDrop) != nullptr;
}

inline void SCMD_SendPacket0x5D(D2ClientStrc* pClient, const Packet5D* pPacket)
{
    Packet5D tPacket = *pPacket;
    if (pClient)
    {
        Target_140313930* pTarget = reinterpret_cast<Target_140313930*>(pClient);
        sub_00000001403147B0(pTarget);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
    }
}

inline void GAME_UpdateTick(D2GameStrc* pGame)
{
    sub_00000001402C9DD0(pGame);
    pGame->nTick = GetTickCount64();
}

inline void GAME_QueueAction(D2ActionList* pList, void* pContext, const QuestAction& tAction, const void* pTable)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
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

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    const unsigned int nRoll = SEED_RollRandomNumber(pSeed);
    if (nMax & (nMax - 1))
        return nRoll % static_cast<unsigned int>(nMax);
    return nRoll & (nMax - 1);
}

// ACT5Q3_Callback11_ScrollMessage (1.14d, body from Iblis-Codex).
// 0x000000014033E3C0
void sub_000000014033E3C0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act5Quest3Strc* pQuestDataEx = GetDataEx(pQuestData);
    const unsigned short nNpcId = pQuestArg->nNPCNo;
    const unsigned short nMessage = pQuestArg->nMessageIndex;
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    if (nNpcId == 513)
    {
        if (nMessage == 20116)
        {
            pQuestDataEx->bMalahIntroActivated = true;
            QUESTS_StateDebug(pQuestData, 2);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014033D9C0);
            sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            return;
        }
        if (nMessage == 20127)
        {
            if (ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20656369) || pQuestDataEx->nDefrostPotionsInGame)
                return;
            if (!QUESTS_CreateItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20656369, 0, 2, 1))
                return;
            ++pQuestDataEx->nDefrostPotionsInGame;
            D2ClientStrc* pClient = UNITS_GetClient(pQuestArg->pPlayer);
            Packet5D tPacket = {};
            tPacket.nHeader = 0x5D;
            tPacket.nQuestId = 33;
            tPacket.nFlags = 1;
            SCMD_SendPacket0x5D(pClient, &tPacket);
            pQuestDataEx->bMalahActivated = true;
            return;
        }
        if (nMessage == 20132)
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, 37, 1) && !QUESTRECORD_GetQuestState(pQuestFlags, 37, 0))
            {
                const int bScrollGiven = QUESTRECORD_GetQuestState(pQuestFlags, 37, 8);
                QUESTRECORD_SetQuestState(pQuestFlags, 37, 8);
                if (!QUESTS_CreateItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20327274, 0, 2, 0))
                {
                    if (!bScrollGiven)
                        QUESTRECORD_ClearQuestState(pQuestFlags, 37, 8);
                    return;
                }
                D2ClientStrc* pClient = UNITS_GetClient(pQuestArg->pPlayer);
                Packet5D tPacket = {};
                tPacket.nHeader = 0x5D;
                tPacket.nQuestId = 33;
                tPacket.nFlags = 2;
                SCMD_SendPacket0x5D(pClient, &tPacket);
                if (QUESTRECORD_GetQuestState(pQuestFlags, 37, 9))
                {
                    QUESTRECORD_ClearQuestState(pQuestFlags, 37, 1);
                    QUESTRECORD_SetQuestState(pQuestFlags, 37, 0);
                }
                else if (pQuestData->bNotIntro && pQuestData->nLastState < 6)
                {
                    pQuestData->nStatusFlags = 0;
                    QUESTS_UnitIterate(pQuestData, 6, nullptr, sub_000000014033D940, true);
                }
                if (pQuestDataEx->nDrehyaState == 1)
                {
                    pQuestDataEx->bDrehyaIcedRemoved = false;
                    SUNIT_IterateUnitsOfType(pQuestData->pGame, 1, nullptr, sub_000000014033DBC0);
                    if (!pQuestDataEx->bDrehyaIcedRemoved)
                    {
                        // the second argument is never read and the link removed it, so its value here is not known
                        sub_00000001403307F0(pQuestData->pGame, nullptr, 527, 4);
                    }
                    pQuestDataEx->bChangeToSpecialObjectModeOutsideTown = true;
                    pQuestDataEx->nDrehyaState = 2;
                    sub_000000014033DDE0(pQuestData, pQuestDataEx);
                }
                QUESTS_UpdatePlayerFlags(pQuestArg->pGame, pQuestArg->pPlayer);
                return;
            }
            if ((QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 15))
                && !pQuestDataEx->bRewarded && QUESTRECORD_GetQuestState(pQuestFlags, 37, 8)
                && !QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 7)
                && !ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20327274))
            {
                if (QUESTS_CreateItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20327274, 0, 2, 0))
                    pQuestDataEx->bRewarded = true;
            }
            return;
        }
    }
    else if (nNpcId == 512 && nMessage == 20136)
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 37, 1) || QUESTRECORD_GetQuestState(pQuestFlags, 37, 0))
            return;
        D2QuestRewardItemsStrc* pRewardTable = g_0000000141C3A490;
        const unsigned int nLevel = STATLIST_GetUnitBaseStat(pQuestArg->pPlayer, 12, 0);
        switch (pQuestArg->pGame->nDifficulty)
        {
        case 1:
            if (pQuestArg->pGame->nGameType == 3 || nLevel > 45)
                pRewardTable = g_0000000141C3A620;
            break;
        case 2:
            if (pQuestArg->pGame->nGameType == 3 || nLevel > 65)
                pRewardTable = g_0000000141C3A410;
            break;
        }
        if (QUESTRECORD_GetQuestState(pQuestFlags, 37, 10))
            return;
        QUESTRECORD_SetQuestState(pQuestFlags, 37, 9);
        if (QUESTRECORD_GetQuestState(pQuestFlags, 37, 8))
        {
            QUESTRECORD_ClearQuestState(pQuestFlags, 37, 1);
            QUESTRECORD_SetQuestState(pQuestFlags, 37, 0);
        }
        QUESTRECORD_SetQuestState(pQuestFlags, 37, 10);
        const int nClassId = UNITS_GetClassId(pQuestArg->pPlayer);
        const unsigned int nIndex = SEED_RollLimitedRandomNumber(QUESTS_GetGlobalSeed(pQuestArg->pGame), pRewardTable[nClassId].nCount);
        const unsigned int nCode = pRewardTable[nClassId].pCodes[nIndex];
        void* pContext = pQuestArg->pGame->pHost->GetContext();
        GAME_UpdateTick(pQuestArg->pGame);
        QuestAction tAction;
        tAction.pGame = pQuestArg->pGame;
        tAction.nUnitId = UNITS_GetUnitId(pQuestArg->pPlayer);
        tAction.nValue = nCode;
        GAME_QueueAction(reinterpret_cast<D2ActionList*>(&pQuestArg->pGame->pFirstAction), pContext, tAction, &g_0000000141645FD8);
        return;
    }
    if (nMessage == 20131 && pQuestData->bNotIntro)
    {
        if (pQuestData->fState <= 3)
        {
            QUESTS_StateDebug(pQuestData, 4);
            ACT5Q3_RemoveTownNpcs(pQuestData);
        }
        if (pQuestData->nLastState < 3)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 3, nullptr, sub_000000014033D940, true);
        }
    }
}
