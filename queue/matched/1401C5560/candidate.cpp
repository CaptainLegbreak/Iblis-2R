#include "D2Assert.h"
struct D2UnitStrc;struct Object_1402019A0;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x20];Path*path;char gap40[0xE4];unsigned flags;char gap128[0x95];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int rangeCalc;char gap88[0xB8];short missileA,missileB;char gap144[0x4C];int calc0,calc1;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
// iblis: differs actual Unit prefix identity, complete source-known target position API opaque.
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
// Known modern local CreateClientMissile API, observed second zero input preserved.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Evaluate(unsigned char v,Unit*u,int calc,int id,int level){return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),calc,id,level);}
// Full primary SkillsMon.cpp1334 StreamFromTarget, validatedClientDo8.
// non-original ordinary nullable Unit-type value boundary; preserves actual same type test/read.
inline int Type(Unit*u){if(!u)return 6;return u->type;}
inline void Stream(Unit*u,int id){if(Type(u)==3&&u->data)u->data->streamId=id;}
inline void Range(Unit*u,short range){if(Type(u)==3&&u->data)u->data->streamRange=range;}
extern struct Slot_1401C5560 { struct Tables_1401C5560 { char unk0x0000[0x1160]; int nMissiles; }* pTables; void* pOther; } g_aDataTables[4];   // 0x0000000141E14C40
// iblis: differs only the missile count is used here

// 0x00000001401C5560
int sub_00000001401C5560(Unit* pUnit, int nSkill, int nLevel)
{
    const unsigned char nVersion = Version(pUnit);
    Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, nSkill);
    if (!pRecord)
        return 0;
    const int nMissile = pRecord->missileB;
    if (nMissile < 0)
        return 0;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nMissile >= g_aDataTables[nVersion].pTables->nMissiles)
        return 0;
    int nX, nY;
    if (!sub_00000001401B7730(pUnit, &nX, &nY))
        return 0;
    if (pUnit)
        pUnit->flags |= 0x40;
    const int nRange = Evaluate(nVersion, pUnit, pRecord->rangeCalc, nSkill, nLevel);
    D2MissileStrc tParams = {};
    tParams.flags = 1;
    tParams.owner = reinterpret_cast<D2UnitStrc*>(pUnit);
    tParams.x = nX;
    tParams.y = nY;
    tParams.skill = nSkill;
    tParams.level = nLevel;
    tParams.missile = 0xBF;
    Unit* pMissile = reinterpret_cast<Unit*>(sub_00000001401316E0(&tParams, 0));
    if (!pMissile)
        return 0;
    Stream(pMissile, nMissile);
    Range(pMissile, static_cast<short>(nRange));
    return 1;
}
