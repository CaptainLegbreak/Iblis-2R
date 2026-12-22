// iblis: differs same actual Unit/Room pointer prefixes as canonicalD2UnitStrc/D2ActiveRoomStrc.
#include "D2Assert.h"
// 0x14027EBF0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14027EBF0 { namespace {
// UNITS_GetRoom, from Iblis-Codex's 1.14d body (0x00620BB0, Source/D2Common/UNITS/Units.cpp).
// PATH_GetRoom lives in Path.cpp; the retail build's link-time code generation inlined it here, so it is defined
// inline in this unit to reproduce that (docs/MATCHING_LESSONS.md, "LTCG").


struct D2ActiveRoomStrc;

struct D2DynamicPathStrc
{
    char pad0x00[0x20];
    D2ActiveRoomStrc* pRoom;                // 0x20
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

inline D2ActiveRoomStrc* PATH_GetRoom(D2DynamicPathStrc* pPath)
{
    return pPath->pRoom;
}

// 0x000000014027EBF0
__declspec(noinline) D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);

    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->pRoom;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetRoom(pUnit->pDynamicPath);
        }
        return 0;
    }
}
} }
#include "D2Assert.h"
struct Unit;struct Level{char u0[0x1f8];int id;};struct RoomEx{char u0[0x90];Level*level;};struct Room{char u0[0x18];RoomEx*extra;};struct ObjectRegion{char u0[0x1c];short trapId;};struct ObjectControl{char u0[0x68];ObjectRegion*regions[1024];};struct MonsterData{short id;char u2[0x32];};struct MonsterRegion{char u0[0x1c];unsigned char count;char u1d[3];MonsterData data[1];};struct Game{char u0[0x106];unsigned char version;char u107[0xc9];MonsterRegion*monsterRegions[1024];ObjectControl*objects;};struct Context{Game*game;Unit*object;};struct Tables{char u0[0xf98];int count;};struct D2DataTablesSlotStrc{Tables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Room* call_14027EBF0(Unit* a0) { return (Room*)callee_14027EBF0::UNITS_GetRoom((callee_14027EBF0::D2UnitStrc*)a0); }
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x00000001402593D0
inline int LevelId(Room*r){if(!r)return 0;return r->extra->level->id;}
inline MonsterRegion* MonsterRegionForLevel(MonsterRegion**regions,int level){return regions[level];}
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
// Full primary objrgn.cpp973 and actual modern narrow monster-ID arrays/region fields. Unsigned16 result is the live current source ABI (all callers explicitly consume AX).
// 0x140336F00
unsigned short OBJRGN_GetTrapMonsterId(Context*op){int level=LevelId(call_14027EBF0(op->object));unsigned char act=DATATBLS_GetActFromLevel(op->game->version,level);ObjectRegion*region=op->game->objects->regions[level];if(region->trapId<0||region->trapId>=Count(op->game->version)){short ids1[]={5};short ids2[]={96};short ids3[]={0,170,274,379,383,387};const short*ids=ids1;if(act==1)ids=ids2;MonsterRegion*mon=MonsterRegionForLevel(op->game->monsterRegions,level);region->trapId=234;for(int j=0;j<mon->count;++j){for(short i=0;i<1;++i){int nLast = ids[i]+5;
if(mon->data[j].id>=ids[i]&&mon->data[j].id<nLast){region->trapId=ids[i];return ids[i];}}for(int i=0;i<6;++i){if(mon->data[j].id>=ids3[i]&&mon->data[j].id<ids3[i]+4){region->trapId=ids3[i];return ids3[i];}}}}return region->trapId;}
