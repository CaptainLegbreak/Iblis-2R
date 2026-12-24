#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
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
    char p107[0x69];
    int frame;                              // 0x170
    char p174[0x2064];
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
    D2TextHeaderStrc* pTextControl;         // 0x028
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
    int bNihlathakLeftTown;                 // 0x088
    char p08C[0x5];
    bool bDrehyaInTown;                     // 0x091
    char p092[0x1];
    bool bNihlathakInTown;                  // 0x093
    int nDrehyaGUID;                        // 0x094
    char p098[0x4];
    int nNihlathakGUID;                     // 0x09C
    char p0A0[0x7C];
    int nNihlathakObjectGUID;               // 0x11C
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
    D2QuestDataStrc* pNext;                 // 0x310
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int y;                                  // 0x1C
    unsigned char nDirection;               // 0x20
    unsigned char nEvent;                   // 0x21
    unsigned short unk22;                   // 0x22
    int nVelocity;                          // 0x24
    unsigned char nDistance;                // 0x28
    unsigned char bDone;                    // 0x29
    unsigned short unk2A;                   // 0x2A
};
void sub_0000000140354090(D2UnitStrc* pUnit, bool bValue);   // 0x0000000140354090
void sub_000000014038CB80(D2UnitStrc* pUnit, int nMode, ModeChange* pChange);   // 0x000000014038CB80
void sub_000000014038C4A0(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x000000014038C4A0
void sub_00000001401F79B0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001401F79B0
void sub_0000000140237A30(D2UnitStrc* pUnit);   // 0x0000000140237A30
void sub_0000000140262690(D2UnitStrc* pUnit);   // 0x0000000140262690
void sub_00000001403307F0(D2GameStrc* pGame, void* pUnused, unsigned short nQuestEvent, unsigned char nActs);   // 0x00000001403307F0
void sub_000000014033E040(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit);   // 0x000000014033E040

struct UnitLists_14032BC10
{
    char p0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    UnitLists_14032BC10* pLists = reinterpret_cast<UnitLists_14032BC10*>(pGame);
    switch (nUnitType)
    {
    case 0:
        return &pLists->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pLists->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pLists->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pLists->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pLists->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2Act5Quest3Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act5Quest3Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppUnit)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppUnit; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->id == nUnitId)
            return pUnit;
    }
    return nullptr;
}

inline void DUNGEON_AllocDrlgDelete(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId)
{
    sub_00000001401F79B0(pRoom, nUnitType, nUnitId);
}

// ACT5Q3_RemoveTownNpcs (1.14d, body from Iblis-Codex): takes Anya and Nihlathak out of the town.
// 0x000000014033E150
void sub_000000014033E150(D2QuestDataStrc* pQuestData)
{
    D2Act5Quest3Strc* pQuestDataEx = GetDataEx(pQuestData);
    if (pQuestDataEx->bDrehyaInTown && pQuestDataEx->nDrehyaState != 2)
    {
        D2UnitStrc* pDrehya = SUNIT_GetServerUnit(pQuestData->pGame, 1, pQuestDataEx->nDrehyaGUID);
        if (pDrehya)
        {
            sub_0000000140354090(pDrehya, true);
            ModeChange tChange;
            sub_000000014038CB80(pDrehya, 12, &tChange);
            sub_000000014038C4A0(pQuestData->pGame, &tChange, 1);
            DUNGEON_AllocDrlgDelete(UNITS_GetRoom(pDrehya), pDrehya->dwUnitType, pQuestDataEx->nDrehyaGUID);
            sub_0000000140237A30(pDrehya);
            sub_0000000140262690(pDrehya);
        }
        else
        {
            // the second argument is never read and the link removed it, so its value here is not known
            sub_00000001403307F0(pQuestData->pGame, nullptr, 0x200, 4);
        }
        pQuestDataEx->bDrehyaInTown = false;
    }
    if (pQuestDataEx->bNihlathakInTown)
    {
        D2UnitStrc* pNihlathak = SUNIT_GetServerUnit(pQuestData->pGame, 1, pQuestDataEx->nNihlathakGUID);
        if (pNihlathak)
        {
            sub_000000014033E040(pQuestData, pNihlathak);
            D2UnitStrc* pObject = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nNihlathakObjectGUID);
            if (pObject)
            {
                D2GameStrc* pGame = pQuestData->pGame;
                Event(pGame, pObject, 7, pGame->frame + 1, nullptr, 0, 0, 0);
            }
        }
        else
        {
            sub_00000001403307F0(pQuestData->pGame, nullptr, 0x202, 4);
        }
        pQuestDataEx->bNihlathakInTown = false;
    }
    if (!pQuestDataEx->bNihlathakLeftTown)
        pQuestDataEx->bNihlathakLeftTown = 1;
}
