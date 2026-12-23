#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct D2ClientStrc
{
    char unk0x000[0x29C];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char unk0x2A4[0x4];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char unk0x2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char unk0x2E8[0x228];
    unsigned char nFlags_510;               // 0x510
};
struct ClientSpan
{
    D2ClientStrc** p;                       // 0x00
    unsigned long long n;                   // 0x08

    D2ClientStrc** begin() const { return p; }
    D2ClientStrc** end() const { return p + n; }
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x68];
    ClientSpan tClients;                    // 0x68
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x40];
    unsigned int dwFlags;                   // 0x48
};
struct D2MonsterDataStrc
{
    char unk0x00[0x68];
    void* pVision;                          // 0x68
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x20];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x038
        D2DynamicPathStrc* pDynamicPath;    // 0x038
    };
};
struct Unit;
struct Target_14035EB80;
struct Game_14037AA60;
struct Unit_14037AA60;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned int sub_000000014027F4D0(Unit* unit);   // 0x000000014027F4D0
template<class T> struct Par_E
{
    T n;
    __forceinline Par_E(T x) : n(x) {}
};
D2UnitStrc* sub_00000001403772D0(D2GameStrc*, int, Par_E<int>);   // 0x00000001403772D0
// iblis: differs the argument is passed as a small class
Unit_14037AA60* sub_000000014037AA60(Game_14037AA60* pGame, Unit_14037AA60* pUnit);   // 0x000000014037AA60
void SUNITMSG_SendUnitToClient(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x00000001403B8700
void sub_00000001403BA610(D2UnitStrc* pUnit, Target_14035EB80* pTarget);   // 0x00000001403BA610
void sub_00000001403DF8D0(D2GameStrc* pGame, D2ActiveRoomStrc* pNewRoom, D2ActiveRoomStrc* pOldRoom, D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403DF8D0

inline int UNITS_GetType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline int UNITS_GetX(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nStaticX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
inline int UNITS_GetY(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nStaticY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}
inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}
__forceinline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    if (pClient->nFlags_510 & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}
__forceinline void ValidateClients(const ClientSpan& tClients)
{
    D2ClientStrc** ppEnd = tClients.end();
    for (D2ClientStrc** ppClient = tClients.begin(); ppClient != ppEnd; ++ppClient)
        D2_ASSERT(*ppClient);
}
inline void SUNITMSG_SendRemoveObject(D2UnitStrc* pUnit, D2ClientStrc* pClient)
{
    sub_00000001403BA610(pUnit, reinterpret_cast<Target_14035EB80*>(pClient));
}

// Tells the clients of a unit's new room about it and those of its old room that it is gone; clients of both hear nothing.
// 0x0000000140375C40
void SUNIT_SynchronizeRoomClients(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom)
{
    if (!sub_000000014027F4D0(reinterpret_cast<Unit*>(pUnit)))
        return;
    D2ActiveRoomStrc* pCurrentRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        pRoom = reinterpret_cast<D2ActiveRoomStrc*>(sub_000000014037AA60(reinterpret_cast<Game_14037AA60*>(pGame), reinterpret_cast<Unit_14037AA60*>(pUnit)));
    if (pRoom && pCurrentRoom == pRoom)
        return;
    const int nUnitType = UNITS_GetType(pUnit);
    if (nUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->pVision = nullptr;

    D2ClientStrc** ppNewClients = nullptr;
    unsigned long long nNewClients = 0;
    if (pCurrentRoom)
    {
        ValidateClients(pCurrentRoom->tClients);
        ppNewClients = pCurrentRoom->tClients.p;
        nNewClients = pCurrentRoom->tClients.n;
    }
    D2ClientStrc** ppOldClients = nullptr;
    unsigned long long nOldClients = 0;
    if (pRoom)
    {
        ValidateClients(pRoom->tClients);
        ppOldClients = pRoom->tClients.p;
        nOldClients = pRoom->tClients.n;
    }

    unsigned long long i = 0;
    unsigned long long j = 0;
    while (i < nNewClients && j < nOldClients)
    {
        D2_ASSERT(ppNewClients);
        D2_ASSERT(ppOldClients);
        D2ClientStrc* pNewClient = ppNewClients[i];
        D2ClientStrc* pOldClient = ppOldClients[j];
        if (pNewClient < pOldClient)
        {
            if (pUnit != CLIENTS_GetPlayerFromClient(pNewClient))
                SUNITMSG_SendUnitToClient(pGame, pUnit, ppNewClients[i]);
            ++i;
        }
        else if (pNewClient > pOldClient)
        {
            if (pUnit != CLIENTS_GetPlayerFromClient(pOldClient))
                SUNITMSG_SendRemoveObject(pUnit, ppOldClients[j]);
            ++j;
        }
        else
        {
            ++i;
            ++j;
        }
    }
    while (i < nNewClients)
    {
        D2_ASSERT(ppNewClients);
        if (pUnit != CLIENTS_GetPlayerFromClient(ppNewClients[i]))
            SUNITMSG_SendUnitToClient(pGame, pUnit, ppNewClients[i]);
        ++i;
    }
    while (j < nOldClients)
    {
        D2_ASSERT(ppOldClients);
        if (pUnit != CLIENTS_GetPlayerFromClient(ppOldClients[j]))
            SUNITMSG_SendRemoveObject(pUnit, ppOldClients[j]);
        ++j;
    }
    if (nUnitType == 0)
        sub_00000001403DF8D0(pGame, pCurrentRoom, pRoom, pUnit, UNITS_GetX(pUnit), UNITS_GetY(pUnit));
    UNITS_GetDynamicPath(pUnit)->dwFlags &= ~2;
}
