#include "D2Assert.h"
struct Room;struct Path{char u0[0x20];Room*room;};struct Unit{int type,classId,id,mode;char u10[0x28];Path*path;char u40[0x48];void*stats;char u90[0x58];int ownerType,ownerId;char uF0[0x38];unsigned flagsEx;char u12c[0x91];unsigned char version;};struct Game{char u0[0x106];unsigned char version;char u107[0xc9];void*monsterRegions[1024];};struct Monster{char u0[0x5a];short minion;char u5c[0x19c];unsigned char endDeath;};struct Tables{char u0[0xf98];int monsters;};struct Slot{Tables*t;void*unused;};extern Slot g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual16B dataset slot with source-known DWORD monstersF98, canonicalphysicalbank unchanged.
struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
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

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};


inline void* operator new(size_t,void*p) noexcept{return p;}
// non-original actual40B aligned byte-storage lifetime view of the same tagged callback; construction/destruction retained, no extra storage/uses.
struct CallbackScope{alignas(8) unsigned char bytes[40];CallbackScope(){new(bytes)DamageCallbackStorage;}DamageCallbackStorage* Get(){return reinterpret_cast<DamageCallbackStorage*>(bytes);}~CallbackScope(){Get()->~DamageCallbackStorage();}};
void CombatMode(Game*,Unit*,int); // 0x0000000140378920
// iblis: differs realordinarygame/unitpointerprefixes match canonicalcombatmode ABI.
void Trigger(Game*,int,Unit*,Unit*,void*,DamageCallbackStorage*); // 0x00000001403C9D70
// Modern source-known gameplay death trigger adds real40B resultcallback storage toclassic5formals, actual6forwarding slots retained. Full callback lifetime model copied independentlyexact447430, no dispatcher body/clobber reconstruction.
Monster* GetMon(unsigned char,int); // 0x000000014006CAE0
// iblis: differs ordinarymonstats prefix minion5A/endDeath1F8, canonicalsamepointer.
int Alignment(Unit*); // 0x0000000140255080
// iblis: differs actualsameUnitpointer as verifiedalignmentgetter.
void Reinit(Game*,Unit*,int,int); // 0x00000001403AB4E0
void UpdateAi(Game*,Unit*,int); // 0x00000001403AAEE0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void UpdateRegion(void**,Unit*); // 0x0000000140334AA0
Unit* GetServerUnit(Game*,int,int); // 0x00000001403772D0
// iblis: differs canonicalgame/unitpointeraliases, actualordinarylookup3formals unchanged.
void Kill(Game*,Unit*,int,int); // 0x0000000140399A60
// iblis: differs source-known typed game/unit arguments as canonicalvoid* physicalpointers.
Room* UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs actualgameplayUnit/Room pointeraliases as canonicalgetter.
void MarkRemoved(Room*,int,int); // 0x000000014023CB20
// iblis: differs actualroomowner+28dirty-list prefix provenmatched23CB20.
void Remove(Game*,Unit*); // 0x00000001403757F0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct RemovedIdentity{int type,id;};
// non-original value view of the real two-DWORD delete-node payload, with no added live data.
inline void RecordRemoved(Room*r,RemovedIdentity value){MarkRemoved(r,value.type,value.id);}
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->monsters;}
// FullprimaryMonsterMode1481 withknownmodern sharedresultcallback lifetime, alignmentguard,case3 roommark/removal extension; all opaque ordinary gameplay operations remain unchanged.
// 0x1403E31D0
void MONSTERMODE_EndDeath(Game*g,Unit*u){if(u){CombatMode(g,u,12);{CallbackScope result;Trigger(g,13,u,nullptr,nullptr,result.Get());}auto r=GetMon(g->version,u->classId);if(r){switch(r->endDeath){case 1:if(Alignment(u)!=2&&r->minion>=0&&r->minion<=Count(g->version)){Reinit(g,u,r->minion,1);UpdateAi(g,u,0);UpdateRegion(g->monsterRegions,u);}break;case 2:if(u->flagsEx&0x400){auto owner=GetServerUnit(g,u->ownerType,u->ownerId);if(owner)Kill(g,owner,0,1);}break;case 3:{RemovedIdentity identity{u->type,u->id};RecordRemoved(UNITS_GetRoom(u),identity);Remove(g,u);break;}}}}}
