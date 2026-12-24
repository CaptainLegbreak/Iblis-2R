#include "D2Assert.h"
struct Game{char pad[0x106];unsigned char version;};struct DynamicPath{unsigned short pad0,x,pad4,y;char pad8[0x40];unsigned flags;};struct StaticPath{char pad[0x10];int x,y;};struct MissileData{char pad[0xC];short skill,level;};
struct Unit{int type,classId,id,mode;MissileData*data;char pad18[0x20];union{DynamicPath*path;StaticPath*fixed;};char pad40[0xA8];int ownerType,ownerId;char padF0[0x38];unsigned flagsEx;int context;};
struct Record_1400C5F30{char pad[0x3A];short sub;char pad3C[0x20];int param[3];char pad68[0x164];};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
int sub_0000000140399200(Game*,Unit*); // 0x0000000140399200
// iblis: differs source-proven ordinary game/unit prefix and real collisionhandler int result, full twoformals retained.
inline int Level(Unit*u){if(!u||u->type!=3)return 0;MissileData*d=u->data;if(!d)return 0;return d->level;}
inline int SkillId(Unit*u){if(!u||u->type!=3)return 0;MissileData*d=u->data;if(!d)return 0;return d->skill;}
inline unsigned ClassId(Unit*u){return !u?0xFFFFFFFF:(unsigned)u->classId;}
void CreateCollision(Game*,Unit*,int,int,int,int); // 0x000000014039A1C0
// Current source-known CreateMissileWithCollisionCheck ABI:game,parent,range,rate,subMissile,mode. Allsix source operandsretained.
Unit* Server(Game*,int,int); // 0x000000014032BC80
// iblis: differs actual source-known game/unit pointers and pointer result, all3formals retained.
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
struct Skill{char pad[0x190];int calc[2];};
struct Record_1401B7560;
Record_1401B7560* GetSkill(unsigned char,int); // 0x0000000140067390
int Evaluate(unsigned char,Unit*,int,int,int); // 0x000000014028D240
// iblis: differs equivalent actual gameplay owner pointer view; full currentversion/owner/calc/id/level ABI.
// Full primaryMissMode.cpp4546/005AEA60, anchored srvdo10; actual ordinary owner/skill helpers and both formula evaluations.
// The original really tests `!row && row->sub < 0` (it reads row+0x3A when row is null: cmp word ptr [0x3a], ax).
// 2r-l39k: matched with the unsigned null class id (mov edx,-1) and the early-return getters.
// 0x000000014039A7F0
int MISSMODE_SrvDo10_BlizzardCenter(Game*g,Unit*u){auto row=sub_00000001400C5F30(g->version,(int)ClassId(u));if(!row&&row->sub<0)return 2;int skill=SkillId(u);auto record=(Skill*)GetSkill(g->version,skill);if(!record)return 2;int level=Level(u);const int calc0=record->calc[0];int range=Evaluate(g->version,Owner(g,u),calc0,skill,level);const int calc1=record->calc[1];int rate=Evaluate(g->version,Owner(g,u),calc1,skill,level);CreateCollision(g,u,range,rate,row->sub,5);return sub_0000000140399200(g,u);}
