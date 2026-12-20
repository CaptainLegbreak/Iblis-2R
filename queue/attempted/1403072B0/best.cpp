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
const int gnOutdoorScanXOffsets[4]={-1,0,0,1}; // 0x00000001417314D0
const int gnOutdoorScanYOffsets[4]={0,1,-1,0}; // 0x00000001417314C0
inline int DRLGOUTDOORS_TestGridCellSpawnValid(Level*l,int x,int y){return !(Cell(&l->out->grids[2],x,y)&0x1B81);}
inline void DRLGOUTWILD_FindBridgeInColumn(Level*l,int x,int*px,int*py){Outdoor*out=l->out;for(int y=1;y<out->gridWidth-1;++y){const int entry=Cell(&out->grids[0],x,y);const U64 packed=Cell(&out->grids[2],x,y);const U64 picked=(packed>>16)&15;if(entry==28&&picked==1){*px=x;*py=y;return;}}*px=-1;*py=-1;}
inline void DRLGOUTWILD_GetBridgeCoords(Level*l,int*x,int*y){DRLGOUTWILD_FindBridgeInColumn(l,l->out->gridWidth/2-1,x,y);}

// 0x00000001403072B0
void sub_00000001403072B0(Level*level)
{
    Outdoor* out = level->out;
    int nX = -1;
    int nY = -1;

    if (out->flags & 0x10 && (DRLGOUTWILD_GetBridgeCoords(level, &nX, &nY), nX != -1))
    {
        const int nPosX = level->coord.x + 8 * nX + 3;
        const int nPosY = level->coord.y + 8 * nY + 3;

        for (int i = 0; i < out->nVertices; ++i)
        {
            if (out->vertices[i].x > nPosX)
            {
                out->vertices[18 + i].x = nPosX + 8;
                out->vertices[18 + i].direction = 0;
                out->vertices[18 + i].y = nPosY;
            }
            else
            {
                out->vertices[18 + i].x = nPosX;
                out->vertices[18 + i].direction = 2;
                out->vertices[18 + i].y = nPosY;
            }
        }
    }
    else
    {
        const int* pnCount = &out->nVertices;
        for (int i = 0; i < *pnCount; ++i)
        {
            if (!i)
            {
                int nPosX = 0;
                int nPosY = 0;
                int j = 0;
                if (*pnCount == 1)
                {
                    nPosX = out->gridWidth / 2;
                    nPosY = out->gridHeight / 2;
                }
                else
                {
                    for (int m = 0; m < *pnCount; ++m)
                    {
                        nPosX += out->vertices[m].x - level->coord.x;
                        nPosY += out->vertices[m].y - level->coord.y;
                    }
                    nPosX /= 8 * out->nVertices;
                    nPosY /= 8 * out->nVertices;
                }
                int bBreak = 0;
                for (; j < 8; ++j)
                {
                    if (bBreak)
                    {
                        break;
                    }

                    for (int k = 0; k < 4; ++k)
                    {
                        nX = nPosX + j * gnOutdoorScanXOffsets[k];
                        nY = nPosY + j * gnOutdoorScanYOffsets[k];

                        if (nX >= 0 && nX < out->gridWidth && nY >= 0 && nY < out->gridHeight)
                        {
                            if (DRLGOUTDOORS_TestGridCellSpawnValid(level, nX, nY))
                            {
                                bBreak = 1;
                                break;
                            }
                        }
                    }
                }

                out->vertices[18].x = level->coord.x + 8 * nX + 3;
                out->vertices[18].y = level->coord.y + 8 * nY + 3;
                out->vertices[18].direction = 4;
            }
            else
            {
                out->vertices[18 + i].x = out->vertices[18].x;
                out->vertices[18 + i].y = out->vertices[18].y;
                out->vertices[18 + i].direction = 4;
            }
        }
    }

    for (int i = 0; i < out->nVertices; ++i)
    {
        Calc(level, &out->vertices[18 + i], &out->vertices[12 + i]);
    }
}
