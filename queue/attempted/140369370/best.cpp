#include "D2Assert.h"
struct D2SeedStrc{unsigned low,high;};struct Point{int x,y;};struct Path{unsigned short p0,x,p4,y;char gap8[8];Point coords;};struct D2UnitStrc{int type,cls,id,mode;char gap10[0x18];D2SeedStrc seed;char gap30[8];Path*path;char gap40[0xD8];unsigned dropCode;};struct D2GameStrc{char gap[0x106];unsigned char version;char gap107[0x1D];int expansion;unsigned short format;};struct D2ActiveRoomStrc;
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


static_assert(sizeof(D2ItemDropStrc)==0xC8,"actual supported itemdrop extent");
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
// iblis: differs equivalent actual Unit/Room identity, consumed prefix.
int sub_00000001402E43E0(D2UnitStrc*,int); // 0x1402E43E0
// Source-known extracted unit-drop-level computation, actual second0 preserved.
int sub_00000001402DE460(D2GameStrc*,D2SeedStrc*,int,int,int,int); // 0x1402DE460
// Full primary SelectRandomDropItemId role, observed type-1 and all six inputs retained.
D2ActiveRoomStrc*sub_0000000140255D60(D2ActiveRoomStrc*,int,int); // 0x140255D60
// iblis: differs same actual Room identity.
D2ActiveRoomStrc*FreeCoordinatesImpl(D2ActiveRoomStrc*,Point*,Point*,int,unsigned,unsigned,int,int,int); // 0x140265040
// iblis: differs equivalent actual Room and eight-byte coordinate identities, all nine physical slots.
// Complete source FindFreeCoordsWithField role, all current nine inputs preserved.
D2UnitStrc*sub_00000001402E2660(D2GameStrc*,D2ItemDropStrc*,int); // 0x1402E2660
// SOURCE-KNOWN OPAQUE CreateItemEx API. No body or downstream inspection/reconstruction/execution.
int sub_0000000140761FF0(void*,unsigned); // 0x140761FF0
// iblis: differs equivalent actual opaque read-only linker table identity.
// Primary item-code linker integer lookup role, no runtime body model.
struct Tables{char gap[0x258];void*itemCodes;};struct Slot{Tables*t;void*unused;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16B data slots and item-code linker258.
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
// Actual PATH_GetXPosition/YPosition primary Path.cpp870/879, asserts retained even when caller proves path.
inline int PathX(Path*p){D2_ASSERT(p);return p->x;} inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
// iblis: differs equivalent eight-byte coordinate value-return boundary; same full primary branches/asserts.
inline Point Coords(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->path->coords;default:if(u->path)return Point{PathX(u->path),PathY(u->path)};return Point{0,0};}}
inline D2ActiveRoomStrc*DropSpace(D2GameStrc*g,D2ActiveRoomStrc*room,Point*original,Point*result){const int size=g->expansion==0?1:3;const int x=original->x+2;const int y=original->y+3;if(sub_0000000140255D60(room,x,y)){result->x=x;result->y=y;}else *result=*original;return FreeCoordinatesImpl(room,result,original,size,0x3E01,0x801,1,50,1);}
// Full primary ObjMode.cpp1158 DropItemWithCodeAndQuality, actual current code lookup and DropSpace flow.
// Modern current target always selects quality2 and does not consume the classic fourth quality input.
// All four source formals retained; CreateItemEx remains opaque ordinary gameplay creation.
// 0x0000000140369370
D2UnitStrc*sub_0000000140369370(D2GameStrc*g,D2UnitStrc*u,unsigned code,int unusedQuality){
 int id=sub_0000000140761FF0(GetTables(g->version)->itemCodes,code);
 if(id!=-1){Point original,result;original=Coords(u);auto room=DropSpace(g,UNITS_GetRoom(u),&original,&result);if(room){
 D2ItemDropStrc drop={};drop.wItemFormat=g->format;drop.nId=id;drop.pUnit=u;drop.pSeed=nullptr;drop.pGame=g;drop.nSpawnType=3;drop.nX=result.x;drop.nY=result.y;drop.pRoom=room;drop.wUnitInitFlags=1;drop.nQuality=2;drop.nItemLvl=sub_00000001402E43E0(u,0);return sub_00000001402E2660(g,&drop,0);}}
 return nullptr;
}


