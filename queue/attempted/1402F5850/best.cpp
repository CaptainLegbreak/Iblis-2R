// Complete primaryDrlg1632/Outdoors_00674040.cpp52; independently full OutdoorGenerate2F4FB0 known Act3/4 flow.
using U64=unsigned long long;
struct Coord{int nPosX,nPosY,nWidth,nHeight;};struct Level;struct Vertex{int nPosX,nPosY;unsigned char nDirection;unsigned dwFlags;Vertex*pNext;};struct Orth{Level*pLevel;int nDirection,bPreset,bInit;Coord*pBox;Orth*pNext;};struct Grid{char prefix[8];int width,height,count;void*cells;int*rows;};struct Outdoor{unsigned flags;Grid pGrid[4];int width,roomCount,nGridWidth,nGridHeight;Vertex*pVertex;char p[0x278];Orth*pRoomData;};struct Drlg;
struct Level{char p[0x18];Outdoor*pOutdoors;char q[4];union{Coord coord;struct{int nPosX,nPosY,nWidth,nHeight;};};char r[0x194];Drlg*pDrlg;char s[0x28];int eLevelId;};
struct Offset{int nX,nY;};extern const Offset g_0000000141730378[4]={{-4,4},{4,-4},{12,4},{4,12}}; // 0x0000000141730378
int* sub_00000001402CA680(unsigned char,Drlg*,int); // 0x00000001402CA680
// iblis: differs actual3slot datasetbyte/Drlg/id fromexact259190 andcurrentwhole source call; olderopaquecontext/Owner/Data declarations kept as physicalviews only, no callee body claim.
void sub_0000000140301710(Grid*,Vertex*,U64); // 0x0000000140301710
// Actual current caller specializes classic AlterFlagsAlongVertexEdge operation0/alterNext1 inside the ordinarythree-input API; current Grid cells hold64bitmasks, allthree actualslots retained.
inline int DRLGROOM_AreXYInsideCoordinates(Coord*c,int x,int y){if(x<c->nPosX)return 0;if(y<c->nPosY)return 0;if(x>=c->nWidth+c->nPosX)return 0;return y<c->nHeight+c->nPosY;}
inline int Vis(unsigned char version,Level*l,Level*other){int*ids=sub_00000001402CA680(version,l->pDrlg,l->eLevelId);int i=0;for(;i<8;++i){if(ids[i]==other->eLevelId)break;}if(i==8)return 0;return 1<<(i+4);}
inline int DRLGOUTDOORS_GetOutLinkVisFlag(unsigned char version, Level* pLevel, Vertex* pVertex)
{
    int y = pVertex->nPosY;
    Outdoor* pOutdoor = pLevel->pOutdoors;
    int x = pVertex->nPosX;
    int side;
    if (!x)
        side = y == 0;
    else
    {
        int const nMaxX = pOutdoor->nGridWidth - 1;
        if (!y)
            side = (x == nMaxX) + 1;
        else if (x == nMaxX)
            side = (y == pOutdoor->nGridHeight - 1) + 2;
        else if (y == pOutdoor->nGridHeight - 1)
            side = 3;
        else
            return 0;
    }
    int nSubtileX = g_0000000141730378[side].nX + 8 * pVertex->nPosX + pLevel->nPosX;
    int nSubtileY = g_0000000141730378[side].nY + 8 * pVertex->nPosY + pLevel->nPosY;
    for (Orth* pLink = pOutdoor->pRoomData; pLink; pLink = pLink->pNext)
    {
        if (side == pLink->nDirection && DRLGROOM_AreXYInsideCoordinates(pLink->pBox, nSubtileX, nSubtileY))
        {
            if (pLink->bInit)
                return 0;
            return Vis(version,pLevel,pLink->pLevel);
        }
    }
    return 0;
}

// 0x00000001402F5850
void sub_00000001402F5850(unsigned char version,Level* pLevel)
{
    Outdoor* pOutdoors = pLevel->pOutdoors;
    Vertex* pVertex = pOutdoors->pVertex;
    Vertex* pNext = pVertex->pNext;
    do
    {
        if (pVertex->dwFlags & 1)
        {
            int nVisFlag = DRLGOUTDOORS_GetOutLinkVisFlag(version,pLevel,pVertex);
            int nPacked = 2 * (pVertex->nDirection != 0) + 1;
            sub_0000000140301710(&pOutdoors->pGrid[1], pVertex, U64(unsigned(nVisFlag)));
            sub_0000000140301710(&pOutdoors->pGrid[2], pVertex, U64(unsigned(nPacked)));
        }
        pVertex = pNext;
        pNext = pVertex->pNext;
    }
    while (pVertex != pOutdoors->pVertex);
}

