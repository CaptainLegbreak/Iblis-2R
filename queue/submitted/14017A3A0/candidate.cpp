#include "D2Assert.h"
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
namespace Known_140067390
{

typedef unsigned char uint8_t;

struct Record_1401B7560
{
    char aData[0x2EC];
};

struct D2DataTablesStrc
{
    char unk0x00[0x11B0];
    Record_1401B7560* pRecords_11E8;                    // 0x11E8
    unsigned long long nRecords_11F0;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x0000000140067390
static __declspec(noinline) Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_11F0)
            return &pDataTables->pRecords_11E8[nId];
    }
    return nullptr;
}
}

namespace Known_14028D200
{
struct sub_14028D200_Data
{
    char pad0[0x18];
    void* pUnk18;
    char pad20[0x28];
    int nUnk48;
    int nUnk4C;
};

int sub_0000000140246CA0(void* pContext, void* pUnk, unsigned char nFlag, int nUnk, int nUnk2);   // 0x0000000140246CA0
// iblis: differs this unit's own types for the same values

// 0x000000014028D200
static __declspec(noinline) int sub_000000014028D200(void* pContext, unsigned char nFlag, sub_14028D200_Data* pData)
{
    if (!pData)
    {
        return 0;
    }
    return sub_0000000140246CA0(pContext, pData->pUnk18, nFlag, pData->nUnk48, pData->nUnk4C);
}
}

namespace Known_14028D240
{
struct Object_1401B5340;
struct SkillFormulaContext {
 virtual void* Evaluate(bool,void*); // 0x000000014028D1D0
 virtual void EvaluateOther(unsigned char,unsigned char); // 0x000000014028D6D0
 Object_1401B5340* owner0;Object_1401B5340* owner1;Object_1401B5340* owner2;Object_1401B5340* owner3;Object_1401B5340* owner4;Object_1401B5340* owner5;Object_1401B5340* owner6;
 int level;bool enabled;int skillId,skillLevel;
 void BindOwner(Object_1401B5340* owner){owner0=owner;owner2=owner;owner4=owner;owner5=owner;}
 void BindOperands(Object_1401B5340* owner){owner1=owner;owner3=owner;owner6=owner;}
 SkillFormulaContext(Object_1401B5340* owner,int id,int lvl):enabled(false),skillId(id),skillLevel(lvl){level=lvl;BindOwner(owner);BindOperands(owner);}

};
extern const unsigned char g_000000014156FBF0[]; // 0x000000014156FBF0
struct sub_14028D200_Data;
int sub_000000014028D200(void*,unsigned char,sub_14028D200_Data*); // 0x000000014028D200
int sub_0000000140762700(unsigned char,const unsigned char*,int,int(*)(void*,unsigned char,sub_14028D200_Data*),const void*,int,SkillFormulaContext*); // 0x0000000140762700
struct Tables {char pad00[0x138];const unsigned char* code;unsigned long long count;};
struct D2DataTablesSlotStrc {Tables* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// Two virtual slots verified from guarded retail vtable data and covered method bodies. No explicit vtable pointer model.
// 0x000000014028D240
static __declspec(noinline) int sub_000000014028D240(unsigned char version,Object_1401B5340* unit,int offset,int id,int level){D2_ASSERT(version>=1&&version<=3);auto tables=g_aDataTables[version].tables;unsigned calc=offset;if(calc>=tables->count)return 0;SkillFormulaContext context(unit,id,level);return sub_0000000140762700(version,tables->code+calc,int(tables->count)-calc,sub_000000014028D200,g_000000014156FBF0,9,&context);}
}

namespace Known_1400B2DC0
{

struct Unit;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

// The unit's type-specific data, holding a cached pointer to its target unit and that unit's id and type.
struct UnitData_1400B2DC0
{
    char pad00[0x70];
    Unit* pTarget;                          // 0x70
    int nTargetType;                        // 0x78
    int nTargetId;                          // 0x7C
};

struct Unit_1400B2DC0
{
    int dwUnitType;                         // 0x00
    char pad04[0x34];
    UnitData_1400B2DC0* pUnitData;          // 0x38
};

// Drops the cached target pointer when the unit it names no longer resolves to it.
// 0x1400B2DC0
static __declspec(noinline) void sub_00000001400B2DC0(Unit_1400B2DC0* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    UnitData_1400B2DC0* pData = pUnit->pUnitData;
    D2_ASSERT(pData);
    if (pData->pTarget && GetUnit_140067470(pData->nTargetId, pData->nTargetType) != pData->pTarget)
        pData->pTarget = nullptr;
}
}

namespace Known_14006C8A0
{
// Brings the unit's path up to date (0x1400B2DC0), then returns the room its path is in.

struct Room_14006C8A0;

struct Path_14006C8A0
{
    char pad00[0x70];
    Room_14006C8A0* pRoom;      // 0x70
};

struct Unit_14006C8A0
{
    int nType;                  // 0x00
    char pad04[0x34];
    Path_14006C8A0* pPath;      // 0x38
};

// 0x000000014006C8A0
static __declspec(noinline) Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0* pUnit)
{
    Known_1400B2DC0::sub_00000001400B2DC0((Known_1400B2DC0::Unit_1400B2DC0*)pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nType != 5);
    D2_ASSERT(pUnit->pPath);
    return pUnit->pPath->pRoom;
}
}

namespace Known_140237CA0
{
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

// 0x0000000140237CA0
static __declspec(noinline) D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit)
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
}

// Full primary Client/UNIT/Missile.cpp4817 +CLIENTS coordinate accessors, no unitassert in those getters.
struct Path{unsigned short reserved0,x,reserved4,y;char gap8[8];int staticX,staticY;};
struct Unit{int type;char gap4[0x34];Path*path;char gap40[0x17D];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int auraRange;};
struct Object_1401B5340;
struct Unit_14006C8A0;struct Room_14006C8A0;
// Canonical existing opaque API; returned-prefix Unit identity independently verified1B7730.
int sub_000000014006D0B0(Unit*,Unit*,int); // 0x14006D0B0
// Source-known ordinary hostility API, modern third sentinel-1 retained, all downstream APIs opaque.
struct Level{char prefix[0x1F8];int id;};struct DrlgRoom{char prefix[0x90];Level*level;};struct D2ActiveRoomStrc{char prefix[0x18];DrlgRoom*drlg;};
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;} inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PathY(u->path);return 0;}}
inline int Distance(int x1,int y1,int x2,int y2){int x=x2-x1,y=y2-y1;return x*x+y*y;}
inline int Town(D2ActiveRoomStrc*r){if(r){switch(r->drlg->level->id){case 1:case 40:case 75:case 103:case 109:return 1;}}return 0;}
struct Self_14017A3A0 : Unit
{
    int sub_000000014017A3A0(int id, int level);
};
// 0x14017A3A0
int Self_14017A3A0::sub_000000014017A3A0(int id, int level)
{auto version=Version(this);auto record=(Record_1401B7560*)Known_140067390::sub_0000000140067390((Known_140067390::uint8_t)version, (int)id);if(!record)return 0;auto target=reinterpret_cast<Unit*>((Room_14006C8A0*)Known_14006C8A0::sub_000000014006C8A0((Known_14006C8A0::Unit_14006C8A0*)(reinterpret_cast<Unit_14006C8A0*>(this))));if(!target)return 0;int range=Known_14028D240::sub_000000014028D240((unsigned char)version, (Known_14028D240::Object_1401B5340*)(reinterpret_cast<Object_1401B5340*>(this)), (int)record->auraRange, (int)id, (int)level);range*=range;if(Distance(X(this),Y(this),X(target),Y(target))>range)return 0;switch(target->type){case 0:case 1:{auto room=(D2ActiveRoomStrc*)Known_140237CA0::UNITS_GetRoom((Known_140237CA0::D2UnitStrc*)this);if(!room||Town(room))return 0;room=(D2ActiveRoomStrc*)Known_140237CA0::UNITS_GetRoom((Known_140237CA0::D2UnitStrc*)target);if(!room||Town(room))return 0;if(!sub_000000014006D0B0(this,target,-1))return 0;break;}}return 1;}

