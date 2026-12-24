#include "D2Assert.h"
extern "C" void* memcpy(void*,const void*,unsigned long long);
extern "C" void* memset(void*,int,unsigned long long);
// Complete ordinary object-init46: primaryObjects1447/CanPlace938, D2MOO898, source-anchored Init table141647EF0.
struct D2SeedStrc{unsigned nLowSeed,nHighSeed;};
#pragma pack(push,1)
struct D2DrlgCoordsStrc{int nSubtileX,nSubtileY,nSubtileWidth,nSubtileHeight;int tileX,tileY,tileW,tileH;};struct D2CoordStrc{int nX,nY;};struct D2BoundingBoxStrc{int nLeft,nBottom,nRight,nTop;};

#pragma pack(pop)
struct Room{char gap[0x80];D2DrlgCoordsStrc coords;};struct Control{D2SeedStrc pSeed;};struct Game{char gap[0x21d0];Control*pObjectControl;};struct Unit{int type,index,id;unsigned dwAnimMode;};struct D2ObjInitFnStrc{Game*pGame;Unit*pObject;Room*pRoom;D2SeedStrc*pObjectregion;void*extra;int nX,nY;};
void UNITS_ChangeAnimMode(Unit*,int); // 0x0000000140238380
unsigned short Collision(Room*,D2BoundingBoxStrc*,unsigned); // 0x0000000140263540
// iblis: differs equivalent Room and bounding-box prefixes of canonical gameplay collision API.
struct SpawnArgs_1403E4640{void*game;Room*room;void*owner;int id,enabled,zero,x,y,value;unsigned short flags,unknown;unsigned unknown2;void*extra=nullptr;};
void* Spawn(SpawnArgs_1403E4640*); // 0x00000001403E3D80
inline void* D2GAME_SpawnMonster(Game*g,Room*r,int x,int y,int id,int mode,int value,unsigned short flags){SpawnArgs_1403E4640 a;a.zero=0;a.id=id;a.enabled=mode;a.room=r;a.game=g;a.value=value;a.owner=nullptr;a.flags=flags;a.x=x;a.y=y;return Spawn(&a);}
inline void DUNGEON_GetRoomCoordinates(Room*r,D2DrlgCoordsStrc*c){D2_ASSERT(c);if(!r){memset(c,0,sizeof(*c));return;}memcpy(c,&r->coords,sizeof(*c));}
inline Control* OBJRGN_GetObjectControlFromGame(Game*g,Room*){return g->pObjectControl;}
inline unsigned short COLLISION_CheckMaskWithSizeXY(Room*r,int x,int y,unsigned sx,unsigned sy,unsigned short mask){D2BoundingBoxStrc b;b.nLeft=x-sx/2;b.nRight=b.nLeft+sx-1;b.nBottom=y-sy/2;b.nTop=b.nBottom+sy-1;return Collision(r,&b,mask);}
extern int gnObjectSpawnOffsetsX[8]; // 0x0000000141572030
extern int gnObjectSpawnOffsetsY[8]; // 0x0000000141572050
static inline unsigned int OBJECTS_RollSeed_Inline(D2SeedStrc* pSeed)
{
    const unsigned __int64 nSeed = (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)nSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    return (unsigned int)nSeed;
}

static inline unsigned int OBJECTS_RollLimited_Inline(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }
    if ((nMax - 1) & nMax)
    {
        return OBJECTS_RollSeed_Inline(pSeed) % nMax;
    }
    return OBJECTS_RollSeed_Inline(pSeed) & (nMax - 1);
}

static inline unsigned int OBJECTS_RollSeedHi_Inline(D2SeedStrc* pSeed)
{
    const unsigned __int64 nSeed = (unsigned __int64)pSeed->nHighSeed + (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}

static int __stdcall OBJECTS_CanPlaceObjectWithClearance(Room* pRoom, int nSizeY, D2DrlgCoordsStrc* pDrlgCoords, D2CoordStrc* pCoord, int nSizeX)
{
    if (pDrlgCoords->nSubtileWidth < nSizeX + 2 || pDrlgCoords->nSubtileHeight < nSizeY + 2)
    {
        return 0;
    }

    if ((unsigned short)pCoord->nX > pDrlgCoords->nSubtileX + 1
        && (unsigned short)pCoord->nY > pDrlgCoords->nSubtileY + 1
        && (unsigned short)pCoord->nX < pDrlgCoords->nSubtileX - nSizeX + pDrlgCoords->nSubtileWidth - 2
        && (unsigned short)pCoord->nY < pDrlgCoords->nSubtileY - nSizeY + pDrlgCoords->nSubtileHeight - 2
        && !COLLISION_CheckMaskWithSizeXY(pRoom, pCoord->nX, pCoord->nY, nSizeX + 7, nSizeY + 7, 0xC01)
        && !COLLISION_CheckMaskWithSizeXY(pRoom, pCoord->nX, pCoord->nY, nSizeX, nSizeY, 0x3F11))
    {
        return 1;
    }
    return 0;
}

// 0x00000001403257D0
void __fastcall OBJECTS_InitFunction46_TrappedSoulPlaceHolder(D2ObjInitFnStrc* op)
{
    if(op->pObject && op->pObject->dwAnimMode) return;
    D2DrlgCoordsStrc room;
    DUNGEON_GetRoomCoordinates(op->pRoom,&room);
    Control* control=OBJRGN_GetObjectControlFromGame(op->pGame,op->pRoom);
    int nTries=12;
    int count=30*((room.nSubtileWidth*room.nSubtileHeight)>>7)>>8;
    int distance=5;
    while(count>0) {
        if(nTries<=0) break;
        D2CoordStrc xy;
        xy.nX=room.nSubtileX+OBJECTS_RollLimited_Inline(&control->pSeed,room.nSubtileWidth-4);
        xy.nY=room.nSubtileY+OBJECTS_RollLimited_Inline(&control->pSeed,room.nSubtileHeight-4);
        D2CoordStrc coord;coord.nX=xy.nX;coord.nY=xy.nY;
        if(OBJECTS_CanPlaceObjectWithClearance(op->pRoom,3,&room,&coord,3)==1) {
            unsigned int random=OBJECTS_RollSeedHi_Inline((D2SeedStrc*)op->pObjectregion);
            int monsterId=403;
            if(random&1) monsterId=404;
            if(D2GAME_SpawnMonster(op->pGame,op->pRoom,op->nX,op->nY,monsterId,1,-1,0)) {
                UNITS_ChangeAnimMode(op->pObject,2);--count;
            }
            int spawned=1;
            int placed=1;
            while(!OBJECTS_RollLimited_Inline(&control->pSeed,spawned>>1) && placed) {
                int tries=0;
                placed=0;
                int maximum=3*(count<4 ? 4 : count);
                while(!placed) {
                    if(tries>=maximum) break;
                    int direction=OBJECTS_RollLimited_Inline(&control->pSeed,8);
                    xy.nX+=2*(OBJECTS_RollLimited_Inline(&control->pSeed,distance)+distance)*gnObjectSpawnOffsetsX[direction];
                    xy.nY+=2*(OBJECTS_RollLimited_Inline(&control->pSeed,distance)+distance)*gnObjectSpawnOffsetsY[direction];
                    coord.nX=xy.nX;coord.nY=xy.nY;
                    placed=OBJECTS_CanPlaceObjectWithClearance(op->pRoom,3,&room,&coord,3);
                    ++tries;
                }
                if(placed) {
                    unsigned int random=OBJECTS_RollSeedHi_Inline((D2SeedStrc*)op->pObjectregion);
                    int monsterId=403;
                    if(random&1) monsterId=404;
                    ++spawned;
                    if(D2GAME_SpawnMonster(op->pGame,op->pRoom,xy.nX,xy.nY,monsterId,1,-1,0)) {
                        UNITS_ChangeAnimMode(op->pObject,2);--count;
                    }
                }
            }
        }
        --nTries;
    }
}


