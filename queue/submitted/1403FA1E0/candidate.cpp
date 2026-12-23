// iblis: std:c++17
#include "D2Assert.h"
extern "C" float ceilf(float); // 0x00000001415A72F8
extern "C" void* memset(void*,int,unsigned long long);
struct Unit;struct StatList;struct StatRecord;struct Room;
struct Game{char pad0[0x104];unsigned char difficulty;char pad105;unsigned char version;char pad107[0x1D];int expansion;unsigned short flags;char pad12A[0x2106];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct Seed{unsigned low,high;};struct Coord{int x,y;};struct Path{unsigned short pad0,x,pad4,y;char pad8[0x18];Room*room;char pad28[0x20];unsigned flags;char pad4C[0xC];int kind;char pad5C[0xC];unsigned short collided;char pad6A[6];Unit*target;char pad78[0x28];int count;};struct StaticPath{char pad[0x10];Coord coord;};
struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x18];int step;unsigned char triggered;};
struct Unit{int type,classId;unsigned id;int mode;MissileData*data;char pad18[0x10];Seed seed;char pad30[8];union{Path*path;StaticPath*fixed;};char pad40[0x48];StatList*stats;char pad90[0x22];unsigned short sound;char padB4[4];Unit*soundTarget;char padC0[0x28];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;char pad130[0x28];Unit*next;char pad160[0x5D];unsigned char version;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0xA];short hitSub;char pad48[0x10];short overlay;char pad5A[2];int param[5];int hitPar[12];char padA0[0xC];unsigned hitCalc;char padB0[0x20];unsigned hitFlags;unsigned short result;char padD6[0x36];unsigned char element;char pad10D[0xBF];};
struct Skill{char pad[0x80];unsigned auraLength,auraRange;char pad88[0x108];unsigned calc[4];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
struct Record_1401B7560;
Record_1401B7560* GetSkill(unsigned char,int); // 0x000000014006CD90
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs equivalent known gameplay game/unit prefixes and actualpointerresult/full3formals.
int sub_00000001403F17D0(Game*,Unit*); // 0x00000001403F17D0
// iblis: differs actual known collisionintresult andfulltwoformaltypedgameplayview.
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs equivalent actual ordinary ownerpointer andunsignedcalc bitrepresentation, fullfiveformals retained.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return u->classId;}
// Non-original unsigned low32 ClassId representation preserves nullUINT_MAX conversion to actual intrecordindex.
inline int SkillId(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Frames(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;return(int)ceilf(data->milliseconds/40.0f);}return 0;}
inline int Elapsed(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;const int frames=Frames(u);return data->total-frames;}return 0;}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
inline int Calc(Game*g,Unit*u,unsigned calc,int skill,int level){auto caster=Owner(g,u);return Evaluate(g->version,caster,calc,skill,level);}
inline int Dead(Unit*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:if(u->mode==0||u->mode==17)return 1;return 0;case 1:if(u->mode==0||u->mode==12)return 1;return 0;}if(u->flagsEx&0x4000000)return 1;return 0;}
inline int Step(Unit*u){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->step;if(field)return*field;}}return 0;}
inline void SetStep(Unit*u,int value){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->step;if(field)*field=value;}}}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.x;default:if(u->path){D2_ASSERT(u->path);return u->path->x;}return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.y;default:if(u->path){D2_ASSERT(u->path);return u->path->y;}return 0;}}
// Non-original two-word publication view keeps the full public64-bit SEED roll result; actual positive-max branch placement retained.
__forceinline unsigned long long Random(Seed*s){unsigned long long value=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)value;s->high=(unsigned)(value>>32);return value;}
__forceinline unsigned Limited(Seed*s,int max){if(max>0){if((max-1)&max)return(unsigned)Random(s)%(unsigned)max;return(unsigned)(Random(s)&(max-1));}return 0;}

struct D2MissileStrc{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char pad44[0x24];int castId;char pad6C[0x2C];};
Unit* Create(Game*,D2MissileStrc*); // 0x0000000140407790
// iblis: differs actualsourceknown gameplay gamepointer; full parameterrecord pointer API.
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

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140BB4BD0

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
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
 union { struct { unsigned int dwHitFlags; unsigned short wResultFlags,wExtra; int aFieldsBeforeList[14]; }; int aHead[16] = {}; };
 DamageList damageList;
 union { struct {int aFieldsBeforeAmount[7];int nAmount;int aOtherFields[8];}; int aTail[16] = {};};
 DamageCallbackStorage callback;
 D2DamageStrc() = default;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");
struct OptionalArea{void*begin;void*end;void*capacity;bool present;OptionalArea():present(false){}};

void DamageValue(Game*,Unit*,Unit*,D2DamageStrc*); // 0x00000001403F07E0
int ApplyArea(Game*,Unit*,int,int,int,D2DamageStrc*,int,const OptionalArea&); // 0x00000001403AD930
inline int CastId(Unit*u){if(!u)return -1;return u->context;}
inline void SetCastId(Unit*u,int value){if(u)u->context=value;}
inline unsigned char Element(Game*g,Unit*u){auto row=sub_00000001400DD730(g->version,ClassId(u));if(row)return row->element;return 0;}
// Non-original named-array field view of exact Damage180 layout: cold118,poison3C,calculated12C,burn28,freeze11C, all proven by supported45D9B0.
inline void SetLength(Game*g,Unit*u,D2DamageStrc*d,int value){switch(Element(g,u)){case 4:d->aFieldsBeforeAmount[0]=value;break;case 5:d->aFieldsBeforeList[13]=value;break;case 9:d->aFieldsBeforeAmount[5]=value;break;case 11:d->aFieldsBeforeList[8]=value;break;case 12:d->aFieldsBeforeAmount[1]=value;break;}}
// Complete primary1690/005AA8B0 andfullsupported45D9B0, actual damage/optional constructors and opaque release from exactImmolationArrow; no changed tools or unknown bodies.
// 0x00000001403FA1E0
int MISSMODE_SrvHit13_GlacialSpike_HellMeteorDown(Game*g,Unit*u,Unit*unit){auto row=sub_00000001400DD730(g->version,ClassId(u));if(!row)return 1;const int skill=SkillId(u);const int level=Level(u);auto record=(const Skill*)GetSkill(g->version,skill);if(!record)return 1;int range=row->hitPar[0];if(range<=0){range=Evaluate(g->version,Owner(g,u),record->auraRange,skill,level);if(range<1)range=1;}int length=row->hitPar[1];if(length<=0){const unsigned calc=record->auraLength;auto caster=Owner(g,u);length=Evaluate(g->version,caster,calc,skill,level);}const int x=X(u);const int y=Y(u);D2DamageStrc damage;DamageValue(g,u,unit,&damage);if(length>0)SetLength(g,u,&damage,length);damage.dwHitFlags|=row->hitFlags;damage.wResultFlags|=row->result;auto owner=Owner(g,u);int previous=0;if(owner){previous=CastId(owner);SetCastId(owner,CastId(u));}if(!ApplyArea(g,owner,x,y,range,&damage,0,OptionalArea())){if(owner)SetCastId(owner,previous);return 3;}if(owner)SetCastId(owner,previous);return 1;}
