// 2r-l39k: best source for 0x1403AD180, compiled on build 95032 (another version of the function there); only the addresses were moved.
// Runs a unit's operate function from its record (1 to 52) unless the unit or its owner is in a town, or a missile
// says so; when that runs or the function answers 2, every client that sees the unit is sent packet 0x86 with its id.
#include "D2Assert.h"

struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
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
extern char g_0000000141915830[];   // 0x0000000141915830

struct D2UnitStrc;
struct Owner_1403AF910;
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x624];
    D2ClientStrc* pListNext;                // 0x628
};
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x31];
    D2ClientStrc* pClientList;              // 0x138
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x000
    unsigned short nX;                      // 0x002
    unsigned short nOffsetY;                // 0x004
    unsigned short nY;                      // 0x006
};
struct D2StaticPathStrc
{
    char p000[0x10];
    int dwPosX;                             // 0x010
    int dwPosY;                             // 0x014
};
struct D2MissileDataStrc
{
    char p000[0x50];
    char aUnk50[8];                         // 0x050
    unsigned char nUnk58;                   // 0x058
};
struct D2LevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2RoomExStrc
{
    char p000[0x90];
    D2LevelStrc* pLevel;                    // 0x090
};
struct D2ActiveRoomStrc
{
    char p000[0x18];
    D2RoomExStrc* data;                     // 0x018
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    union { D2MissileDataStrc* pMissileData; void* pData; };   // 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };   // 0x038
    char p040[0xA8];
    int nOwnerType;                         // 0x0E8
    int nOwnerId;                        // 0x0EC
    char p0F0[0x38];
    unsigned int secondaryFlags;                  // 0x128
};
struct Record_1400C5F30
{
    char p00[0x25];
    unsigned char nHitFlags;                // 0x25
    char p26[0x6];
    short nOperateFn;                       // 0x2C
};
#pragma pack(push, 1)
struct D2GSPacketSrv86_1403AD180
{
    unsigned char nHeader;                  // 0x00
    int nUnitGUID;                          // 0x01
};
#pragma pack(pop)

typedef int (*OperateFn_1403AD180)(D2GameStrc* pGame, D2UnitStrc* pUnit);
extern OperateFn_1403AD180 const g_0000000141573970[];   // 0x0000000141573970

Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nClassId);   // 0x00000001400C5F30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
bool sub_00000001403ACD70(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403ACD70
bool sub_00000001403AF910(Owner_1403AF910* pClient, D2UnitStrc* pUnit);   // 0x00000001403AF910
void sub_00000001403147B0(D2ClientStrc* pClient);   // 0x00000001403147B0
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}
__forceinline bool IsTownLevel(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}
__forceinline bool IsInTown(D2ActiveRoomStrc* pRoom)
{
    return IsTownLevel(pRoom->data->pLevel->nLevelId);
}
template<class T>
inline void D2GAME_SendPacket(D2ClientStrc* pClient, const T& tPacket)
{
    if (!pClient)
        return;
    sub_00000001403147B0(pClient);
    StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}


inline D2UnitStrc* OwnerOf(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}
inline void CheckOwner(unsigned char nFlags, D2UnitStrc* pUnit, int* pbInTown)
{
    if ((nFlags & 8) && pUnit)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        if (pRoom && IsInTown(pRoom))
            *pbInTown = 1;
    }
}

struct TownFlag { int bInTown = 0; };
// The unit parameter as a one-member class: only this keeps the room in rsi and the town flag in rdi, as in the original.
struct UnitRef { D2UnitStrc* pUnit; __forceinline UnitRef(D2UnitStrc* p) : pUnit(p) {} };
// 0x00000001403AD180
void sub_00000001403AD180(D2GameStrc* pGame, UnitRef tUnit)
{
    D2UnitStrc* const& pUnit = tUnit.pUnit;
    Record_1400C5F30* pRecord = sub_00000001400C5F30(pGame->nItemsTxtVersion, !pUnit ? 0xFFFFFFFF : (unsigned)pUnit->dwClassId);
    if (!pRecord || pRecord->nOperateFn < 1 || pRecord->nOperateFn > 52)
        return;

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        pRoom = COLLISION_GetRoomBySubTileCoordinates(nullptr, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit));
    TownFlag tFlag;
    CheckOwner(pRecord->nHitFlags, OwnerOf(pGame, pUnit), &tFlag.bInTown);
    const int& bOwnerInTown = tFlag.bInTown;
    if (!(pUnit && pUnit->dwUnitType == 3 && pUnit->pMissileData && pUnit->pMissileData->nUnk58 && pUnit->pMissileData->aUnk50 && sub_00000001403ACD70(pGame, pUnit))
        && !bOwnerInTown
        && ((pRecord->nHitFlags & 4) || !pRoom || !IsInTown(pRoom)))
    {
        const OperateFn_1403AD180 pfnOperate = g_0000000141573970[pRecord->nOperateFn];
        if (pfnOperate(pGame, pUnit) != 2)
            return;
    }

    for (D2ClientStrc* pClient = pGame->pClientList, *pNext = pClient ? pClient->pListNext : nullptr; pClient; pClient = pNext, pNext = pClient ? pClient->pListNext : nullptr)
    {
        if (sub_00000001403AF910(reinterpret_cast<Owner_1403AF910*>(pClient), pUnit))
        {
            D2GSPacketSrv86_1403AD180 tPacket;
            tPacket.nHeader = 0x86;
            tPacket.nUnitGUID = UNITS_GetUnitId(pUnit);
            D2GAME_SendPacket(pClient, tPacket);
        }
    }
    Remove(pGame, pUnit);
}
