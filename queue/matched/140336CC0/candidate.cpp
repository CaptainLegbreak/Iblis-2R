#include "D2Assert.h"

struct Level_140336CC0
{
    char gap0x000[0x1F8];
    int id;                                 // 0x1F8
};
struct RoomEx_140336CC0
{
    char gap0x00[0x90];
    Level_140336CC0* level;                           // 0x90
};
struct Room_140336CC0
{
    char gap0x00[0x18];
    RoomEx_140336CC0* ext;                            // 0x18
    char gap0x20[0x60];
    int x, y, w, h;                         // 0x80
};
struct Node_140336CC0
{
    Room_140336CC0* room;                             // 0x00
    int x, y;                               // 0x08
    Node_140336CC0* next;                             // 0x10
};
struct Control_140336CC0
{
    char gap0x000[0x2130];
    Node_140336CC0* first;                            // 0x2130
};
struct Game_140336CC0
{
    char gap0x000[0x106];
    unsigned char version;                  // 0x106
    char gap0x107[0x69];
    unsigned int frame;                     // 0x170
    char gap0x174[0x205C];
    Control_140336CC0* objects;                       // 0x21D0
};
struct Unit
{
    int type;                               // 0x00
    unsigned int classId;                   // 0x04
    int id;                                 // 0x08
    unsigned int mode;                      // 0x0C
};
struct Op_140336CC0
{
    Game_140336CC0* game;                             // 0x00
    Unit* object;                           // 0x08
    Room_140336CC0* room;                             // 0x10
};
struct Record_140336CC0
{
    char gap0x00[0x9C];
    unsigned int frames;                    // 0x9C
    char tail[0xC8];
};

void UNITS_ChangeAnimMode(Unit*, int);   // 0x000000014027F320
Record_140336CC0* sub_000000014029C050(unsigned char, unsigned int);   // 0x000000014029C050
// iblis: differs an object record of the same layout, with only the frame count at 0x9C named
void sub_0000000140336310(Game_140336CC0*, Unit*, int, unsigned int, void*, int, int, int);   // 0x0000000140336310
// iblis: differs the game with only the members this function uses
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct HeapAllocator_140336CC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

inline int Town(Room_140336CC0* r)
{
    if (!r)
        return 0;
    auto id = r->ext->level->id;
    switch (id)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    default:
        return 0;
    }
}

inline bool Contains(Room_140336CC0* r, int x, int y)
{
    return x >= r->x && x < r->x + r->w && y >= r->y && y < r->y + r->h;
}

// Sets up a waypoint: when the game's list holds its room or a point in it, turns the object on, posts its end-of-animation
// event and frees the entry; in a town it is always on.
// 0x0000000140336CC0
void OBJECTS_InitFunction17_Waypoint(Op_140336CC0* p)
{
    auto control = p->game->objects;
    auto version = p->game->version;
    auto node = control->first;
    while (node)
    {
        int nodeX = node->x;
        if (node->room == p->room || (p->room && Contains(p->room, nodeX, node->y)))
        {
            if (!p->object || p->object->mode == 0)
            {
                UNITS_ChangeAnimMode(p->object, 1);
                int classId = -1;
                if (p->object)
                    classId = p->object->classId;
                auto record = sub_000000014029C050(version, classId);
                sub_0000000140336310(p->game, p->object, 1, p->game->frame + (record->frames >> 8), nullptr, 0, 0, 0);
            }
            sub_00000001407D0100();
            reinterpret_cast<HeapAllocator_140336CC0*>((char*)&allocator)->Free(node);
            control->first = nullptr;
            return;
        }
        node = node->next;
    }
    if (Town(p->room))
        UNITS_ChangeAnimMode(p->object, 2);
}
