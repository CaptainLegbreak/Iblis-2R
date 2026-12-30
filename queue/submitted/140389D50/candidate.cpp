#include "D2Assert.h"
struct StatList{char u0[0x1c];int flags;char u20[0xb10];};struct StatRecord;struct Record_1400DD5D0;
struct D2UnitStrc{int type,cls,id,mode;char u10[0x78];StatList*stats;char u90[0x9c];unsigned context;char u130[0x30];D2UnitStrc*nextRoom;char u168[0x55];unsigned char version;};
struct D2GameStrc{char u0[0x16c];unsigned contextCounter;};
struct Room{char u0[0xa8];D2UnitStrc*first;};struct Tables{char u0[0x298];int states;};struct Slot{Tables*t;void*unused;};extern Slot g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs actual16B dataset bank and known StateCount2D0 prefix.
Room* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
// iblis: differs actual Unit/Room aliases, same opaque room getter ABI.
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x14020BB70
inline int Stat(D2UnitStrc*u,int stat,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto row=sub_00000001400DD5D0(u->version,stat);if(!row)return 0;return sub_000000014020BB70(list,(stat<<16)+layer,(StatRecord*)row);}
inline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->states;}
// Actual variable tail state flags have no assumed fixed extent.
inline unsigned* StateFlags(StatList*s){return reinterpret_cast<unsigned*>(reinterpret_cast<unsigned char*>(s)+0xaf0);}
inline unsigned char DataSet(D2UnitStrc*u){D2_ASSERT(u);if(u)return u->version;return 0;}
// Non-original combined public/raw state truth boundary; real variable tail address and checks unchanged.
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->type;
}

inline unsigned char Ver(D2UnitStrc* pUnit) { return pUnit->version; } 
inline int STATLIST_CheckState(StatList* pStatList, int nState)
{
    if (!pStatList)
        return 0;
    if (!(pStatList->flags & 0x80000000))
        return 0;
    return StateFlags(pStatList)[nState >> 5] & (1 << (nState & 31));
}

inline int State(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        if (nState >= StateCount(Ver(pUnit)))
            return 0;
        return STATLIST_CheckState(pUnit->stats, nState);
    }
    return 0;
}
inline D2UnitStrc* First(Room*r){D2_ASSERT(r);return r->first;}
int UNITS_GetDistanceToOtherUnit(D2UnitStrc*,D2UnitStrc*); // 0x1402818C0
int UNITS_TestCollisionBetweenInteractingUnits(D2UnitStrc*,D2UnitStrc*,int); // 0x14023C470
struct DamageCallbackStorage;
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};

struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140B3AC60

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    void Reset();

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            Reset();
        }
    }
};

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
inline void DamageCallbackStorage::Reset(){sub_000000014005EF70((Tagged14005F1C0*)this);}
struct DamageListEntry { int words[3]; };

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
            pData = nullptr;
        }
    }
};

// Complete supported93847 Damage scalar grouping, same proven180-byte layout.
struct D2DamageStrc{unsigned dwHitFlags;unsigned short wResultFlags,wExtra;int beforeTick[4];int nTickCount;int beforeList[9];DamageList damageList;int afterList[16];DamageCallbackStorage callback;};
static_assert(sizeof(D2DamageStrc)==0x180,"damage extent");
void sub_000000014034BCD0(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x14034BCD0
// iblis: differs the same object under the type this unit uses
void SUNITDMG_ExecuteEvents(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,D2DamageStrc*); // 0x14034D310
void SUNITDMG_ExecuteMissileDamage(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x14034EBA0
// Full primary/source-known physical context publication. UINT32 IDs preserve actual DWORD wrap and null sentinel.
inline unsigned NextContext(D2GameStrc*g){if(!g)return~0u;unsigned old=g->contextCounter;unsigned next=old==0x7ffffffeu?1:old+1;g->contextCounter=next;return next;}
inline unsigned CastId(D2UnitStrc*u){unsigned value=~0u;if(u)value=u->context;return value;}
inline void SetCastId(D2UnitStrc*u,unsigned value){if(u)u->context=value;}
// Full supported unpaired447E40 and primaryMonsterMode894: ordinary death-area combat damage; opaque combat/room/stat callees retained.
// 0x0000000140389D50
void MONSTERMODE_ApplyDeathAreaDamage(D2GameStrc*g,D2UnitStrc*u){for(auto target=First(UNITS_GetRoom(u));target;target=target->nextRoom){if(target->type==0&&target->mode!=17&&UNITS_GetDistanceToOtherUnit(u,target)<=2&&!UNITS_TestCollisionBetweenInteractingUnits(target,u,0x3c01)){D2DamageStrc damage{};damage.nTickCount=Stat(target,6,0)>>5;damage.wResultFlags=1;if(!State(target,54))damage.wResultFlags|=4;unsigned old=CastId(u);SetCastId(u,NextContext(g));sub_000000014034BCD0(g,u,target,&damage);SUNITDMG_ExecuteEvents(g,u,target,1,&damage);SUNITDMG_ExecuteMissileDamage(g,u,target,&damage);SetCastId(u,old);}}}
