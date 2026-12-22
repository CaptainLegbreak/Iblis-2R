#include "D2Assert.h"
struct D2UnitStrc;struct Object_1402019A0;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x20];Path*path;char gap40[0xE4];unsigned flags;char gap128[4];int castId;char gap130[0x8D];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int rangeCalc;char gap88[0xB8];short missileA,missileB;char gap144[0x4C];int calc0,calc1;char gap198[0x20];int params[8];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
struct Game
{
    char gap[0x106];
    unsigned char version;                  // 0x106
};
void Pattern(Game* pGame, int nCount, D2MissileStrc* pMissile);   // 0x00000001403B49C0
inline int Evaluate(unsigned char v,Unit*u,const int& calc,int id,int level){return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),calc,id,level);}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Tables{char gap[0x1160];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B slots/missileCount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
int sub_00000001404495E0(D2UnitStrc*u,int skill); // 0x1404495E0
// Fires the skill's volley: as many missiles as its first formula gives, each set up by initializer 6.
// 0x000000014047C830
int sub_000000014047C830(Game* pGame, Unit* u, int id, int level)
{
    if (u)
        u->flags |= 0x40;
    auto row = sub_000000014006CD90(pGame->version, id);
    if (!row)
        return 0;
    int missile = sub_00000001404495E0((D2UnitStrc*)u, id);
    if (missile < 0)
        return 0;
    auto v = pGame->version;
    if (missile >= Count(v))
        return 0;
    int count = Evaluate(v, u, row->calc0, id, level);
    D2MissileStrc p = {};
    p.flags = 3;
    p.owner = reinterpret_cast<D2UnitStrc*>(u);
    p.x = X(u);
    p.y = Y(u);
    p.skill = id;
    p.level = level;
    p.missile = missile;
    p.initializer = 6;
    Pattern(pGame, count, &p);
    return 1;
}
