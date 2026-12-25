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
    unsigned char nDifficulty;              // 0x104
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
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x70];
    StatList* stats;                        // 0x088
    char p090[0x22];
    unsigned short nSoundId;                  // 0x0B2
    char p0B4[0x4];
    D2UnitStrc* pSoundSync;               // 0x0B8
    char p0C0[0x18];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x38];
    int dwDropItemCode;                     // 0x118
    char p11C[0x8];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x95];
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
struct D2Act3Quest1Strc
{
    char p000[0x1];
    bool b21;                       // 0x001
    bool bTomeActive;                      // 0x002
    char p003[0x5];
    int nTomesInGame;                       // 0x008
    char p00C[0x8];
    int nTomeGUID;                          // 0x014
    int nTomeObjectMode;                    // 0x018
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x1];
    unsigned char nState;               // 0x013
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

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* hPlayer);   // 0x00000001402C4E80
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
D2UnitStrc* D2GAME_DropItemAtUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, void* pDrop, int nPrefix, int bInitSeed);   // 0x00000001402E3B40
// iblis: differs the third argument is the quality here and the result is tested; the last three are read by nobody
struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                      // 0x000
    D2UnitStrc* hObject;                    // 0x008
    D2UnitStrc* hPlayer;                    // 0x010
};
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
void sub_00000001403EBA10(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403EBA10
void ACT3Q1_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403EBF80
// iblis: differs the same object, seen through the types this unit names

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline D2Act3Quest1Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act3Quest1Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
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

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline void UNITS_SetDropItemCode(D2UnitStrc* pUnit, int dwCode)
{
    D2_ASSERT(pUnit);
    pUnit->dwDropItemCode = dwCode;
}

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget)
{
    D2_ASSERT(pUnit);
    pUnit->pSoundSync = pTarget;
    pUnit->nSoundId = nSoundId;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

// OBJECTS_OperateFunction28_LamEsenTome (1.14d, body from Iblis-Codex): opens the stand that holds Lam Esen's tome.
// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x00000001403EC470
int sub_00000001403EC470(D2ObjOperateFnStrc* pOp, int nOperate)
{
    ScopeObject tScope;   // non-original: no code, see ScopeObject
    if (pOp->hObject && pOp->hObject->mode != 0)
        return 0;
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 15);
    D2Act3Quest1Strc* pQuestDataEx = GetDataEx(pQuestData);
    if (!pQuestData->bNotIntro)
        return 0;
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pOp->pGame, pOp->hPlayer);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 17, 0))
    {
        SUNIT_AttachSound(pOp->hPlayer, 20, pOp->hPlayer);
        return 0;
    }
    UNITS_SetDropItemCode(pOp->hObject, 0x20626262);
    int nItemLevel;
    // the fifth and sixth arguments are never read and the link removed them, so their values here are not known
    if (!D2GAME_DropItemAtUnit(pOp->pGame, pOp->hObject, 2, &nItemLevel, nullptr, 0, 0))
        return 0;
    UNITS_ChangeAnimMode(pOp->hObject, 2);
    ++pQuestDataEx->nTomesInGame;
    pQuestDataEx->b21 = true;
    pQuestDataEx->bTomeActive = true;
    pQuestDataEx->nTomeObjectMode = 2;
    pQuestDataEx->nTomeGUID = UNITS_GetUnitId(pOp->hObject);
    pQuestData->pfCallback[0] = sub_00000001403EBA10;
    pQuestData->pfCallback[11] = ACT3Q1_Callback11_ScrollMessage;
    if (pQuestData->fState != 3)
        QUESTS_SetState_Inline(pQuestData, 3);
    if (pQuestData->nState != 1)
    {
        pQuestData->nStatusFlags = 0;
        pQuestData->nState = 1;
    }
    D2_ASSERT(pOp->hObject && pOp->hObject->mode != 0);
    return 1;
}
