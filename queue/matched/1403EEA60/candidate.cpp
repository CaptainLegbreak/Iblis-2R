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
struct ActualDynamicRoomView{char gap[0x20];D2ActiveRoomStrc*room;};
struct ActualStaticRoomView{D2ActiveRoomStrc*room;};
// Complete matched ordinary GetRoom body, private linkage models real LTCG.
// 0x14027EBF0
static __declspec(noinline) D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return reinterpret_cast<ActualStaticRoomView*>(u->path)->room;default:if(u->path)return reinterpret_cast<ActualDynamicRoomView*>(u->path)->room;return nullptr;}}
// iblis: differs equivalent actual Unit/Room identity, consumed prefix.
int sub_000000014032D690(D2UnitStrc*,int); // 0x14032D690
// Source-known extracted unit-drop-level computation, actual second0 preserved.
int sub_0000000140327950(D2GameStrc*,D2SeedStrc*,int,int,int,int); // 0x140327950
// Full primary SelectRandomDropItemId role, observed type-1 and all six inputs retained.
D2ActiveRoomStrc*COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x14029DA80
// iblis: differs same actual Room identity.
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) D2ActiveRoomStrc*FreeCoordinatesImpl(D2ActiveRoomStrc*,Point*,Point*,int,unsigned,unsigned,int,int,int); // 0x1402ACDB0
// iblis: differs equivalent actual Room and eight-byte coordinate identities, all nine physical slots.
// Complete source FindFreeCoordsWithField role, all current nine inputs preserved.
D2UnitStrc*sub_000000014032B9C0(D2GameStrc*,D2ItemDropStrc*,int); // 0x14032B9C0
// SOURCE-KNOWN OPAQUE CreateItemEx API. No body or downstream inspection/reconstruction/execution.
int sub_00000001407D2F30(void*,unsigned); // 0x1407D2F30
// iblis: differs equivalent actual opaque read-only linker table identity.
// Primary item-code linker integer lookup role, no runtime body model.
struct Tables{char gap[0x258];void*itemCodes;};struct Slot{Tables*t;void*unused;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B data slots and item-code linker258.
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
inline void Coords(D2UnitStrc*u,Point*out){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:{auto path=u->path;*out=path->coords;}break;default:if(u->path){out->x=u->path->x;out->y=u->path->y;}else{out->x=0;out->y=0;}break;}}
inline D2ActiveRoomStrc*DropSpace(D2GameStrc*g,D2ActiveRoomStrc*room,Point*original,Point*result){const int size=g->expansion==0?1:3;const int x=original->x+2;const int y=original->y+3;if(COLLISION_GetRoomBySubTileCoordinates(room,x,y)){result->x=x;result->y=y;}else *result=*original;return FreeCoordinatesImpl(room,result,original,size,0x3E01,0x801,1,50,1);}
// Iblis-Codex: OBJMODE_DropItemWithCodeAndQuality (Source/D2Game/OBJECTS/ObjMode.cpp). Drops the item with this code beside the unit.
// 0x00000001403EEA60
D2UnitStrc* sub_00000001403EEA60(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, int nItemQuality)
{
    const int nItemId = sub_00000001407D2F30(GetTables(pGame->version)->itemCodes, dwCode);
    if (nItemId == -1)
        return nullptr;

    Point tCoords;
    Point tFree;
    Coords(pUnit, &tCoords);
    D2ActiveRoomStrc* const pRoom = DropSpace(pGame, UNITS_GetRoom(pUnit), &tCoords, &tFree);
    if (!pRoom)
        return nullptr;

    D2ItemDropStrc tDrop = {};
    tDrop.pSeed = nullptr;
    tDrop.wItemFormat = pGame->format;
    tDrop.nX = tFree.x;
    tDrop.nY = tFree.y;
    tDrop.pRoom = pRoom;
    tDrop.nQuality = nItemQuality;
    tDrop.pUnit = pUnit;
    tDrop.pGame = pGame;
    tDrop.nId = nItemId;
    tDrop.nSpawnType = 3;
    tDrop.wUnitInitFlags = 1;
    tDrop.nItemLvl = sub_000000014032D690(pUnit, 0);
    return sub_000000014032B9C0(pGame, &tDrop, 0);
}
