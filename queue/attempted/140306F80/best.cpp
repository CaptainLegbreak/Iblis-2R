// Equivalent low-word packed-field extraction with full modern grid value interface.
inline unsigned Picked(unsigned long long value){return (value>>16)&15;}
// Full supplied DRLG road source; natural Win64 gameplay records.
using U64=unsigned long long;
struct Level; struct Room;
struct Coord {int x,y,width,height;};
struct Grid {int x,y,width,height,flags; U64*cells; int*rows;};
struct Vertex {int x,y; unsigned char direction; unsigned flags; Vertex*next;};
struct Orth {union {Room*room;Level*level;}; int direction,preset,initialized; Coord*box; Orth*next;};
struct Outdoor {unsigned flags; Grid grids[4]; int width,roomDataCount,gridWidth,gridHeight; Vertex*vertex; Vertex*roads[6]; Vertex vertices[24]; int nVertices; Orth*roomData;};
struct Level {char prefix[0x18]; Outdoor*out; int unused20; Coord coord; char gap34[0x1C4]; int id;};
static_assert(sizeof(Grid)==40 && sizeof(Vertex)==24 && sizeof(Outdoor)==0x340,"layout");
struct Origin {char pad[0x24];int x,y;};
struct Input {int x,y;unsigned char direction;};
struct Point {int x,y;};
void sub_0000000140306ED0(Origin*,Input*,Point*); // 0x0000000140306ED0
// Identical actual coordinate prefixes; opaque matched callee, no preservation claim.
inline void Calc(Level*l,Vertex*a,Vertex*b){sub_0000000140306ED0(reinterpret_cast<Origin*>(l),reinterpret_cast<Input*>(a),reinterpret_cast<Point*>(b));}
inline U64 Cell(Grid*g,int x,int y){return g->cells[static_cast<long long>(g->rows[y])+x];}

// 0x0000000140306F80
void sub_0000000140306F80(Level*level)
{
    Outdoor* out = level->out;
    out->nVertices = 0;

    for (Orth* roomData = out->roomData; roomData; roomData = roomData->next)
    {
        Level* pRoomLevel = roomData->level;
        Vertex* pVertex;
        switch (pRoomLevel->id)
        {
        case 1:
            pVertex = &out->vertices[out->nVertices];
            pVertex->direction = roomData->direction;

            switch (roomData->direction)
            {
            case 0:
                pVertex->x = pRoomLevel->coord.x + 59;
                pVertex->y = pRoomLevel->coord.y + 19;
                break;

            case 1:
                pVertex->x = pRoomLevel->coord.x + 29;
                pVertex->y = pRoomLevel->coord.y + 35;
                break;

            case 2:
                pVertex->x = pRoomLevel->coord.x + 4;
                pVertex->y = pRoomLevel->coord.y + 22;
                break;

            case 3:
                pVertex->x = pRoomLevel->coord.x + 29;
                pVertex->y = pRoomLevel->coord.y + 3;
                break;

            default:
                break;
            }

            ++out->nVertices;
            break;

        case 26:
            pVertex = &out->vertices[out->nVertices];
            pVertex->x = pRoomLevel->coord.x + 27;
            pVertex->y = pRoomLevel->coord.y + 13;
            pVertex->direction = 1;
            ++out->nVertices;
            break;
        }
    }

    for (int i = 0; i < out->gridWidth; ++i)
    {
        for (int j = 0; j < out->gridHeight; ++j)
        {
            const int nGrid0Entry = Cell(&out->grids[0], i, j);
            const unsigned nPacked = Cell(&out->grids[2], i, j);

            Vertex* pVertex = &out->vertices[out->nVertices];
            pVertex->x = level->coord.x + 8 * i + 3;
            pVertex->y = level->coord.y + 8 * j + 3;
            pVertex->direction = 4;

            const unsigned nPickedFile = Picked(nPacked);

            switch (nGrid0Entry)
            {
            case 4:
                if (nPickedFile == 3) pVertex->direction = 3;
                break;
            case 5:
                if (nPickedFile == 3) pVertex->direction = 0;
                break;
            case 6:
                if (nPickedFile == 3) pVertex->direction = 1;
                break;
            case 7:
                if (nPickedFile == 3) pVertex->direction = 2;
                break;
            case 24:
                pVertex->direction = 1;
                break;
            case 25:
                pVertex->direction = 0;
                break;
            case 51:
                pVertex->direction = nPickedFile != 0;
                break;
            case 52:
                pVertex->direction = nPickedFile != 0;
                break;
            case 28:
                if (nPickedFile == 1 && i == out->gridWidth - 2) pVertex->direction = 2;
                break;
            default:
                break;
            }

            if (pVertex->direction != 4)
            {
                ++out->nVertices;
            }
        }
    }

    for (int i = 0; i < out->nVertices; ++i)
    {
        Calc(level, &out->vertices[i], &out->vertices[6 + i]);
    }
}
