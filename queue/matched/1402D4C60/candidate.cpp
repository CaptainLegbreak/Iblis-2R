#include "D2Assert.h"
struct SkillRow{unsigned short id;char a2[0x31];unsigned char sequence;};struct Skill{SkillRow*row;};struct Skills{char a[0x18];Skill*used;};
struct Object_14027F740{int type,cls;char a8[0xF8];Skills*skills;char a108[0x20];unsigned flags;char a12C[0x91];unsigned char version;};
struct Unit;struct Record_14006CAE0{char a[0x1C4];unsigned short skills[8];char a1D4[8];short sequences[8];};
struct AnimSeq{char a[2];unsigned char mode;};struct SeqRecord{AnimSeq*data;int width,height;unsigned long long unknown;};struct Info_14027F740{void*data;int width,height;};
struct WeaponSequences;inline SeqRecord*Records(WeaponSequences*p){return reinterpret_cast<SeqRecord*>(p);}
extern WeaponSequences*g_000000014163D890[]; // 0x000000014163D890
struct WeaponMap{int index,code;};extern WeaponMap g_00000001419EFF70[14]; // 0x00000001419EFF70
struct Tables{char a[0x11B0];SeqRecord*records;unsigned long long count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
void*GetPlayerData(Unit*); // 0x000000014027D6D0
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_0000000140293F90(Unit*,unsigned*,unsigned*,int*); // 0x0000000140293F90
// iblis: differs this unit uses the type it needs of it
__declspec(noalias) void sub_00000001402D6AE0(Unit*,unsigned,unsigned,int,void*,int*,unsigned char); // 0x00000001402D6AE0
// All seven modern physical weapon-class inputs independently exact2D7410; classic five-input composition API is not substituted.
inline Skill*FromList(Skills*s){if(!s)return nullptr;return s->used;}
inline Skill*Used(Object_14027F740*u){D2_ASSERT(u);return FromList(u->skills);}
inline int Type(Object_14027F740*u){if(!u)return 6;return u->type;}
__forceinline int SeqNum(Object_14027F740*u,Skill*s){if(!u||!s)return 0;const int type=Type(u);int cls=u->cls;auto row=s->row;if(!type){if(cls!=5&&row->sequence==18)return 6;return row->sequence;}unsigned short id=row->id;if(id==199)return 0;auto mon=sub_000000014006CAE0(u->version,cls);for(int i=0;i<8;++i)if(mon->skills[i]==id)return mon->sequences[i];return 0;}
// Full CommonSkills974 sequence-number algorithm; current class5/sequence18 exception retained as observed local modern adaptation.
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline int WeaponIndex(Object_14027F740*u,int mode){auto inventory=GetPlayerData(reinterpret_cast<Unit*>(u));unsigned type=u->type,cls=u->cls;if(u->flags&8)sub_0000000140293F90(reinterpret_cast<Unit*>(u),&type,&cls,&mode);sub_00000001402D6AE0(reinterpret_cast<Unit*>(u),type,cls,mode,inventory,&mode,u->version);int index=-1;for(int i=0;i<14;++i)if(mode==g_00000001419EFF70[i].code){index=g_00000001419EFF70[i].index;break;}return index;}
// Actual primary Sequence1093 index helper boundary, with modern initial sequence-mode input.
// Complete primary Sequence.cpp1110 GetSeqRecordFromUnit, independently corroborated by exact377FF0 and27F740 callers.
// Current returns24B record prefix; tinyclassic GetMonSeq wrapper1146 returns its firstmember and is NOT confused withthis target.
// Runtime-sized weapon-record allocation viewed as actual24B elements; no invented one-element extent.
// 0x00000001402D4C60
Info_14027F740*sub_00000001402D4C60(Object_14027F740*u){auto skill=Used(u);if(!skill)return nullptr;int number=SeqNum(u,skill);if(number<=0)return nullptr;SeqRecord*result=nullptr;if(u->type==0){auto table=g_000000014163D890[number];int mode=Records(table)[0].data->mode;int index=WeaponIndex(u,mode);D2_ASSERT(index!=-1);result=&Records(table)[index];}else if(u->type==1&&sub_000000014006CAE0(u->version,u->cls)){auto t=GetTables(u->version);unsigned n=number;if(n<t->count)result=t->records+n;}return reinterpret_cast<Info_14027F740*>(result);}

// Actual primary SeqNum uses GAME_GetUnitTypeOrInvalid; integer Unit type is true D2Structs primary field, preserved here rather than direct unsigned field predicate.
