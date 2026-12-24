// Source: DrlgActivate.cpp: walks the rooms near a room, recursing three status levels deep, and runs the status
// callback on each near room that reaches the level and has no lower-level references yet, then counts the
// reference at this level.
typedef unsigned long long U64;
struct Room;
struct RoomArray { Room** data; U64 count; };
struct Room
{
    char pad0[0x10];
    RoomArray near;                  // 0x10
    char pad20[0x08];
    unsigned short statusRefs[4];    // 0x28
    char pad30[0x40];
    unsigned char status;            // 0x70
};
void sub_0000000140280F00(unsigned char, Room*);   // 0x140280F00

typedef void (*RoomStatusFn)(unsigned char, Room*);
extern RoomStatusFn const g_000000014156F828[];    // 0x000000014156F828

inline void Visit_14027FD50(unsigned char version, Room* nearRoom, U64 level)
{
    if (nearRoom->status >= level)
    {
        U64 j = 0;
        for (; j <= level; ++j)
            if (nearRoom->statusRefs[j])
                break;
        if (j > level)
            g_000000014156F828[level](version, nearRoom);
    }
    ++nearRoom->statusRefs[level];
}

// 0x000000014027FD50
void sub_000000014027FD50(unsigned char version, Room* room, unsigned char level)
{
    if (!room->near.count)
        sub_0000000140280F00(version, room);
    if (level < 3)
    {
        for (U64 i = 0; i < room->near.count; ++i)
        {
            Room* nearRoom = room->near.data[i];
            sub_000000014027FD50(version, nearRoom, level + 1);
            Visit_14027FD50(version, nearRoom, level);
        }
    }
    else
    {
        for (U64 i = 0; i < room->near.count; ++i)
            Visit_14027FD50(version, room->near.data[i], level);
    }
}
