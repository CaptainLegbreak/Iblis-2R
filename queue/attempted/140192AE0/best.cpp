#include "D2Assert.h"
extern "C" void* __cdecl memcpy(void*,const void*,unsigned long long);
#pragma intrinsic(memcpy)
// Full primary SkillBar225/627; modern local caches and80B Skill fields corroborated current callers/AddSkill.
struct Unit;struct D2ActiveRoomStrc;
struct Point16{unsigned short x,y;};
struct Path{unsigned short r0,x,r4,y;char gap8[8];unsigned short targetX,targetY;char gap14[0x20];int count;char gap38[8];Unit*owner;unsigned flags;int mode;int type,previous;char gap58[0xC];unsigned collisionMask;char gap68[8];Unit*target;char gap78[0x28];int velocity;int gapA4;int velocity2;char gapAC[0x10];unsigned short newDistance;char gapBE[6];int clearC4;Point16 points[78];};
struct Record_1401B7560{short id;char gap2[0x156];short sound;char gap15A[0x5E];int firstParam;};
struct Skill{Record_1401B7560*record;Skill*next;int mode;unsigned flags;int cachedX18,cachedY1C,counter20,param1,param2,param3,param4;unsigned short auxiliary34,reserved36;int level,bonus,quantity,owner,charges,exclude;};
static_assert(sizeof(Skill)==80,"actual shared Skill80");
struct Skills{Skill*first,*left,*right,*used;};
struct Unit{int type;int cls,id,mode;char gap10[0x28];Path*path;char gap40[0x48];struct StatList*stats;char gap90[0x29];unsigned char savedPosition;char gapBA[0x1A];unsigned short savedX,savedY;char gapD8[0x28];Skills*skills;char gap108[0x70];unsigned cachedType;int cachedClass,width,height;char gap188[0x35];unsigned char version;};
struct Level{char prefix[0x1F8];int id;};struct DrlgRoom{char prefix[0x90];Level*level;};struct D2ActiveRoomStrc{char prefix[0x18];DrlgRoom*drlg;};
struct Point{int x,y;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
Unit*sub_000000014006B290(int); // 0x14006B290
// Source-known unchanged CUNIT local-player API OPAQUE, protected body never inspected/reconstructed.
extern int g_PlayerIndex; // 0x141DD2314
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
// Canonical opaque API retained, actual Unit result prefix independently verified1B7730.
D2ActiveRoomStrc*UNITS_GetRoom(Unit*); // 0x140237CA0
// iblis: differs same actual Unit identity.
int sub_0000000140180A70(Unit*,int*,int*); // 0x140180A70
// iblis: differs same actual Unit identity.
void sub_0000000140185220(Unit*); // 0x140185220
// Source-known AttachMoveSkillEndList, keptopaque.
int sub_0000000140226030(Unit*); // 0x140226030
// Source-known collisionpattern API keptopaque.
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc*,int,int,int,unsigned); // 0x140264740
// iblis: differs same actual Room identity and allfive pattern-mask inputs.
__forceinline Unit*Target(Unit*u){return reinterpret_cast<Unit*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));}
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline Skill*Used(Unit*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
__forceinline Skill*Highest(Unit*u,int id){D2_ASSERT(u);if(!u->skills)return nullptr;auto s=u->skills->first;Skill*best=nullptr;for(;s;s=s->next){if(s->record->id==id&&!s->exclude){if(!best)best=s;else if(s->owner==-1)best=s;else if(best->owner!=-1){if(s->level>best->level)best=s;}}}return best;}
// Source-known CanLeapTo, no helperbody reconstruction.
int sub_000000014023C940(Unit*,Unit*); // 0x14023C940
// Source-known actual melee-range acquisition wrapper, keptopaque.
int sub_000000014023C6E0(Unit*,Unit*,int,int); // 0x14023C6E0
// Source-known actual melee-range comparison core, allfour modernslots.
int sub_000000014018F7C0(Unit*,Unit*); // 0x14018F7C0
// iblis: differs same actual two Unit prefix identities, canonical targetevent API staysopaque.
// Source-known player-speech API, actual modern20 speechId.
struct Room_140263330;
// Fullprimary PathMisc707 RayTrace role +knownKnockbackServer seven-slot proof, helperopaque.

void sub_0000000140225E40(Path*,int); // 0x140225E40
bool sub_0000000140185B70(Unit*,Path*); // 0x140185B70
// iblis: differs ordinary ClientCalculatePath returns actual AL truth value; both source-known inputs preserved.
void sub_00000001401857E0(Unit*,int); // 0x1401857E0
struct Record_14006E750{char prefix[0x3c];unsigned char walk,run;};
Record_14006E750*sub_000000014006E750(unsigned char,int); // 0x14006E750
struct MonRow{char prefix[0x68];short velocity,run;};
MonRow*sub_00000001400670E0(unsigned char,int); // 0x1400670E0
// iblis: differs actual consumed CharStats walk3C/MonStats velocity68 projections.
__forceinline int Type(Unit*u){if(!u)return 6;return u->type;}
__forceinline Path*Dynamic(Unit*u){D2_ASSERT(u->type!=5);return u->path;}
__forceinline void Velocity(Path*p,int v){auto owner=p->owner;if(owner){auto list=owner->skills;if(list){auto skill=list->used;if(skill&&(skill->flags&0x1000))return;}}if(v!=p->velocity)p->mode=15;p->velocity=v;p->velocity2=v;}

struct Tables{char prefix[0x2D0];int stateCount;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16B dataset slot/stateCount2D0 prefix.
struct StatList{char gap0[0x1C];int flags;char gap20[0xB14];unsigned stateMask;};
struct SoundRow{char prefix[0x44];int sounds[4];};
SoundRow*sub_000000014026ED70(unsigned char,int); // 0x14026ED70
// ordinary MonSound lookup, full primary monster skill-sound flow.
void sub_00000001400F0180(int,void*,void*,void*,bool); // 0x1400F0180
struct Unit_14006C370;
void sub_000000014006C370(Unit_14006C370*,int); // 0x14006C370
struct StatRecord;struct Record_1400DD5D0;
Record_1400DD5D0*sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x14020BB70
char*Events(); // 0x140244490
void Notify(char*,const bool*); // 0x14006E4A0
// Modern local visual-event API, identical opaque declarations used by matched0E7A30/10CEC0; no implementation work.
int sub_0000000140184CF0(Unit*,Unit*); // 0x140184CF0
// iblis: differs actual player/target event caller slots retained; opaque primary RaiseTargetUnitEvent.
__forceinline int Stat(Unit*u,int id){auto list=u->stats;if(!list)return 0;auto record=sub_00000001400DD5D0(u->version,id);if(!record)return 0;return GetTotal(list,id<<16,reinterpret_cast<StatRecord*>(record));}
__forceinline bool Uninterruptible(Unit*u){int type=u->type;if(type==0||type==1||type==3){auto v=u->version;D2_ASSERT(v>=1&&v<=3);if(g_aDataTables[v].t->stateCount>54){auto list=u->stats;if(list&&list->flags<0)return(list->stateMask&0x400000)!=0;}}return false;}
__forceinline int MonSound(Unit*u,int id){auto v=Version(u);auto row=sub_00000001400670E0(v,u->cls);if(!row)return 0;short soundId;memcpy(&soundId,reinterpret_cast<const char*>(row)+0x48,2);auto sound=sub_000000014026ED70(v,soundId);if(!sound)return 0;int result=0;for(int i=0;i<8;++i){short skill;memcpy(&skill,reinterpret_cast<const char*>(row)+0x1C4+2*i,2);if(skill==id){switch(i){case 0:result=sound->sounds[0];break;case 1:result=sound->sounds[1];break;case 2:result=sound->sounds[2];break;case 3:result=sound->sounds[3];break;}}}return result;}
static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier)) / nDivisor;
}
// Complete primary SkillsPal137; labelled modern target-id fields, source-known local visual notification and distance20 retained.
// 0x140192AE0
int sub_0000000140192AE0(Unit*u,int id,int unusedLevel){auto skill=Used(u);if(!skill)return 0;auto version=Version(u);auto row=sub_0000000140067390(version,id);if(!row)return 0;if(skill->record->id==id&&u==sub_000000014006B290(g_PlayerIndex)&&(skill->flags&1))return 0;auto path=Dynamic(u);if(!path)return 0;auto target=Target(u);if(Type(u)==0){int range=sub_000000014023C940(u,target);if(target&&sub_000000014023C6E0(u,target,range,0))return sub_0000000140184CF0(u,target);}if(Type(u)==0){if(row->sound>0)sub_00000001400F0180(row->sound,u,nullptr,nullptr,false);}else if(Type(u)==1){int sound=MonSound(u,id);if(sound>0)sub_00000001400F0180(sound,u,nullptr,nullptr,false);}if(target&&!Uninterruptible(target)){skill->param3=Type(target);skill->param4=target->id;}else{skill->param3=6;skill->param4=0;}int velocity=256;skill->param2=7;if(Type(u)==0){auto c=sub_000000014006E750(version,u->cls);if(c)velocity=c->run<<8;}else{auto m=sub_00000001400670E0(version,u->cls);if(m){velocity=m->run<<8;if(u->cls==211)skill->param2=15;path->newDistance=0x1414;}}int bonus=Stat(u,67);bonus=bonus>50?bonus:50;auto again=sub_0000000140067390(version,id);int base=again?again->firstParam:0;Velocity(path,DATATBLS_ApplyRatio(velocity,base+bonus,100));path->flags=(path->flags&0xFFFA19FF)|0x21900;path->type=7;path->clearC4=0;D2_ASSERT(path->previous!=11);D2_ASSERT(path->previous!=8);sub_0000000140185B70(u,path);if(target)sub_000000014006C370(reinterpret_cast<Unit_14006C370*>(u),1);skill->flags=0x1001;skill->param1=0;sub_0000000140185220(u);auto events=Events();Unit*value=u;Notify(events+0x168,reinterpret_cast<const bool*>(&value));return 1;}
