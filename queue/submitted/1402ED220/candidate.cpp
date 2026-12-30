#include "D2Assert.h"
#include <string.h>
struct StringRange_140311430
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};
struct IEventSink_140311430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140311430* pData);
};
extern char g_0000000141915830[];   // 0x0000000141915830
struct Target_140313930
{
    int nId;                                // 0x00
};
struct UnitEvent
{
    unsigned char type;                    // 0x00
    char pad01[0x17];
    int nSkillId;                              // 0x18
    char pad1C[0x1C];
    UnitEvent* pNext;                       // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char pad004[0x144];
    UnitEvent* pEvents;                     // 0x148
    char pad150[0x10];
    D2UnitStrc* pRoomNext;                // 0x160
};
struct D2LevelStrc
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2RoomExStrc
{
    char pad00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct RoomCoords_1402ED220
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileX;                             // 0x10
    int nTileY;                             // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};
struct Clients_1402ED220
{
    Target_140313930** ppData;              // 0x00
    unsigned long long nSize;               // 0x08

    Target_140313930** begin() const { return ppData; }
    Target_140313930** end() const { return ppData + nSize; }
};
struct D2ActiveRoomStrc
{
    char pad00[0x18];
    D2RoomExStrc* data;                     // 0x18
    char pad20[0x48];
    Clients_1402ED220 tClients;             // 0x68
    char pad78[8];
    RoomCoords_1402ED220 tCoords;           // 0x80
    char padA0[8];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
#pragma pack(push, 1)
struct Packet_1402ED220
{
    unsigned char nHeader;                  // 0x00
    unsigned short nX;                      // 0x01
    unsigned short nY;                      // 0x03
    unsigned char nLevelId;                 // 0x05
};
#pragma pack(pop)
struct D2GameStrc;
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
void sub_000000014036E8E0(D2UnitStrc* pUnit, Target_140313930* pTarget);   // 0x000000014036E8E0
void sub_00000001401F7CC0(D2ActiveRoomStrc* pRoom, Target_140313930* pTarget);   // 0x00000001401F7CC0

inline bool ValidateClients(const D2ActiveRoomStrc* pRoom)
{
    for (Target_140313930* pClient : pRoom->tClients)
    {
        if (!pClient)
            return false;
    }
    return true;
}
inline void GetClients(const D2ActiveRoomStrc* pRoom, Target_140313930*** pppClients, unsigned long long* pCount)
{
    D2_ASSERT(ValidateClients(pRoom));
    *pppClients = pRoom->tClients.ppData;
    *pCount = pRoom->tClients.nSize;
}
inline void DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int type, int nSkillId)
{
    UnitEvent* pEvent = pUnit->pEvents;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == type && (nSkillId == 0 || pEvent->nSkillId == nSkillId))
            sub_00000001402EB5B0(pGame, pEvent);
        pEvent = pNext;
    }
}
inline void DeleteMonsterEvents(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom)
{
    for (D2UnitStrc* pUnit = pRoom->pUnitFirst; pUnit; pUnit = pUnit->pRoomNext)
    {
        switch (pUnit->dwUnitType)
        {
        case 1:
            DeleteEvent(pGame, pUnit, 2, 0);
            DeleteEvent(pGame, pUnit, 3, 0);
        }
    }
}
__forceinline void GetCoords(const D2ActiveRoomStrc* pRoom, RoomCoords_1402ED220* pCoords)
{
    if (!pRoom)
    {
        memset(pCoords, 0, sizeof(*pCoords));
        return;
    }
    memcpy(pCoords, &pRoom->tCoords, sizeof(*pCoords));
}
__forceinline int GetLevelId(const D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
    {
        // non-original: a loop that does nothing; it keeps the two coordinates from being read as one
        for (int nOnce = 1; nOnce; --nOnce)
        {
        }
        return 0;
    }
    return pRoom->data->pLevel->nLevelId;
}
inline void SendPacket(Target_140313930* pTarget, const void* pData, int nSize)
{
    if (!pTarget)
        return;
    sub_00000001403147B0(pTarget);
    StringRange_140311430 tRange = { static_cast<const char*>(pData), static_cast<const char*>(pData) + nSize };
    reinterpret_cast<IEventSink_140311430*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
}
inline void SendRoomLeft(Target_140313930* pTarget, int nLevelId, int nX, int nY)
{
    Packet_1402ED220 tPacket;
    tPacket.nHeader = 8;
    tPacket.nX = static_cast<unsigned short>(nX);
    tPacket.nY = static_cast<unsigned short>(nY);
    tPacket.nLevelId = static_cast<unsigned char>(nLevelId);
    SendPacket(pTarget, &tPacket, sizeof(tPacket));
}

// A client leaves a room: its units go from the client, the monsters stop when nobody is left, and the client is told.
// 0x00000001402ED220
void sub_00000001402ED220(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, Target_140313930* pTarget)
{
    D2_ASSERT(pRoom);
    for (D2UnitStrc* pUnit = pRoom->pUnitFirst; pUnit; pUnit = pUnit->pRoomNext)
        sub_000000014036E8E0(pUnit, pTarget);
    sub_00000001401F7CC0(pRoom, pTarget);
    Target_140313930** ppClients;
    unsigned long long nClients;
    GetClients(pRoom, &ppClients, &nClients);
    if (!nClients)
        DeleteMonsterEvents(pGame, pRoom);
    RoomCoords_1402ED220 tCoords;
    GetCoords(pRoom, &tCoords);
    SendRoomLeft(pTarget, GetLevelId(pRoom), tCoords.nTileX, tCoords.nTileY);
}
