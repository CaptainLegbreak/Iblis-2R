#include "D2Assert.h"
struct D2UnitStrc;
struct Data{char gap[0xC];short skill,level;char gap10[0x20];int targetX,targetY;};
struct Seed{unsigned low,high;};
struct Unit{int type,cls,id,mode;Data*data;char gap18[0x10];Seed seed;char gap30[0xF4];unsigned flags;char gap128[4];int castId;char gap130[0x8D];unsigned char version;};
struct Record_1400DD730{char gap[0x4E];short sub[3];char gap54[0x3C];int hitParams[3];char gap9C[0x10];int hitCalc;char gapB0[0xC];int fallbackCalc;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
// iblis: differs same actual460B Missile record, full source hitSub4E/50/52 andhitParams90/94 projection.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
// Labelled unsigned32 class-value view preserves actual field bits and all-ones null sentinel at canonical signed boundary.
inline unsigned Class(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->cls);}
inline int Skill(Unit*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
inline int Level(Unit*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
inline unsigned Extra(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->castId);}
struct SkillRow{char gap[0x190];int calc0;};
SkillRow*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs actual Skills calc190 projection of same source-known row.
Unit*sub_000000014006EC60(Unit*); // 0x14006EC60
struct Object_1402019A0;int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
int sub_00000001402C1B20(unsigned char,Unit*,Unit*,int,int,int); // 0x1402C1B20
// Actual source-known MISSILE_EvaluateMissileFormula sixmodern slots dataset/self/owner/calc/class/level; unchanged opaque.
void sub_0000000140116F20(Unit*,int*,int,int,int,int); // 0x140116F20
// Actual full primary pure local SpawnMissilesInRange sixinputs, caller valid initialized prefix count retained; API opaque.
// Full primary Missile.cpp3617, validated ClientHit12. Current fallback uses second row formulaBC/level-1, labelled modern local source adaptation.
// 0x1401236C0
int sub_00000001401236C0(Unit*u,Unit*unused){auto v=Version(u);auto row=sub_00000001400DD730(v,static_cast<int>(Class(u)));if(!row)return 1;int skill=Skill(u),level=Level(u);auto skills=sub_000000014006CD90(v,skill);if(!skills)return 1;int sub[3];int count=0;int*out=sub;const short*cur=row->sub;for(;count<3;++count){short id=*cur;if(id<0)break;*out++=id;++cur;}if(count<=0)return 1;int param=row->hitParams[0];if(param<=0){int calc=skills->calc0;auto owner=sub_000000014006EC60(u);param=sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(owner),calc,skill,level);if(param<1)param=1;}int id=static_cast<int>(Class(u));int hitCalc=row->hitCalc;auto owner=sub_000000014006EC60(u);int range=sub_00000001402C1B20(v,u,owner,hitCalc,id,level);if(range<=0){int fallbackId=static_cast<int>(Class(u));int calc=row->fallbackCalc;auto owner=sub_000000014006EC60(u);range=sub_00000001402C1B20(v,u,owner,calc,fallbackId,level-1);}sub_0000000140116F20(u,sub,count,param,range,row->hitParams[1]);return 1;}
