// FullprimaryGame Items.cpp2706 DropGoldAtCoordinates +exactmatchedGoldInit36EBE0 establishes3slots(game,room,coords).
// Ordinary CreateItemEx remainsOPAQUE; no implementation/downstream inspection or execution.
#include "D2Assert.h"
struct D2SeedStrc{unsigned low,high;};struct Point{int x,y;};
struct D2GameStrc{char gap[0x104];unsigned char difficulty,gap105,version;char gap107[0x1D];int expansion;unsigned short format;};
struct ItemData{char gap[0x18];unsigned flags;};struct D2UnitStrc{int type;char gap4[12];ItemData*data;};
struct Level{char gap[0x1F8];int id;};struct Room2{char gap[0x90];Level*level;};struct D2ActiveRoomStrc{char gap[0x18];Room2*room2;char gap20[0x80];D2SeedStrc seed;};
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
    char _unk0xC4[0x4];
};



static_assert(sizeof(D2ItemDropStrc)==0xC8,"real supported ItemDrop extent");
D2ActiveRoomStrc*COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x14029DA80
D2ActiveRoomStrc*FreeCoordinatesImpl(D2ActiveRoomStrc*,Point*,Point*,int,unsigned,unsigned,int,int,int); // 0x1402ACDB0
// iblis: differs this file's room and coordinate types
D2UnitStrc*sub_000000014032B9C0(D2GameStrc*,D2ItemDropStrc*,int); // 0x14032B9C0
int AreaMonsterLevel(D2GameStrc*,int,int,int); // 0x140334B10
// iblis: differs its result is used here (the monster level of the area)
// Completeknowncaller+primary MonsterLevelInArea establishesordinaryarea-level role; modernGame context andflag version!=1 are actualinputflow, no originalformalnames asserted.
struct Table_1407D2F30;
int sub_00000001407D2F30(const Table_1407D2F30*,unsigned); // 0x1407D2F30
struct Tables{char gap[0x258];Table_1407D2F30*codes;};struct D2DataTablesSlotStrc{Tables*data;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
extern int g_GoldItemId; // 0x141F6CA38
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data;}
inline int LevelId(D2ActiveRoomStrc*r){if(!r)return 0;return r->room2->level->id;}
inline void ClearStore(D2UnitStrc*u){if(u&&u->type==4&&u->data)u->data->flags&=~0x2000u;}
// Non-original semantic DropSpace boundary groups primary local copy inside the source-known nonretaining collision-call lifetime; input coords remains untouched, only real8B buffers.
inline D2ActiveRoomStrc*DropSpace(D2GameStrc*g,D2ActiveRoomStrc*room,Point*input,Point*result){const int size=g->expansion==0?1:3;Point originalValue=*input;Point*original=&originalValue;const int x=original->x+2,y=original->y+3;if(COLLISION_GetRoomBySubTileCoordinates(room,x,y)){result->x=x;result->y=y;}else *result=*original;return FreeCoordinatesImpl(room,result,original,size,0x3E01,0x801,1,50,1);}
// 0x14032C6B0
D2UnitStrc*ITEMS_DropGoldAtCoordinates(D2GameStrc*g,D2ActiveRoomStrc*room,Point*coords){int level=AreaMonsterLevel(g,LevelId(room),g->difficulty,g->version!=1);if(level>1)--level;auto seed=room?&room->seed:nullptr;if(!g_GoldItemId){const int id=sub_00000001407D2F30(GetTables(g->version)->codes,0x20646C67);g_GoldItemId=id<0?0:id;}const Point coords2=*coords;Point original=coords2;const int size=g->expansion==0?1:3;Point result;const int x=coords2.x+2,y=coords2.y+3;if(COLLISION_GetRoomBySubTileCoordinates(room,x,y)){result.x=x;result.y=y;}else result=coords2;auto targetRoom=FreeCoordinatesImpl(room,&result,&original,size,0x3E01,0x801,1,50,1);if(!targetRoom)return nullptr;D2ItemDropStrc drop={};drop.pUnit=nullptr;drop.pSeed=seed;drop.wItemFormat=g->format;drop.pGame=g;drop.nId=g_GoldItemId;drop.nX=result.x;drop.nY=result.y;drop.nSpawnType=3;drop.pRoom=targetRoom;drop.wUnitInitFlags=1;drop.nQuality=0;drop.nItemLvl=level;auto item=sub_000000014032B9C0(g,&drop,0);if(item)ClearStore(item);return item;}
