// Full primary DrlgLogic.cpp424 AssignCoordListsForGrids, natural Win64 Node56/Grid40.
extern "C" void* memset(void*,int,unsigned long long);
using U64=unsigned long long;
struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};struct Rect{int left,top,right,bottom;};struct Coord{int x,y,width,height;};
struct Node{Rect pBox[2];int bNode,bRoomActive,nIndex;Node*pNext;};struct Info{unsigned flags;int count;Grid indexX,indexY;Node*list;};struct Room{char prefix[0x60];Coord coord;};
struct HeapInit;HeapInit* sub_00000001407D0100(); // 0x00000001407D0100
struct Allocator{virtual void Slot0();virtual void* Alloc(U64,U64);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};extern char g_0000000141D0B100[]; // 0x0000000141D0B100
inline Node* AllocateNode(){sub_00000001407D0100();return static_cast<Node*>(reinterpret_cast<Allocator*>(g_0000000141D0B100)->Alloc(sizeof(Node),16));}
void sub_0000000140301BA0(Grid*,int,int); // 0x0000000140301BA0
void sub_0000000140301530(char*,long long); // 0x0000000140301530
inline U64 Cell(Grid*g,int x,int y){return g->cells[static_cast<long long>(g->rows[y])+x];}
// 0x00000001402E6B40
void sub_00000001402E6B40(Room* pDrlgRoom, Info* coordList)
{
    sub_0000000140301BA0( &coordList->indexY, pDrlgRoom->coord.width + 1, pDrlgRoom->coord.height + 1);
    const int width = pDrlgRoom->coord.width + 1;
    const int height = pDrlgRoom->coord.height + 1;

    for (int nY = 0; nY < height; ++nY)
    {
        for (int nX = 0; nX < width; ++nX)
        {
            const U64 nFlags = Cell(&coordList->indexX, nX, nY);
            const int nIndex = nFlags & 0x0FFFFFFF;

            if (!Cell(&coordList->indexY, nX, nY))
            {
                Node* pRoomCoordList = (Node*)AllocateNode();
                memset(pRoomCoordList, 0, sizeof(Node));

                pRoomCoordList->nIndex = nIndex;
                pRoomCoordList->bNode = (nFlags & 0x20000000) == 0x20000000;
                pRoomCoordList->pNext = coordList->list;

                coordList->list = pRoomCoordList;

                pRoomCoordList->pBox[0].left = nX;
                pRoomCoordList->pBox[0].top = nY;
                int nTmpWidth;
                for (nTmpWidth = nX; nTmpWidth < width; ++nTmpWidth)
                {
                    if (nIndex != (static_cast<int>(Cell(&coordList->indexX, nTmpWidth, nY)) & 0x0FFFFFFF))
                    {
                        break;
                    }

                    if (Cell(&coordList->indexY, nTmpWidth, nY))
                    {
                        break;
                    }
                }
                pRoomCoordList->pBox[0].right = nTmpWidth;

                int bBreak = 0;
                int nTmpHeight;
                for (nTmpHeight = nY; !bBreak && nTmpHeight < height; ++nTmpHeight)
                {
                    for (int i = nX; i < pRoomCoordList->pBox[0].right; ++i)
                    {
                        if (nIndex != (static_cast<int>(Cell(&coordList->indexX, i, nTmpHeight)) & 0x0FFFFFFF) || Cell(&coordList->indexY, i, nTmpHeight))
                        {
                            bBreak = 1;
                            --nTmpHeight;
                            break;
                        }
                    }
                }
                pRoomCoordList->pBox[0].bottom = nTmpHeight;

                for (nTmpHeight = pRoomCoordList->pBox[0].top; nTmpHeight < pRoomCoordList->pBox[0].bottom; ++nTmpHeight)
                {
                    for (int i = pRoomCoordList->pBox[0].left; i < pRoomCoordList->pBox[0].right; ++i)
                    {
                        sub_0000000140301530(reinterpret_cast<char*>(&coordList->indexY.cells[static_cast<long long>(coordList->indexY.rows[nTmpHeight])+i]),reinterpret_cast<long long>(pRoomCoordList));
                    }
                }

                pRoomCoordList->pBox[0].top += pDrlgRoom->coord.y;
                pRoomCoordList->pBox[0].bottom += pDrlgRoom->coord.y;
                pRoomCoordList->pBox[0].left += pDrlgRoom->coord.x;
                pRoomCoordList->pBox[0].right += pDrlgRoom->coord.x;

                pRoomCoordList->pBox[1] = pRoomCoordList->pBox[0];

                if (pRoomCoordList->pBox[1].right >= pDrlgRoom->coord.width + pDrlgRoom->coord.x)
                {
                    pRoomCoordList->pBox[1].right = pDrlgRoom->coord.width + pDrlgRoom->coord.x;
                }

                if (pRoomCoordList->pBox[1].bottom >= pDrlgRoom->coord.y + pDrlgRoom->coord.height)
                {
                    pRoomCoordList->pBox[1].bottom = pDrlgRoom->coord.y + pDrlgRoom->coord.height;
                }

                if (pRoomCoordList->pBox[1].left >= pDrlgRoom->coord.width + pDrlgRoom->coord.x || pRoomCoordList->pBox[1].top >= pDrlgRoom->coord.y + pDrlgRoom->coord.height)
                {
                    pRoomCoordList->pBox[1].left = 0;
                    pRoomCoordList->pBox[1].top = 0;
                    pRoomCoordList->pBox[1].right = 0;
                    pRoomCoordList->pBox[1].bottom = 0;
                }
            }
        }
    }
}
