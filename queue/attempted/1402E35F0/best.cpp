#include "D2Assert.h"
extern "C" void* memset(void*,int,unsigned long long);
#pragma intrinsic(memset)

// After Iblis-Codex's ITEMS_DropRandomItemNearCoordinates (1.14d 0x00559130, Source/D2Game/ITEMS/Items.cpp), with
// the drop space and item drop record as in queue/matched/1402E5A60.

struct D2SeedStrc { unsigned int nLow, nHigh; };
struct D2CoordStrc { int nX, nY; };
struct D2LevelStrc { char _unk0x000[0x1F8]; int nLevelId; };
struct D2DrlgRoomStrc { char _unk0x00[0x90]; D2LevelStrc* pLevel; };
struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18 (the room's drlg room)
    char _unk0x20[0xA0 - 0x20];
    D2SeedStrc tSeed;                       // 0xA0
};
struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nSlot;                    // 0x104 (the difficulty)
    char _unk0x105;
    unsigned char nVersion;                 // 0x106
    char _unk0x107[0x124 - 0x107];
    int bExpansion;                         // 0x124
    unsigned short wItemFormat;             // 0x128
};
struct D2UnitStrc;

struct D2ItemDropStrc
{
    D2UnitStrc* pUnit;                               // +0x00
    D2SeedStrc* pSeed;                               // +0x08
    D2GameStrc* pGame;                               // +0x10
    int nItemLvl;                                    // +0x18
    char _unk0x1C[0x4];
    int nId;                                         // +0x20
    int nSpawnType;                                  // +0x24
    int nX;                                          // +0x28
    int nY;                                          // +0x2C
    D2ActiveRoomStrc* pRoom;                         // +0x30
    unsigned short wUnitInitFlags;                   // +0x38
    unsigned short wItemFormat;                      // +0x3A
    int bForce;                                      // +0x3C
    int nQuality;                                    // +0x40
    int nQuantity;                                   // +0x44
    int nMinDur;                                     // +0x48
    int nMaxDur;                                     // +0x4C
    int nItemIndex;                                  // +0x50
    unsigned int dwFlags1;                           // +0x54
    unsigned int dwSeed;                             // +0x58
    unsigned int dwItemSeed;                         // +0x5C
    unsigned char eEarLvl;                           // +0x60
    char _unk0x61[0x7];
    char szName[61];                                 // +0x68
    char _unk0xA5[0x1B];
    unsigned int dwFlags2;                           // +0xC0
    // Natural four-byte tail padding follows the source DWORDflags2.
};


// Canonical registry's oldvoid spelling omits the EAX level result consumed by
// two independently matched callers32C4B0/32D690 and this full primary role.
// iblis: differs actual level result is consumed asINT; difficulty is passed as fullINT as these callers, same four source slots.
int sub_00000001402EB4E0(D2GameStrc*,int,int,int); // 0x00000001402EB4E0
int sub_00000001402DDD30(D2GameStrc*,D2SeedStrc*,int,int,int); // 0x00000001402DDD30
D2ActiveRoomStrc*COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x0000000140255D60
D2ActiveRoomStrc*FreeCoordinatesImpl(D2ActiveRoomStrc*,D2CoordStrc*,D2CoordStrc*,int,unsigned,unsigned,int,int,int); // 0x0000000140265040
D2UnitStrc*sub_00000001402E2660(D2GameStrc*,D2ItemDropStrc*,int); // 0x00000001402E2660
// Existing source-known ordinary CreateItemEx kept entirely opaque; no private
// chain, protected dependency or loader implementation inspected/included.
__forceinline int LevelId(D2ActiveRoomStrc*r){if(!r)return 0;return r->data->pLevel->nLevelId;}
// Complete primaryItems2772..2810 plus exact32C4B0 modernplacement contract.
// Parent's original six slots retained; current selector defaults -1/0 are
// embedded locally, so source input4/5 are truly unused in this retail wrapper.
// 0x00000001402E35F0
D2UnitStrc*ITEMS_DropArmor(D2GameStrc*g,D2ActiveRoomStrc*r,D2CoordStrc*position,int itemType,int ignoreRarity,D2UnitStrc*unit){
 int level=sub_00000001402EB4E0(g,LevelId(r),g->nSlot,g->nVersion!=1);if(level>1)--level;
 auto seed=r?&r->tSeed:nullptr;int id=sub_00000001402DDD30(g,seed,level,-1,0);if(id<0)return nullptr;
 const int size=g->bExpansion==0?1:3;
 const D2CoordStrc initial=*position;D2CoordStrc original=initial;D2CoordStrc result;
 int x=(int)((unsigned)initial.nX+2u),y=(int)((unsigned)initial.nY+3u);
 if(COLLISION_GetRoomBySubTileCoordinates(r,x,y)){result.nX=x;result.nY=y;}else result=initial;
 auto target=FreeCoordinatesImpl(r,&result,&original,size,0x3E01,0x801,1,50,1);if(!target)return nullptr;
 D2ItemDropStrc drop;memset(&drop,0,sizeof(drop));drop.pUnit=unit;drop.pSeed=seed;drop.wItemFormat=g->wItemFormat;drop.dwFlags2|=0x40;drop.pGame=g;drop.nId=id;drop.nX=result.nX;drop.nY=result.nY;drop.nSpawnType=3;drop.pRoom=target;drop.wUnitInitFlags=1;drop.nQuality=0;drop.nItemLvl=level;
 return sub_00000001402E2660(g,&drop,0);
}
