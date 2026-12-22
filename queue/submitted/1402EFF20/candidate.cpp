// Complete primary Maze567 MergeMazeRooms with actual RoomCoord/DrlgRoom170 distance and Drlg798 direction helpers.
using U64=unsigned long long;struct Seed{unsigned low,high;};struct Coord{int x,y,width,height;};struct Preset{int id,picked;void*map;U64 flags;};struct Maze{char prefix[0x18];int merge;};struct Room;struct Level{char prefix[0x10];Room*first;Maze*maze;};struct Orth{Room*room;int direction;char padC[4];int count;char pad14[4];Coord*box;Orth*next;};
struct Room{Orth*orth;char pad8[0x28];Seed seed;char pad38[8];Preset*preset;Room*next;char pad50[0x10];Coord coord;char pad70[0x20];Level*level;};
struct Node_1402C9DD0;
void sub_00000001402C9DD0(Node_1402C9DD0**,char*,int); // 0x00000001402C9DD0
struct Self_1402EFC30;
Self_1402EFC30* sub_00000001402EFC30(Self_1402EFC30* p0);   // 0x00000001402EFC30
// Actual Room begins with link-head pointer. Canonical node-list interface uses that same pointer-prefix.
inline void AddLinks(Room*a,Room*b,int direction){sub_00000001402C9DD0(reinterpret_cast<Node_1402C9DD0**>(a),reinterpret_cast<char*>(b),direction);sub_00000001402C9DD0(reinterpret_cast<Node_1402C9DD0**>(b),reinterpret_cast<char*>(a),(direction-2)&3);}
inline int HasMap(Room*r){return !((r->preset->flags>>1)&1);}
inline unsigned Roll(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=unsigned(n>>32);s->low=unsigned(n);return unsigned(n);}
inline int Distance(Coord* coord1, Coord* coord2, int nMaxDistance, int* pDistanceX, int* pDistanceY)
{
    if (coord1->x < coord2->x)
    {
        *pDistanceX = coord2->x - coord1->width - coord1->x;
    }
    else
    {
        *pDistanceX = coord1->x - coord2->width - coord2->x;
    }

    if (coord1->y < coord2->y)
    {
        *pDistanceY = coord2->y - coord1->height - coord1->y;
    }
    else
    {
        *pDistanceY = coord1->y - coord2->height - coord2->y;
    }

    return *pDistanceX >= nMaxDistance || *pDistanceY >= nMaxDistance;
}
inline int Direction(Coord* coord1, Coord* coord2)
{
    if (coord1->x > coord2->x)
    {
        if (coord1->x == coord2->x + coord2->width)
            return 0;
    }
    else
    {
        if (coord2->x == coord1->x + coord1->width)
            return 2;
    }

    if (coord1->y > coord2->y)
    {
        if (coord1->y == coord2->y + coord2->height)
            return 1;
    }
    else
    {
        if (coord2->y == coord1->y + coord1->height)
            return 3;
    }

    return -1;
}
// 0x00000001402EFF20
void sub_00000001402EFF20(Room* pDrlgRoom)
{
    if (!HasMap(pDrlgRoom))
    {
        return;
    }

    // Equivalent same read snapshots: first-room pointer is captured before maze-record pointer, with no intervening effects.
    Room* firstLocal = pDrlgRoom->level->first;
    Room*& first = firstLocal;
    Maze* maze = pDrlgRoom->level->maze;
    for (Room* room = first; room; room = room->next)
    {
        if (room != pDrlgRoom && HasMap(room))
        {
            int nX = 0;
            int nY = 0;
            if (!Distance(&pDrlgRoom->coord, &room->coord, 1, &nX, &nY) && nX != nY)
            {
                Orth* orth = pDrlgRoom->orth;
                while (orth && orth->room != room)
                {
                    orth = orth->next;
                }

                if (!orth && (int)(Roll(&room->seed) % 1000) < maze->merge)
                {
                    const int nDirection = Direction(&room->coord, &pDrlgRoom->coord);
                    if (nDirection != -1)
                    {
                        AddLinks(room,pDrlgRoom,nDirection);
                        ((Room*)sub_00000001402EFC30((Self_1402EFC30*)room));
                    }
                }
            }
        }
    }
}
