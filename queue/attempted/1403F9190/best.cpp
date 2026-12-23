// iblis: std:c++17
#include "D2Assert.h"
extern "C" float ceilf(float); // 0x00000001415A72F8
extern "C" void* memset(void*,int,unsigned long long);
struct Unit;struct StatList;struct StatRecord;struct Room;
struct Game{char pad0[0x104];unsigned char difficulty;char pad105;unsigned char version;char pad107[0x1D];int expansion;unsigned short flags;char pad12A[0x2106];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct Seed{unsigned low,high;};struct Coord{int x,y;};struct Path{unsigned short pad0,x,pad4,y;char pad8[8];unsigned short targetX,targetY;char pad14[0xC];Room*room;char pad28[0x20];unsigned flags;char pad4C[0xC];int kind;char pad5C[0xC];unsigned short collided;char pad6A[6];Unit*target;int targetType,targetId;char pad80[0x20];int count;};struct StaticPath{char pad[0x10];Coord coord;};
struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x18];int step;struct{short dx,dy;}offset;};
struct Unit{int type,classId;unsigned id;int mode;MissileData*data;char pad18[0x10];Seed seed;char pad30[8];union{Path*path;StaticPath*fixed;};char pad40[0x48];StatList*stats;char pad90[0x22];unsigned short sound;char padB4[4];Unit*soundTarget;char padC0[0x28];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;char pad130[0x28];Unit*next;char pad160[0x5D];unsigned char version;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0xA];short hitSub;char pad48[0x10];short overlay;char pad5A[2];int param[5];int hitPar[12];char padA0[0xC];unsigned hitCalc;char padB0[0xC];unsigned rangeCalc;char padC0[0x10];unsigned hitFlags;unsigned short result;char padD6[0xF6];};
struct Skill{char pad[0x84];unsigned auraRange;char pad88[0x108];unsigned calc[4];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs equivalent known gameplay game/unit prefixes and actualpointerresult/full3formals.
inline int ClassId(Unit*u){if(!u)return -1;return u->classId;}
// Non-original unsigned low32 ClassId representation preserves nullUINT_MAX conversion to actual intrecordindex.
inline int SkillId(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Frames(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;return(int)ceilf(data->milliseconds/40.0f);}return 0;}
inline int Elapsed(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;const int frames=Frames(u);return data->total-frames;}return 0;}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
inline int Dead(Unit*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:if(u->mode==0||u->mode==17)return 1;return 0;case 1:if(u->mode==0||u->mode==12)return 1;return 0;}if(u->flagsEx&0x4000000)return 1;return 0;}
inline int Step(Unit*u){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->step;if(field)return*field;}}return 0;}
inline void SetStep(Unit*u,int value){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->step;if(field)*field=value;}}}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.x;default:if(u->path){D2_ASSERT(u->path);return u->path->x;}return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.y;default:if(u->path){D2_ASSERT(u->path);return u->path->y;}return 0;}}
// Non-original two-word publication view keeps the full public64-bit SEED roll result; actual positive-max branch placement retained.
__forceinline unsigned long long Random(Seed*s){unsigned long long value=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)value;s->high=(unsigned)(value>>32);return value;}
__forceinline unsigned Limited(Seed*s,int max){if(max>0){if((max-1)&max)return(unsigned)Random(s)%(unsigned)max;return(unsigned)(Random(s)&(max-1));}return 0;}


int MISSILE_EvaluateMissileFormula(unsigned char,Unit*,Unit*,unsigned,int,int); // 0x00000001402C1B20
int UNITS_GetDistanceToOtherUnit(Unit*,Unit*); // 0x00000001402CADB0
int sub_00000001402CAF80(Unit*,int,int); // 0x00000001402CAF80
void sub_000000014026B2A0(Path*,Unit*,int,int); // 0x000000014026B2A0
inline void SetTotal(Unit*u,int value){if(u&&u->type==3){auto data=u->data;if(data){int clamped=value>-32768?value:-32768;data->total=(short)(clamped<32767?clamped:32767);}}}
inline void SetMilliseconds(Unit*u,int frames){if(u&&u->type==3){auto data=u->data;if(data)data->milliseconds=(float)(frames*40);}}
inline Path* DynamicPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
struct Offset{short dx,dy;};
inline Offset GetOffset(Unit*u){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->offset;if(field)return Offset{field->dx,field->dy};}}return Offset{0,0};}

// 0x00000001403F9190
void sub_00000001403F9190(Game*g,Unit*u,Unit*target)
{
    const auto* row = sub_00000001400DD730(g->version, ClassId(u));
    if (!row)
        return;
    if (Dead(target))
        target = nullptr;
    const int frames = MISSILE_EvaluateMissileFormula(g->version, u, Owner(g, u), row->rangeCalc, ClassId(u), Level(u) - 1);
    SetTotal(u, frames);
    SetMilliseconds(u, frames);
    Path* path = DynamicPath(u);
    int distance;
    if (target)
    {
        path->target = target;
        path->targetType = target->type;
        path->targetId = target->id;
        SetStep(u, 5);
        distance = UNITS_GetDistanceToOtherUnit(u, target);
    }
    else
    {
        const Offset offset = GetOffset(u);
        const int x = offset.dx + X(u);
        const int y = offset.dy + Y(u);
        if (path)
        {
            path->targetX = x;
            path->targetY = y;
            path->target = nullptr;
        }
        SetStep(u, 6);
        distance = sub_00000001402CAF80(u, x, y);
    }
    if (distance < 25)
        sub_000000014026B2A0(path, u, 0, 1);
}
