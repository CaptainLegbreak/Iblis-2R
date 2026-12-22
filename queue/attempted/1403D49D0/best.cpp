#include <string.h>
struct D2ActiveRoomStrc;
struct D2GameStrc;
struct D2UnitStrc;

// Non-original partial quest action payload: observed fields and trailing null pointer.
struct SpawnArgs_140430680{void* game;D2ActiveRoomStrc* room;void* owner;int id,enabled,zero,x,y,value;unsigned short flags;unsigned short unknown;unsigned unknown2;void* extra;};
void* sub_000000014042FF30(SpawnArgs_140430680*); // 0x000000014042FF30

int sub_000000014035FAB0(void* pGame, D2ActiveRoomStrc* pRoom, void* pOwner, int nId, int* pX, int* pY, int nMode);   // 0x000000014035FAB0
void sub_00000001403D4440(void* pGame, void* pUnit);   // 0x00000001403D4440

// Spawns a monster at (x, y), or at a free spot in the room when both are 0; without an owner a failed spawn is
// tried once more with mode 5. The new unit is then registered.
// 0x00000001403D49D0
void* sub_00000001403D49D0(void* pGame, D2ActiveRoomStrc* pRoom, void* pOwner, int nX, int nY, int nId, int nMode,
    unsigned short nFlags)
{
    int x = nX;
    int y = nY;
    if (!x && !y)
    {
        if (!sub_000000014035FAB0(pGame, pRoom, pOwner, nId, &nX, &nY, nMode))
            return nullptr;
        x = nX;
        y = nY;
    }
    unsigned short nSpawnFlags = nFlags | 0x140;
    SpawnArgs_140430680 tArgs;
    tArgs.enabled = 1;
    tArgs.zero = 0;
    tArgs.id = nId;
    tArgs.room = pRoom;
    tArgs.value = -1;
    tArgs.game = pGame;
    tArgs.flags = nSpawnFlags;
    tArgs.x = x;
    tArgs.y = y;
    tArgs.extra = nullptr;
    void* pUnit;
    if (pOwner)
    {
        memcpy(&tArgs.owner, &pOwner, sizeof(pOwner));
        pUnit = sub_000000014042FF30(&tArgs);
    }
    else
    {
        tArgs.owner = nullptr;
        pUnit = sub_000000014042FF30(&tArgs);
        if (!pUnit)
        {
            tArgs.id = nId;
            tArgs.extra = nullptr;
            tArgs.enabled = 1;
            tArgs.zero = 0;
            tArgs.room = pRoom;
            tArgs.value = 5;
            tArgs.game = pGame;
            tArgs.owner = nullptr;
            tArgs.flags = nSpawnFlags;
            tArgs.x = x;
            tArgs.y = y;
            pUnit = sub_000000014042FF30(&tArgs);
        }
    }
    if (pUnit)
        sub_00000001403D4440(pGame, pUnit);
    return pUnit;
}
