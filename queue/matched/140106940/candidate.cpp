#include "D2Assert.h"
struct Seed_00000001400F5E10{unsigned low,high;};
struct MissileData{char a[0xC];short skill,level;};
struct D2UnitStrc{int type,classId;char a8[8];MissileData*data;char a18[0x10];Seed_00000001400F5E10 seed;char a30[8];void*path;char a40[0xEC];int extra;char a130[0x8D];unsigned char version;};
struct Record_1400C5F30{char a[0x4E];short first,second;char a52[0x3E];int height;};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
int sub_00000001400F5E10(Seed_00000001400F5E10*,int,int); // 0x1400F5E10
// Complete primary SubmitOwnerRequest role; modern extra plus two zero slots retained. Opaque ordinary client missile API, no body/clobber claim.
D2UnitStrc*sub_0000000140111270(D2UnitStrc*u,int missile,int x,int y,int skill,int level,int castId,int input8,int input9);   // 0x0000000140111270
inline unsigned char Version(D2UnitStrc*u){if(u)return u->version;return 0;}
inline int ClassId(D2UnitStrc*u){if(u)return u->classId;return -1;}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){if(!u->data)return 0;return u->data->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){if(!u->data)return 0;return u->data->level;}return 0;}
inline int Extra(D2UnitStrc*u){if(u)return u->extra;return -1;}
inline Record_1400C5F30* Record(D2UnitStrc*u){if(!u)return sub_00000001400C5F30(0,-1);return sub_00000001400C5F30(u->version,u->classId);}
extern "C" void* memset(void*,int,unsigned long long);
struct Unit_140067500;
struct Unit;
Unit* sub_0000000140067500(Unit_140067500*); // 0x140067500
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
void* sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
struct DynamicPath{unsigned short z,x,z4,y;};struct StaticPath{char a[16];int x,y;};
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return reinterpret_cast<StaticPath*>(u->path)->x;default:if(u->path)return reinterpret_cast<DynamicPath*>(u->path)->x;return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return reinterpret_cast<StaticPath*>(u->path)->y;default:if(u->path)return reinterpret_cast<DynamicPath*>(u->path)->y;return 0;}}
struct Motion{int a;int x,y;int z;};struct Gfx{char a[0x448];Motion*motion;};struct Missile{char a[0x78];Gfx*gfx;};
inline void SetHeight(Missile*m,int n){Gfx*gfx=m->gfx;if(gfx&&gfx->motion){Motion*q=gfx->motion;q->x=0;q->y=0;q->z=n<<11;}}
// Sends off the two missiles named by the unit's own missile record, the second one starting at the record's height.
// 0x0000000140106940
int sub_0000000140106940(D2UnitStrc* u)
{
    unsigned char version;
    int classId;
    if (!u)
    {
        version = 0;
        classId = -1;
    }
    else
    {
        version = u->version;
        classId = u->classId;
    }
    auto row = sub_00000001400C5F30(version, classId);
    if (!row)
        return 1;
    D2MissileStrc p;
    memset(&p, 0, sizeof p);
    p.owner = reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));
    p.origin = u;
    p.skill = Skill(u);
    p.level = Level(u);
    p.castId = Extra(u);
    if (row->first >= 0)
    {
        p.missile = row->first;
        sub_0000000140110210(&p, 0);
    }
    if (row->second >= 0)
    {
        p.missile = row->second;
        Missile* m = static_cast<Missile*>(sub_0000000140110210(&p, 0));
        if (m)
            SetHeight(m, row->height);
    }
    return 1;
}
