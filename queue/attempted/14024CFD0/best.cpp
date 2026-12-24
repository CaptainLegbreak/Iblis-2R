#include "D2Assert.h"
struct Unit{int type;char p[0x124];unsigned flags;char p12C[0x91];unsigned char version;};
struct StateRecord{char p[0x2D];unsigned char gfxType;short gfxClass;char p30[0x14];};
struct DataTables{char p[0x2C8];StateRecord* states;unsigned long long stateCount;char p2D8[0x1C8];short* transforms;unsigned long long transformCount;};
struct Slot{DataTables* data;void* unused;};
extern Slot g_0000000141D259C0[4]; // 0x0000000141D259C0
extern const int g_000000014163C910[]; // 0x000000014163C910
extern const int g_000000014163C7A0[]; // 0x000000014163C7A0
extern const unsigned g_0000000141578EC0[8]; // 0x0000000141578EC0
struct Linked_140067150{char p[0xF0];unsigned char modeFlags[4];};
Linked_140067150* sub_0000000140067150(unsigned char,int); // 0x0000000140067150
int sub_0000000140255660(Unit*,int); // 0x0000000140255660
// iblis: differs equivalent partial Unit pointer view, same state-check int ABI.
// Complete source Skills.cpp2067 fallback transitions; record access is canonical version-aware opaque getter.
__forceinline int ValidateMode(unsigned char version,int monster,int mode){
 while(1){auto record=sub_0000000140067150(version,monster);unsigned flag=record?(record->modeFlags[mode>>3]&g_0000000141578EC0[mode&7]):0;
 if(flag)return mode;
 switch(mode){case 1:return mode;case 15:mode=2;continue;case 9:case 10:case 11:mode=8;continue;case 5:case 7:mode=4;continue;case 6:mode=3;continue;default:mode=1;continue;}
 }
}
// Full ordinary ConvertMode source Skills.cpp2126. Modern canonical four-slot ABI omits obsolete file/line debug metadata; established submitted callers use all four slots.
// Modern monster-to-monster transform validates current mode against new monster flags, the same complete primary fallback operation.
// 0x000000014024CFD0
void sub_000000014024CFD0(Unit* u,int* type,int* cls,int* mode){
 if(!u||!(u->flags&8))return;
 auto version=u->version;D2_ASSERT(version>=1&&version<=3);
 auto& slot=g_0000000141D259C0[version];
 auto begin=slot.data->transforms;auto end=begin+slot.data->transformCount;
 for(auto p=begin;p!=end;++p){int state=*p;if(sub_0000000140255660(u,state)){
 StateRecord* record=nullptr;if(state>=0&&(unsigned long long)state<slot.data->stateCount)record=slot.data->states+state;
 if(record){switch(record->gfxType){
 case 2:{const bool wasMonster=u->type==1;const int id=record->gfxClass;*cls=id;*type=0;if(wasMonster)*mode=(id==6&&*mode==4)?12:g_000000014163C910[*mode];return;}
 case 1:{const int sourceType=u->type;const int id=record->gfxClass;*cls=id;*type=1;if(sourceType==0)*mode=ValidateMode(version,id,g_000000014163C7A0[*mode]);else if(sourceType==1)*mode=ValidateMode(version,id,*mode);return;}
 }}
 }}
}
