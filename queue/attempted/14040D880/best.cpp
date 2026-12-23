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
struct D2Act2Quest4Strc
{
    char p000[0x4];
    bool bDrognanActivated;                 // 0x004
    char p005[0x3];
    D2ActiveRoomStrc* pRoom;                // 0x008
    char p010[0xA];
    bool bPortalToCanyonOpen;               // 0x01A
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

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x0000000140378CE0
void sub_000000014036B620(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x000000014036B620
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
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
int sub_00000001403B4430(D2GameStrc* pGame, D2UnitStrc* pSource, D2ActiveRoomStrc* pRoom, int nX, int nY, int nLevelId, D2UnitStrc** ppObject, int nObjectId, int nArg9, int nArg10);   // 0x00000001403B4430
void sub_000000014036AF70(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom, int nArg7, int nArg8);   // 0x000000014036AF70
int sub_000000014040D5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014040D5D0
int sub_000000014040D650(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014040D650
struct D2Act2Quest4Strc;
void sub_000000014040D7B0(D2QuestDataStrc* pQuestData, D2Act2Quest4Strc* pQuestDataEx);   // 0x000000014040D7B0

// 0x000000014165ABB0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

// 0x000000014165AC60
const unsigned int g_dwInverseBitMasks[32] =
{
    0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFB, 0xFFFFFFF7, 0xFFFFFFEF, 0xFFFFFFDF, 0xFFFFFFBF, 0xFFFFFF7F,
    0xFFFFFEFF, 0xFFFFFDFF, 0xFFFFFBFF, 0xFFFFF7FF, 0xFFFFEFFF, 0xFFFFDFFF, 0xFFFFBFFF, 0xFFFF7FFF,
    0xFFFEFFFF, 0xFFFDFFFF, 0xFFFBFFFF, 0xFFF7FFFF, 0xFFEFFFFF, 0xFFDFFFFF, 0xFFBFFFFF, 0xFF7FFFFF,
    0xFEFFFFFF, 0xFDFFFFFF, 0xFBFFFFFF, 0xF7FFFFFF, 0xEFFFFFFF, 0xDFFFFFFF, 0xBFFFFFFF, 0x7FFFFFFF
};

inline D2Act2Quest4Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act2Quest4Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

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

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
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

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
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

inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, unsigned char nState, void* pArg, UnitCallback pfnCallback, bool bIterate)
{
    pQuestData->nLastState = nState;
    if (bIterate)
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, pArg, pfnCallback);
}

inline void QUESTS_GetFreePosition(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom)
{
    // the first and the last two arguments are never read and the link removed them, so their values here are not known
    sub_000000014036AF70(reinterpret_cast<D2GameStrc*>(0x6B), pRoom, pCoord, nSize, nMask, ppFreeRoom, 0x6B, 0x6B);
}

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tCoord;
        break;
    default:
        if (D2DynamicPathStrc* pPath = pUnit->pDynamicPath)
        {
            pCoord->nX = pPath->wPosX;
            pCoord->nY = pPath->wPosY;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}



// ACT2Q4_Callback11_ScrollMessage (1.14d, body from Iblis-Codex).
// 0x000000014040D880
void sub_000000014040D880(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act2Quest4Strc* pQuestDataEx = GetDataEx(pQuestData);
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    if (!pQuestData)
        return;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    if (nNPCNo == 331)
    {
        switch (nMessageIndex)
        {
        case 186:
            QUESTRECORD_SetQuestState(pQuestFlags, 12, 7);
            break;
        case 187:
        case 188:
        case 189:
            QUESTRECORD_SetQuestState(pQuestFlags, 12, 8);
            break;
        }
        return;
    }
    if (nMessageIndex == 406 || nMessageIndex == 403 || nMessageIndex == 397 || nMessageIndex == 400 || nMessageIndex == 398 || nMessageIndex == 399
        || nMessageIndex == 405 || nMessageIndex == 407 || nMessageIndex == 402 || nMessageIndex == 401 || nMessageIndex == 404)
    {
        sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 1))
        {
            QUESTRECORD_ClearQuestState(pQuestFlags, 12, 1);
            QUESTS_AddPlayerGUID(&pQuestData->tPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer));
        }
    }
    if (nMessageIndex == 396)
    {
        if (pQuestData->bNotIntro && pQuestData->nLastState < 5)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 5, nullptr, sub_000000014040D5D0, false);
        }
        if (!pQuestDataEx->bPortalToCanyonOpen)
        {
            D2ActiveRoomStrc* pQuestRoom = pQuestDataEx->pRoom;
            if (UNITS_GetRoom(pQuestArg->pPlayer) == pQuestRoom)
            {
                D2ActiveRoomStrc* pRoom = nullptr;
                D2CoordStrc tCoord;
                UNITS_GetCoords(pQuestArg->pPlayer, &tCoord);
                QUESTS_GetFreePosition(pQuestRoom, &tCoord, 2, 0xBE11, &pRoom);
                if (pRoom && sub_00000001403B4430(pQuestData->pGame, pQuestArg->pPlayer, pRoom, tCoord.nX, tCoord.nY, 46, nullptr, 60, 0, 0))
                {
                    pQuestDataEx->bPortalToCanyonOpen = true;
                    QUESTS_SetGlobalState(pQuestArg->pGame, pQuestData->nQuest, 13);
                }
            }
        }
    }
    if (nNPCNo == 177)
    {
        if (nMessageIndex == 373)
        {
            QUESTS_StateDebug(pQuestData, 2);
            pQuestDataEx->bDrognanActivated = true;
            sub_000000014040D7B0(pQuestData, GetDataEx(pQuestData));
            sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
    }
    else if (nNPCNo == 201)
    {
        if (nMessageIndex == 377)
        {
            QUESTS_StateDebug(pQuestData, 3);
            sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 3, nullptr, sub_000000014040D5D0, true);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014040D650);
        }
    }
}
