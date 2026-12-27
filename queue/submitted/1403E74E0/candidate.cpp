// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2ActiveRoomStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x4];
    int id;                                 // 0x008
    char unk0x0C[0x2C];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
    char unk0x40[0xE4];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x30];
    D2UnitStrc* pListNext;                  // 0x158
};

struct D2ClientStrc;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x31];
    D2ClientStrc* pClientList;              // 0x138
    char unk0x140[0x20F0];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// Defined here because the original keeps the id in r8d across the call: the link knew the callee leaves it alone.
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_000000014032BC10(nUnitType, pGame, nUnitGUID);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}

typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* pCounter);

__forceinline unsigned long long GetTime()
{
    long long nCounter;
    QueryPerformanceCounter(&nCounter);
    unsigned long long nTicks = nCounter;
    unsigned long long nFrequency = g_0000000141C2D860();
    return (nTicks / nFrequency) * 1000000000 + (nTicks % nFrequency) * 1000000000 / nFrequency;
}

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
inline int GetUnitX_1403E4640(D2UnitStrc* pUnit)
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

inline int GetUnitY_1403E4640(D2UnitStrc* pUnit)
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

struct SpawnArgs_1403E4640
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    short n30;                              // 0x30
    void* p38;                              // 0x38

    SpawnArgs_1403E4640() {}
};
void* Spawn(SpawnArgs_1403E4640* pArgs);   // 0x00000001403E3D80
// iblis: differs the same objects under the type names this unit uses

typedef int (*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
// iblis: differs the same object under the type this unit uses
int ACT4Q2_UnitIterate_WarpToTownEndGame(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403E72E0
struct Unit_1402C1B00;
void sub_00000001402C1B00(Unit_1402C1B00* pUnit, Unit_1402C1B00** ppResult);   // 0x00000001402C1B00
void sub_00000001402C1B40(void* pValue, void** ppSlot);   // 0x00000001402C1B40
void sub_00000001402C19B0(int nClientId);   // 0x00000001402C19B0

struct D2ClientStrc
{
    int nClientId;                          // 0x000
    int dwClientState;                             // 0x004
    char unk0x008[0x620];
    D2ClientStrc* pListNext;                    // 0x628
};

inline void GAME_IterateClients(D2GameStrc* pGame, void (*pfn)(void*, void**), void** pData)
{
    D2_ASSERT(pGame);
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pListNext)
    {
        if (pClient->dwClientState == 4)
            pfn(pClient, pData);
    }
}

inline void GAME_NotifyHost(D2GameStrc* pGame)
{
    void* pHost = nullptr;
    GAME_IterateClients(pGame, reinterpret_cast<void (*)(void*, void**)>(sub_00000001402C1B00), &pHost);
    if (pHost)
    {
        sub_00000001402C19B0(static_cast<D2ClientStrc*>(pHost)->nClientId);
        return;
    }
    void* pFirst = nullptr;
    GAME_IterateClients(pGame, sub_00000001402C1B40, &pFirst);
    if (pFirst)
        sub_00000001402C19B0(static_cast<D2ClientStrc*>(pFirst)->nClientId);
}

struct D2EventTimerStrc_1403E74E0
{
    void* unk0x00;
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11];
    bool bWaiting;                          // 0x21
    bool bSpawning;                         // 0x22
    bool abPhase[2];                        // 0x23: the countdown runs, the event may end
    bool bWarn;                             // 0x25
    bool bPortalOpen;                       // 0x26
    char unk0x27;
    int nPortalGUID;                        // 0x28
    char unk0x2C[0x05];
    bool bSpawned;                          // 0x31
    char unk0x32[0x03];
    bool bLastWarning;                      // 0x35
    char unk0x36[0x02];
    unsigned long long nTime;               // 0x38
};

__forceinline D2UnitStrc* SpawnAt(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int n1C, int n2C, short n30)
{
    SpawnArgs_1403E4640 tArgs;
    tArgs.p38 = nullptr;
    tArgs.n1C = n1C;
    tArgs.n20 = 0;
    tArgs.n18 = nMonsterId;
    tArgs.pRoom = pRoom;
    tArgs.n2C = n2C;
    tArgs.pGame = pGame;
    tArgs.p10 = nullptr;
    tArgs.n30 = n30;
    tArgs.nX = nX;
    tArgs.nY = nY;
    return static_cast<D2UnitStrc*>(Spawn(&tArgs));
}

// Runs the timer of the event: spawns its boss at the portal after ten seconds, and warns and ends it later on. False while
// there is more to wait for.
// 0x00000001403E74E0
bool sub_00000001403E74E0(D2GameStrc* pGame, D2EventTimerStrc_1403E74E0* pTimer)
{
    if (pTimer->bSpawning)
    {
        pTimer->nTime += 1000000;
        if (static_cast<long long>(pTimer->nTime) < 10000000 || !pTimer->bPortalOpen)
            return false;
        D2UnitStrc* pPortal = SUNIT_GetServerUnit(pTimer->pGame, 2, pTimer->nPortalGUID);
        if (!pPortal)
            return false;
        const int nY = GetUnitY_1403E4640(pPortal);
        const int nX = GetUnitX_1403E4640(pPortal);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPortal);
        D2GameStrc* pEventGame = pTimer->pGame;
        D2UnitStrc* pMonster = SpawnAt(pEventGame, pRoom, nX, nY, 0xF3, 1, -1, 0);
        if (!pMonster)
            pMonster = SpawnAt(pEventGame, pRoom, nX, nY, 0xF3, 1, 5, 0);
        if (!pMonster)
            pMonster = SpawnAt(pEventGame, pRoom, nX, nY, 0xF3, 1, 10, 0);
        if (!pMonster)
            return false;
        pMonster->dwFlagEx |= 0x3000000;
        pTimer->bSpawned = true;
        pTimer->bWaiting = false;
        pTimer->bSpawning = false;
        return true;
    }
    if (!pTimer->abPhase[0])
        return true;
    if (pTimer->abPhase[1] && pTimer->nTime + 95000000000 < GetTime())
    {
        pTimer->bWaiting = false;
        for (int i = 0; i < 2; ++i)
            pTimer->abPhase[i] = false;
        if (pTimer->pGame->nItemsTxtVersion == 1)
            GAME_NotifyHost(pGame);
        return true;
    }
    if (pTimer->nTime + 90000000000 < GetTime())
    {
        if (pTimer->bWarn)
        {
            if (pTimer->pGame->nItemsTxtVersion == 1)
                SUNIT_IterateUnitsOfType(pGame, 0, nullptr, ACT4Q2_UnitIterate_WarpToTownEndGame);
            pTimer->bWarn = false;
        }
        return false;
    }
    if (pTimer->nTime + 75000000000 < GetTime())
    {
        if (!pTimer->bLastWarning)
            pTimer->bLastWarning = true;
    }
    return false;
}
