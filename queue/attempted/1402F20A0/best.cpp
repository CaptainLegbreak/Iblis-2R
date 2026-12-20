// iblis: std:c++17
#include <vcruntime_new.h>
extern "C" void* memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
using U32=unsigned;using U64=unsigned long long;
struct Coord{int nPosX,nPosY,nWidth,nHeight;};struct Seed{U32 low,high;};struct Level;struct Orth{Level*pLevel;int nDirection,bPreset,bInit;Coord*pBox;Orth*pNext;};struct Preset{int id,picked;void*map;U64 flags;};struct Room{Orth*pDrlgOrth;char p[0x38];Preset*preset;Room*pDrlgRoomNext;char q[0x10];Coord pDrlgCoord;};struct Record{char p[8];int nDirection;char q[4];int dwSizeX,dwSizeY;};struct Drlg{char p[0x868];Level*levels;unsigned char nAct;};struct Level{char p[8];int nRooms;char countPad[4];Room*ptRoomFirst;union{Record*pMaze;Record*pPreset;};char q[4];union{Coord pLevelCoords;struct{int nPosX,nPosY,nWidth,nHeight;};};char r[0x184];Level*next;char s[8];Drlg*pDrlg;char t[0x14];Seed pSeed;char z[0xC];int id;};
struct Placement{int from,to,picked,direction;};struct BarracksTable{Placement next[4],forge[4];};
// Exact source-known fixed3-function table: West/North/East search APIs. Kept opaque, no callback-body work.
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
struct FillAllocator{virtual void S0();virtual void* Alloc(U64,U64);virtual void S2();virtual void S3();virtual void Free(void*);};
// 0x00000001402F0440
void sub_00000001402F0440(Level* root,void* unused,Room* preserved){sub_00000001407D0100();auto count=(long long)root->nRooms;auto raw=((FillAllocator*)g_0000000141D0B100)->Alloc(count*sizeof(Room*),8);auto nodes=new(raw)Room*[count]();auto current=root->ptRoomFirst;auto remaining=(long long)root->nRooms;if(remaining>0){for(long long i=0;i<remaining;++i){nodes[i]=current;current=current->pDrlgRoomNext;}auto at=nodes;do{if(*at!=preserved){for(int i=0;i<8;++i){auto found=sub_00000001402F00D0(*at,i,0);if(found){auto data=found->preset;data->flags|=2;data->id=0x344;data->picked=-1;}}}++at;}while(--remaining);}sub_00000001407D0100();if(nodes)((FillAllocator*)g_0000000141D0B100)->Free(nodes);}





Room* sub_00000001402F1530(Level*); // 0x00000001402F1530
Room* sub_00000001402F1320(Level*); // 0x00000001402F1320
extern const Placement g_000000014172F690[2]={ { 837, 853, -1, 2 }, { 838, 854, -1, 0 } }; // 0x000000014172F690
inline void SetPreset(Room*r,int id,int picked){Preset*p=r->preset;p->id=id;p->picked=picked;p->flags|=2;}
// 0x00000001402F20A0
void sub_00000001402F20A0(unsigned char version,Level* pLevel)
{
    if (pLevel->pDrlg->nAct == 4)
    {
        return;
    }

    Level* pChaosSanctum = GetLevel(version,pLevel->pDrlg,108);
    Room* pParentRoom = sub_00000001402F1530(pLevel);
    Fixed(pParentRoom, 3, 852, -1, 1);

    pParentRoom = sub_00000001402F1320(pLevel);
    Room* pBridgeRoomEx1 = Fixed(pParentRoom, 1, 855, -1, 1);
    Room* pBridgeRoomEx2 = sub_00000001402F00D0(pBridgeRoomEx1, 1, 0);
    if (pBridgeRoomEx2)
    {
        SetPreset(pBridgeRoomEx2, 856, -1);
    }

    Room* pBridgeRoomEx3 = sub_00000001402F00D0(pBridgeRoomEx2, 1, 0);
    if (pBridgeRoomEx3)
    {
        SetPreset(pBridgeRoomEx3, 856, -1);
    }

    DRLGROOM_AddOrth(&pBridgeRoomEx3->pDrlgOrth, pChaosSanctum, 1, 0);
    const int nX = pChaosSanctum->nPosX + 2 * pBridgeRoomEx3->pDrlgCoord.nWidth - pBridgeRoomEx3->pDrlgCoord.nPosX;
    const int nY = pChaosSanctum->nPosY + pChaosSanctum->nHeight - pBridgeRoomEx3->pDrlgCoord.nPosY;

    sub_00000001402F15E0(pLevel, &g_000000014172F690[MAZE_RollSeed(&pLevel->pSeed) & 1], 0);
    sub_00000001402F0440(pLevel, reinterpret_cast<void*>(836ull), pBridgeRoomEx3);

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


