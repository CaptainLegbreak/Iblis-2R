#include "D2Assert.h"
struct Unit { int type, index, id; unsigned mode; char gap10[0x28]; void* path; char gap40[0x120]; Unit* roomNext; };
struct Room { char gap0[0xA8]; Unit* units; };
struct Coord { int x, y; };
Room* UNITS_GetRoom(Unit*);                  // 0x000000014027EBF0
void sub_000000014027F320(Unit*, int);       // 0x000000014027F320
void sub_000000014027E980(Unit*);            // 0x000000014027E980

inline void GetCoords(Unit* u, Coord* c) { D2_ASSERT(u); switch (u->type) { case 2: case 4: case 5: *c = *(Coord*)((char*)u->path + 0x10); break; default: if (u->path) { c->x = *(unsigned short*)((char*)u->path + 2); c->y = *(unsigned short*)((char*)u->path + 6); } else { c->x = 0; c->y = 0; } break; } }

// Finds the object of the given class standing on the unit's tile in its room, sets it to mode 2 and refreshes it.
// 0x0000000140399920
void sub_0000000140399920(Unit* pUnit, int nClassId)
{
    Room* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return;
    Unit* pNext;
    for (Unit* pObject = pRoom->units; pObject; pObject = pNext)
    {
        pNext = pObject->roomNext;
        if (pObject->type == 2 && pObject->index == nClassId)
        {
            Coord tObject, tUnit;
            GetCoords(pObject, &tObject);
            GetCoords(pUnit, &tUnit);
            if (tObject.x == tUnit.x && tObject.y == tUnit.y)
            {
                sub_000000014027F320(pObject, 2);
                sub_000000014027E980(pObject);
                return;
            }
        }
    }
}
