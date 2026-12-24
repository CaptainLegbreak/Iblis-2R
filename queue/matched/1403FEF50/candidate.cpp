#include "D2Assert.h"

struct Unit;struct Path_1403FEF50{char pad[0x70];Unit*target;};struct Unit{int type,classId;unsigned id;char padC[0x2C];Path_1403FEF50*path;char pad40[0xC];int seq;char pad50[0xD4];unsigned flags;char pad128[4];int context,node;};struct Game{char pad[0x106];unsigned char version;};struct Skill{char pad[0x190];unsigned calc[4];};
struct Record_1401B7560;
Record_1401B7560* GetSkill(unsigned char,int); // 0x0000000140067390
void Validate(Game*,Unit*); // 0x000000014032D070
inline Path_1403FEF50* UnitPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline Unit* PathTarget(Path_1403FEF50*p){if(p)return p->target;return nullptr;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);auto path=UnitPath(u);if(!path)return nullptr;auto target=path->target;return target!=u?target:nullptr;}

int Progressive(Unit*,int); // 0x00000001403FDFD0
int Velocity(unsigned char,int,int); // 0x000000014029AF70
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x000000014028D240
// iblis: differs source-proven ordinary casterprefix/unsignedformulabits, allfiveactualformals retained.
struct D2GameStrc;
struct Path{unsigned short unknown0,x,unknown4,y;};struct StaticPath{char gap[0x10];int x,y;};
struct D2UnitStrc{int dwUnitType;char gap4[0x34];union{Path*path;StaticPath*staticPath;};};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel,loops;char gap48[0x20];int castId;char gap6C[4];unsigned initMode,initArg;char gap78[0x20];};
static_assert(sizeof(D2MissileStrc)==152,"actual source-provedparameterextent");
D2UnitStrc*Create(D2GameStrc*,D2MissileStrc*); // 0x1403AEEA0
inline int CLIENTS_GetUnitXInline(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int CLIENTS_GetUnitYInline(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
// FullprimarySkills3027 SKILLS_CreateMissileRing64actualoffsets. ExactUMODCold3D8DC0 provescurrenteightsemanticinputs; moderncontextDWORD68 retained betweenlevel/velocity. Known ordinary servermissilefactory remainsopaque, no downstreamimplementation.
// 0x140368B50
static __declspec(noinline) void sub_0000000140368B50(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pOrigin, int nMissileId, int nSkillId, int nSkillLevel, int context, int nVelocity)
{
    static const int xOffsets[64] =
    {
        30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24,
        -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2, 0, 2, 5,
        8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29
    };

    static const int yOffsets[64] =
    {
        0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11,
        8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27,
        -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2
    };

    D2MissileStrc missileParams = {};
    missileParams.flags = 3;
    missileParams.x = CLIENTS_GetUnitXInline(pOrigin);
    missileParams.y = CLIENTS_GetUnitYInline(pOrigin);
    missileParams.owner = pOwner;
    missileParams.missileId = nMissileId;
    missileParams.skillId = nSkillId;
    missileParams.skillLevel = nSkillLevel;
    missileParams.castId=context;

    if (nVelocity)
    {
        missileParams.flags |= 4;
        missileParams.velocity = nVelocity;
    }

    for (int i = 0; i < 64; ++i)
    {
        missileParams.targetX = xOffsets[i];
        missileParams.targetY = yOffsets[i];
        Create(pGame, &missileParams);
    }
}

// Complete supported56DF80 andexact siblingsourceSkill22: actualfull8 ring slots inclmoderncastcontext thenvelocity.
inline void Ring(Game*g,Unit*u,Unit*t,int missile,int skill,int level,int context,int velocity){sub_0000000140368B50((D2GameStrc*)g,(D2UnitStrc*)u,(D2UnitStrc*)t,missile,skill,level,context,velocity);}
// 0x00000001403FEF50
int SKILLS_SrvDo036_ClawsOfThunder_ProgressiveFn2(Game*g,Unit*u,int skill,int level){auto target=Target(g,u);if(!target)return 0;if(level<=0)return 0;auto row=(const Skill*)GetSkill(g->version,skill);if(!row)return 0;const int missile=Progressive(u,skill);if(missile<=0)return 0;int velocity=Velocity(g->version,missile,level);velocity+=Evaluate(g->version,u,row->calc[0],skill,level);Ring(g,u,target,missile,skill,level,u?u->context:-1,velocity);return 1;}
