#include "D2Assert.h"
struct Game{char pad[0x106];unsigned char version;};struct DynamicPath{unsigned short pad0,x,pad4,y;char pad8[0x40];unsigned flags;};struct StaticPath{char pad[0x10];int x,y;};struct MissileData{char pad[0xC];short skill,level;};
struct Unit{int type,classId,id,mode;MissileData*data;char pad18[0x20];union{DynamicPath*path;StaticPath*fixed;};char pad40[0xA8];int ownerType,ownerId;char padF0[0x38];unsigned flagsEx;int context;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0x20];int param[3];char pad68[0x164];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
int sub_00000001403F17D0(Game*,Unit*); // 0x00000001403F17D0
// iblis: differs source-proven ordinary game/unit prefix and real collisionhandler int result, full twoformals retained.
inline int Level(Unit*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->level;}
inline int SkillId(Unit*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->skill;}
inline unsigned ClassId(Unit*u){return !u?0xFFFFFFFF:(unsigned)u->classId;}
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs actual source-known game/unit pointers and pointer result, all3formals retained.
inline Unit* Owner(Game*g,Unit*u){if(!u||!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
extern "C" void* memset(void*,int,unsigned long long);
// Non-original partial modern parameter record uses observed default memberinitializers78/8C/90; actual supported extent98/field offsets from submitted402010.
// Non-original explicit packed ABI record view, preserving every observed field offset with explicit flags padding.
#pragma pack(push,1)
struct D2MissileStrc{unsigned flags;unsigned pad4;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char pad44[0x24];int castId;char pad6C[0xC];int default78=0;char pad7C[0x10];unsigned char default8C=0;char pad8D[3];int default90=0;char pad94[4];};
#pragma pack(pop)
static_assert(sizeof(D2MissileStrc)==0x98,"parameter extent");
Unit* Create(Game*,D2MissileStrc*); // 0x0000000140407790
// iblis: differs equivalent source-known gameplay gamepointer; full actual parameterrecord API.
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path){D2_ASSERT(u->path);return u->path->x;}return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path){D2_ASSERT(u->path);return u->path->y;}return 0;}}
inline DynamicPath* Path(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int NewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}
// Full primaryMissMode.cpp4614/005AE940 +anchoredsrvdo9. Retailadds parametercastId fromexistingunit context; ordinary missilecreation, no transport.
// 0x00000001403F2BB0
int MISSMODE_SrvDo09_BatLightningBolt(Game*g,Unit*u){D2MissileStrc params;auto row=sub_00000001400DD730(g->version,ClassId(u));if(!row&&row->sub<0)return 2;int x=X(u),y=Y(u);if(NewSubtile(Path(u))){memset(&params,0,sizeof(params));params.flags=1;params.owner=Owner(g,u);params.x=x;params.y=y;params.skill=SkillId(u);params.level=Level(u);params.castId=u->context;params.missile=row->sub;Create(g,&params);}return sub_00000001403F17D0(g,u);}
