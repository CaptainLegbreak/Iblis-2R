#include "D2Assert.h"

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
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
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0x48];
    StatList* stats;                        // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x78];
    D2UnitStrc* pListNext;                  // 0x158
    char p160[0x5D];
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
struct D2Act2Quest6Strc
{
    char p000[0x8];
    bool bInitJerhynActivated;              // 0x008
    bool bTyraelActivated;                  // 0x009
    bool bEndJerhynActivated;               // 0x00A
    char p00B[0x4];
    bool bPortalToLutGholeinOpened;         // 0x00F
    char p010[0x2C];
    bool bPortalIsOpening;                  // 0x03C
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
    D2QuestGUIDStrc players;           // 0x1E8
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
// iblis: differs the same record under this unit's own type name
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
void sub_000000014031C510(D2QuestDataStrc* pQuestData, int nState, void* pArg, UnitCallback pfnCallback, char nIterate);   // 0x000000014031C510
// iblis: differs the same record under this unit's own type name
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x000000014032D5F0
void sub_0000000140320230(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140320230
void sub_00000001403130A0(D2ClientStrc* pClient, void* pUnused, unsigned char nType, unsigned int nId, D2BitBufferStrc* pQuestFlags);   // 0x00000001403130A0
// iblis: differs the same record under this unit's own type name
void QUESTS_DeleteItemEx(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, D2QuestEventStrc* pEvent);   // 0x000000014031BC90
// iblis: differs the same record under this unit's own type name
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct D2DynamicPathStrc
{
    char p000[0x2];
    unsigned short wPosX;                   // 0x002
    char p004[0x2];
    unsigned short wPosY;                   // 0x006
};
struct D2StaticPathStrc
{
    char p000[0x10];
    union { D2CoordStrc tCoord; struct { int nX; int nY; }; };// 0x010
};
int D2GAME_CreatePortalObject(D2GameStrc* pGame, D2UnitStrc* pSource, D2ActiveRoomStrc* pRoom, int nX, int nY, int nLevelId, D2UnitStrc** ppObject, int nObjectId, int nArg9, int nArg10);   // 0x0000000140368700
int sub_00000001403B80A0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403B80A0
// iblis: differs handed on as a callback, whose third argument this one never reads
int sub_00000001403B8270(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403B8270
// iblis: differs handed on as a callback, whose third argument this one never reads
int sub_00000001403B8300(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403B8300
// iblis: differs handed on as a callback, whose third argument this one never reads
int sub_00000001403B7DB0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403B7DB0
// iblis: differs handed on as a callback, whose third argument this one never reads
void sub_00000001403B7F40(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403B7F40
// iblis: differs the same record under this unit's own type name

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

inline D2Act2Quest6Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act2Quest6Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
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

inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    QUESTRECORD_SetQuestState(pGame->pQuestControl->pQuestFlags, nQuest, nState);
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(nQuestId >= 0);
    for (D2QuestDataStrc* pQuestData = pQuestControl ? pQuestControl->pLastQuest : nullptr; pQuestData; pQuestData = pQuestData->next)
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
    // the second argument is never read and the link removed it, so its value here is not known
    sub_00000001403130A0(UNITS_GetClient(pPlayer), nullptr, 6, 0, pQuestFlags);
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

inline void QUESTS_DeleteItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    D2QuestEventStrc tEvent;
    tEvent.bSet = false;
    QUESTS_DeleteItemEx(pGame, pPlayer, dwCode, &tEvent);
}

inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosX;
    return 0;
}

inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosY;
    return 0;
}

// ACT2Q6_Callback11_ScrollMessage (1.14d, body from Iblis-Codex).
// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x00000001403B8420
void sub_00000001403B8420(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    ScopeObject tScope;   // non-original: no code, see ScopeObject
    D2Act2Quest6Strc* pQuestDataEx = GetDataEx(pQuestData);
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    const unsigned short nMessage = pQuestArg->nMessageIndex;
    if (pQuestArg->nNPCNo == 251)
    {
        if (pQuestData->bNotIntro && nMessage == 302 && !pQuestDataEx->bPortalToLutGholeinOpened)
        {
            pQuestDataEx->bPortalIsOpening = true;
            const int nY = CLIENTS_GetUnitY(pQuestArg->pPlayer);
            const int nX = CLIENTS_GetUnitX(pQuestArg->pPlayer);
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pQuestArg->pPlayer);
            if (D2GAME_CreatePortalObject(pQuestData->pGame, pQuestArg->pPlayer, pRoom, nX, nY, 40, nullptr, 59, 0, 0))
            {
                QUESTS_SetState_Inline(pQuestData, 4);
                SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403B80A0);
                SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403B8270);
                SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403B8300);
                pQuestDataEx->bPortalToLutGholeinOpened = true;
                pQuestDataEx->bTyraelActivated = true;
                pQuestData->pfCallback[2] = sub_00000001403B7F40;
            }
            pQuestDataEx->bPortalIsOpening = false;
        }
        return;
    }
    if (pQuestArg->nNPCNo == 201)
    {
        if (430 == nMessage)
        {
            sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            QUESTS_SetState_Inline(pQuestData, 2);
            D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pQuestData->pGame, 10);
            pQuestDataEx->bInitJerhynActivated = true;
            pQuestData->pfCallback[2] = sub_00000001403B7F40;
            if (pQuest)
                pQuest->pfSeqFilter(pQuest);
        }
        else if (442 == nMessage && QUESTRECORD_GetQuestState(pQuestFlags, 14, 3))
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 13))
                QUESTS_SetState_Inline(pQuestData, 5);
            pQuestDataEx->bEndJerhynActivated = true;
            pQuestData->pfCallback[2] = sub_00000001403B7F40;
            QUESTRECORD_SetQuestState(pQuestFlags, 14, 4);
            QUESTRECORD_ClearQuestState(pQuestFlags, 14, 3);
            sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
        return;
    }
    if (pQuestArg->nNPCNo == 210)
    {
        if (450 == nMessage && QUESTRECORD_GetQuestState(pQuestFlags, 14, 4))
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, 10, 0))
            {
                QUESTS_DeleteItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20747368);
                QUESTS_DeleteItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20706976);
                QUESTS_DeleteItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x2066736D);
                QUESTS_DeleteItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20317274);
            }
            if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 13))
            {
                QUESTS_SetGlobalState(pQuestData->pGame, 14, 13);
                QUESTS_SetState_Inline(pQuestData, 5);
                pQuestData->nStatusFlags = 0;
                sub_000000014031C510(pQuestData, 13, nullptr, sub_00000001403B7DB0, 1);
            }
            QUESTRECORD_SetQuestState(pQuestFlags, 14, 0);
            QUESTS_UpdatePlayerFlags(pQuestData->pGame, pQuestArg->pPlayer);
            QUESTRECORD_ClearQuestState(pQuestFlags, 14, 4);
            QUESTS_AddPlayerGUID(&pQuestData->players, UNITS_GetUnitId(pQuestArg->pPlayer));
        }
        return;
    }
    switch (nMessage)
    {
    case 445:
        QUESTRECORD_SetQuestState(pQuestFlags, 14, 6);
        break;
    case 446:
        QUESTRECORD_SetQuestState(pQuestFlags, 14, 7);
        break;
    case 449:
        QUESTRECORD_SetQuestState(pQuestFlags, 14, 8);
        break;
    case 444:
        QUESTRECORD_SetQuestState(pQuestFlags, 14, 9);
        break;
    case 452:
        QUESTRECORD_SetQuestState(pQuestFlags, 14, 10);
        break;
    case 447:
        QUESTRECORD_SetQuestState(pQuestFlags, 14, 11);
        break;
    }
}
