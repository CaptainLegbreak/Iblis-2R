// iblis: std:c++17
#include <vcruntime_new.h>
extern "C" void* memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
using U32=unsigned;using U64=unsigned long long;
struct Coord{int nPosX,nPosY,nWidth,nHeight;};struct Seed{U32 low,high;};struct Level;struct Orth{Level*pLevel;int nDirection,bPreset,bInit;Coord*pBox;Orth*pNext;};struct Preset{int id,picked;void*map;U64 flags;};struct Room{Orth*pDrlgOrth;char p[0x38];Preset*preset;Room*pDrlgRoomNext;char q[0x10];Coord pDrlgCoord;};struct Record{char p[8];int nDirection;char q[4];int dwSizeX,dwSizeY;};struct Drlg{char p[0x868];Level*levels;};struct Level{char p[0x10];Room*ptRoomFirst;union{Record*pMaze;Record*pPreset;};char q[4];union{Coord pLevelCoords;struct{int nPosX,nPosY,nWidth,nHeight;};};char r[0x184];Level*next;char s[8];Drlg*pDrlg;char t[0x14];Seed pSeed;char z[0xC];int id;};
struct Placement{int from,to,picked,direction;};struct BarracksTable{Placement next[4],forge[4];};
extern const BarracksTable g_000000014172FF60={{{ 175, 201, -1, 3 },{ 169, 199, -1, 0 },{ 171, 200, -1, 1 },{ 168, 198, -1, 2 }},{{ 175, 205, -1, 3 },{ 169, 203, -1, 0 },{ 171, 204, -1, 1 },{ 168, 202, -1, 2 }}}; // 0x000000014172FF60
// Exact source-known fixed3-function table: West/North/East search APIs. Kept opaque, no callback-body work.
extern Room*(* const g_0000000141730340[3])(Level*); // 0x0000000141730340
Level* sub_0000000140258560(unsigned char,Drlg*,int); // 0x0000000140258560
Room* sub_00000001402F00D0(Room*,int,int); // 0x00000001402F00D0
Room* sub_00000001402EFC30(Room*); // 0x00000001402EFC30
void sub_00000001402F15E0(Level*,const Placement*,int*); // 0x00000001402F15E0
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
struct Allocator{virtual void S0();virtual void* Alloc(U64,unsigned);};
extern char g_0000000141D0B100[]; // 0x0000000141D0B100
inline Level* GetLevel(unsigned char v,Drlg*d,int id){for(Level*l=d->levels;l;l=l->next)if(l->id==id)return l;return sub_0000000140258560(v,d,id);}
inline U32 MAZE_RollSeed(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=U32(n>>32);s->low=U32(n);return U32(n);}
inline Room* Fixed(Room*r,int direction,int id,int picked,int reset){Room*n=sub_00000001402F00D0(r,direction,0);if(n){sub_00000001402EFC30(r);n->preset->flags|=2;n->preset->id=id;n->preset->picked=picked;}return n;}
__forceinline int DRLGROOM_CompareOrths(Orth* pDrlgOrth1, Orth* pDrlgOrth2)
{
    if (pDrlgOrth1->nDirection > pDrlgOrth2->nDirection)
    {
        return 1;
    }

    if (pDrlgOrth1->nDirection == pDrlgOrth2->nDirection)
    {
        switch (pDrlgOrth2->nDirection)
        {
        case 0:
            if (pDrlgOrth1->pBox->nPosY > pDrlgOrth2->pBox->nPosY)
            {
                return 1;
            }
            break;

        case 1:
            if (pDrlgOrth1->pBox->nPosX < pDrlgOrth2->pBox->nPosX)
            {
                return 1;
            }
            break;

        case 2:
            if (pDrlgOrth1->pBox->nPosY < pDrlgOrth2->pBox->nPosY)
            {
                return 1;
            }
            break;

        case 3:
            if (pDrlgOrth1->pBox->nPosX > pDrlgOrth2->pBox->nPosX)
            {
                return 1;
            }
            break;
        }
    }

    return 0;
}

__forceinline void DRLGROOM_InsertOrthSorted(Orth** ppDrlgOrth, Orth* pNew)
{
    if (!*ppDrlgOrth)
    {
        *ppDrlgOrth = pNew;
        return;
    }

    Orth* pNext = (*ppDrlgOrth)->pNext;
    Orth* pPrevious = *ppDrlgOrth;
    if (!pNext)
    {
        if (DRLGROOM_CompareOrths(pPrevious, pNew))
        {
            pNew->pNext = *ppDrlgOrth;
            *ppDrlgOrth = pNew;
            return;
        }
    }
    else
    {
        do
        {
            if (DRLGROOM_CompareOrths(pNext, pNew))
            {
                break;
            }

            pPrevious = pNext;
            pNext = pNext->pNext;
        }
        while (pNext);
    }

    pNew->pNext = pNext;
    pPrevious->pNext = pNew;
}

inline void DRLG_GetMinAndMaxCoordinatesFromLevel(Level* pLevel, int* pTileMinX, int* pTileMinY, int* pTileMaxX, int* pTileMaxY)
{
    Room* pDrlgRoom = pLevel->ptRoomFirst;
    const Coord* pDrlgCoord = &pDrlgRoom->pDrlgCoord;

    *pTileMinX = pDrlgCoord->nPosX;
    *pTileMinY = pDrlgCoord->nPosY;
    *pTileMaxX = pDrlgCoord->nPosX + pDrlgCoord->nWidth;
    *pTileMaxY = pDrlgCoord->nPosY + pDrlgCoord->nHeight;

    while (pDrlgRoom)
    {
        if (pDrlgRoom->pDrlgCoord.nPosX + pDrlgRoom->pDrlgCoord.nWidth > *pTileMaxX)
        {
            *pTileMaxX = pDrlgRoom->pDrlgCoord.nPosX + pDrlgRoom->pDrlgCoord.nWidth;
        }

        if (pDrlgRoom->pDrlgCoord.nPosX < *pTileMinX)
        {
            *pTileMinX = pDrlgRoom->pDrlgCoord.nPosX;
        }

        if (pDrlgRoom->pDrlgCoord.nPosY + pDrlgRoom->pDrlgCoord.nHeight > *pTileMaxY)
        {
            *pTileMaxY = pDrlgRoom->pDrlgCoord.nPosY + pDrlgRoom->pDrlgCoord.nHeight;
        }

        if (pDrlgRoom->pDrlgCoord.nPosY < *pTileMinY)
        {
            *pTileMinY = pDrlgRoom->pDrlgCoord.nPosY;
        }

        pDrlgRoom = pDrlgRoom->pDrlgRoomNext;
    }
}

__forceinline void DRLGROOM_AddOrth(Orth**head,Level*l,int direction,int preset){sub_00000001407D0100();Orth*n=(Orth*)((Allocator*)g_0000000141D0B100)->Alloc(sizeof(Orth),16);memset(n,0,sizeof(*n));n->pLevel=l;n->nDirection=direction;n->bPreset=preset;n->bInit=0;n->pBox=&l->pLevelCoords;DRLGROOM_InsertOrthSorted(head,n);}
// 0x00000001402F1BE0
void sub_00000001402F1BE0(unsigned char version,Level* pLevel)
{
    Level* pOuterCloisterLevel = GetLevel(version,pLevel->pDrlg,27);
    int nDirection = pOuterCloisterLevel->pPreset->nDirection;
    Room* pDrlgRoom = g_0000000141730340[nDirection](pLevel);
    int nX = pOuterCloisterLevel->nPosX;
    Record* pMaze = pLevel->pMaze;
    int nY = pOuterCloisterLevel->nPosY;
    Room* pBarracksRoomEx = 0;

    switch (nDirection)
    {
    case 0:
        pBarracksRoomEx = Fixed(pDrlgRoom, 2, 167, 0, 1);
        DRLGROOM_AddOrth(&pBarracksRoomEx->pDrlgOrth, pOuterCloisterLevel, 2, 0);
        nX -= pBarracksRoomEx->pDrlgCoord.nPosX + pMaze->dwSizeX;
        nY += pOuterCloisterLevel->nHeight / 2 - pBarracksRoomEx->pDrlgCoord.nPosY;
        break;

    case 1:
        pBarracksRoomEx = Fixed(pDrlgRoom, 3, 167, 1, 1);
        DRLGROOM_AddOrth(&pBarracksRoomEx->pDrlgOrth, pOuterCloisterLevel, 3, 0);
        nX += pOuterCloisterLevel->nWidth / 2 - pBarracksRoomEx->pDrlgCoord.nPosX - 6;
        nY -= pBarracksRoomEx->pDrlgCoord.nPosY + pMaze->dwSizeY;
        break;

    case 2:
        pBarracksRoomEx = Fixed(pDrlgRoom, 0, 167, 2, 1);
        DRLGROOM_AddOrth(&pBarracksRoomEx->pDrlgOrth, pOuterCloisterLevel, 0, 0);
        nX += pOuterCloisterLevel->nWidth - pBarracksRoomEx->pDrlgCoord.nPosX;
        nY += pOuterCloisterLevel->nHeight / 2 - pBarracksRoomEx->pDrlgCoord.nPosY + 1;
        break;

    default:
        break;
    }

    if (MAZE_RollSeed(&pLevel->pSeed) & 1)
    {
        sub_00000001402F15E0(pLevel, &g_000000014172FF60.next[nDirection], &nDirection);
        sub_00000001402F15E0(pLevel, &g_000000014172FF60.forge[nDirection], &nDirection);
    }
    else
    {
        sub_00000001402F15E0(pLevel, &g_000000014172FF60.forge[nDirection], &nDirection);
        sub_00000001402F15E0(pLevel, &g_000000014172FF60.next[nDirection], &nDirection);
    }

    for (Room* pRoom = pLevel->ptRoomFirst; pRoom; pRoom = pRoom->pDrlgRoomNext)
    {
        pRoom->pDrlgCoord.nPosX += nX;
        pRoom->pDrlgCoord.nPosY += nY;
    }

    int nTileMinX = 0;
    int nTileMinY = 0;
    int nTileMaxX = 0;
    int nTileMaxY = 0;
    DRLG_GetMinAndMaxCoordinatesFromLevel(pLevel, &nTileMinX, &nTileMinY, &nTileMaxX, &nTileMaxY);
    pLevel->nPosX = nTileMinX;
    pLevel->nPosY = nTileMinY;
    pLevel->nWidth = nTileMaxX - nTileMinX;
    pLevel->nHeight = nTileMaxY - nTileMinY;
}


