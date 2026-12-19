#include "D2Assert.h"
extern "C" float ceilf(float); // 0x00000001415A72F8
extern "C" void* memset(void*,int,unsigned long long);
struct Unit;struct StatList;struct StatRecord;struct Room;
struct Game{char pad0[0x104];unsigned char difficulty;char pad105;unsigned char version;char pad107[0x1D];int expansion;unsigned short flags;char pad12A[0x2106];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct Seed{unsigned low,high;};struct Coord{int x,y;};struct Path{unsigned short pad0,x,pad4,y;char pad8[0x18];Room*room;char pad28[0x20];unsigned flags;char pad4C[0xC];int kind;char pad5C[0xC];unsigned short collided;char pad6A[6];Unit*target;char pad78[0x28];int count;};struct StaticPath{char pad[0x10];Coord coord;};
struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x18];int step;unsigned char triggered;};
struct Unit{int type,classId;unsigned id;int mode;MissileData*data;char pad18[0x10];Seed seed;char pad30[8];union{Path*path;StaticPath*fixed;};char pad40[0x48];StatList*stats;char pad90[0x22];unsigned short sound;char padB4[4];Unit*soundTarget;char padC0[0x28];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;char pad130[0x28];Unit*next;char pad160[0x5D];unsigned char version;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0xA];short hitSub;char pad48[0x10];short overlay;char pad5A[2];int param[5];int hitPar[12];char padA0[0xC];unsigned hitCalc;char padB0[0x20];unsigned hitFlags;unsigned short result;char padD6[0xF6];};
struct Skill{char pad[0x84];unsigned auraRange;char pad88[0x108];unsigned calc[4];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
void* GetSkill(unsigned char,int); // 0x000000014006CD90
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs equivalent known gameplay game/unit prefixes and actualpointerresult/full3formals.
int sub_00000001403F17D0(Game*,Unit*); // 0x00000001403F17D0
// iblis: differs actual known collisionintresult andfulltwoformaltypedgameplayview.
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs equivalent actual ordinary ownerpointer andunsignedcalc bitrepresentation, fullfiveformals retained.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return(unsigned)u->classId;}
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

struct D2MissileStrc{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char pad44[0x24];int castId;char pad6C[0x2C];};
Unit* Create(Game*,D2MissileStrc*); // 0x0000000140407790
// iblis: differs actualsourceknown gameplay gamepointer; full parameterrecord pointer API.
struct Record_14006CAE0{char pad[0x3D];unsigned char flags;};
Record_14006CAE0* MonsterRecord(unsigned char,int); // 0x000000014006CAE0
int CanPet(Game*,Unit*,Unit*,int); // 0x0000000140379C50
int CanAlly(Game*,Unit*,Unit*,int); // 0x0000000140379CF0
// iblis: differs equivalent known ordinary game/unit types, fouractual gameplay targetingformals.
int RollDamage(Unit*,int,int,int); // 0x00000001403EFB90
StatRecord* Cost(unsigned char,int); // 0x00000001400F94C0
// iblis: differs actualshared StatRecord pointerview passedunchangedtoGetTotal.
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
int MaxLife(Unit*); // 0x0000000140256210
void SetUnitStat(Unit*,int,int,unsigned short); // 0x0000000140254410
// iblis: differs real254410 definition ushortlayer, fullzero layerretained.
void Overlay(Unit*,int); // 0x0000000140281300
__forceinline int Stat(Unit*u,int stat){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=Cost(u->version,stat);if(!record)return 0;return GetTotal(list,stat<<16,record);}
inline Seed* UnitSeed(Unit*u){D2_ASSERT(u);return&u->seed;}
__forceinline bool Demon(Unit*u){if(u&&u->type==1){auto row=MonsterRecord(u->version,u->classId);if(row)return(row->flags>>5)&1;}return false;}
__forceinline bool Undead(Unit*u){if(u&&u->type==1){auto row=MonsterRecord(u->version,u->classId);if(row)return(row->flags&8)||(row->flags&16);}return false;}
// Whole CodexMissMode1293/005A9FB0 +publicD2MOO2307, anchoredSrvHit7. CurrentordinaryD2R record-mode extensions: healreturnmode1/3, eligiblehitmode2/3, combineddemon/undead filter3 andhitPar11 fallback. Allcurrentdirectroles corroborated, no unknown/protectedbody.
// 0x00000001403F87B0
int MISSMODE_SrvHit07_HolyBolt_FistOfTheHeavenBolt(Game*g,Unit*u,Unit*target){const auto* row=sub_00000001400DD730(g->version,(int)ClassId(u));if(!row||!target)return 1;const int skill=SkillId(u);const int level=Level(u);auto owner=Owner(g,u);if(row->hitPar[0]&&owner&&(CanPet(g,owner,target,skill)||CanAlly(g,owner,target,skill))){auto record=(const Skill*)GetSkill(g->version,skill);if(!record)return 1;const int min=Evaluate(g->version,owner,record->calc[0],skill,level)<<8;const int max=Evaluate(g->version,owner,record->calc[1],skill,level)<<8;int amount=(int)Limited(UnitSeed(u),max-min)+min;if(amount<=0)amount=RollDamage(u,21,22,-1);int hp=amount+Stat(target,6);const int limit=MaxLife(target);if(hp>=limit)hp=limit;SetUnitStat(target,6,hp,0);if(row->overlay>0)Overlay(target,row->overlay);return(row->hitPar[2]==1||row->hitPar[2]==3)?1:0;}bool hit=false;switch(target->type){case 0:hit=row->hitPar[1]==0;break;case 1:switch(row->hitPar[1]){case 0:hit=true;break;case 1:hit=Undead(target);break;case 2:hit=Demon(target);break;case 3:hit=Demon(target)||Undead(target);break;}break;default:return 4;}if(hit)return(row->hitPar[2]==2||row->hitPar[2]==3)?3:2;return row->hitPar[11]>0?2:4;}
