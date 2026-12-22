#include "D2Assert.h"
struct Game{char pad[0x106];unsigned char version;};struct DynamicPath{unsigned short pad0,x,pad4,y;char pad8[0x40];unsigned flags;};struct StaticPath{char pad[0x10];int x,y;};struct MissileData{char pad[0xC];short skill,level;};
struct Unit{int type,classId,id,mode;MissileData*data;char pad18[0x20];union{DynamicPath*path;StaticPath*fixed;};char pad40[0xA8];int ownerType,ownerId;char padF0[0x38];unsigned flagsEx;int context;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0x20];int param[3];char pad68[0x164];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
int sub_00000001403F17D0(Game*,Unit*); // 0x00000001403F17D0
// iblis: differs source-proven ordinary game/unit prefix and real collisionhandler int result, full twoformals retained.
inline int Level(Unit*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
inline int SkillId(Unit*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
inline unsigned ClassId(Unit*u){if(!u)return 0xFFFFFFFF;return u->classId;}
void CreateCollision(Game*,Unit*,int,int,int,int); // 0x00000001403F2790
// Current source-known CreateMissileWithCollisionCheck ABI:game,parent,range,rate,subMissile,mode. Allsix source operandsretained.
// Full primaryMissMode.cpp4570/005AE8A0, anchored srvdo8. The primary's shortcircuit null-record/submissile condition is retained literally.
// 0x00000001403F2AE0
int MISSMODE_SrvDo08_MonBlizzCenter(Game*g,Unit*u){auto row=sub_00000001400DD730(g->version,ClassId(u));if(!row&&row->sub<0)return 2;int level=Level(u);int divisor=row->param[2];if(divisor<1)divisor=1;int quotient=level/divisor;int range=row->param[0]+(quotient<2?2:quotient);CreateCollision(g,u,range,row->param[1]-quotient<3?3:row->param[1]-quotient,row->sub,5);return sub_00000001403F17D0(g,u);}
