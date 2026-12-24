#include "D2Assert.h"
// Complete Composit.cpp376 path-token formatter, modern capacity and dataset g_aDataTables.
// All external APIs stay opaque. No file access or resource loading occurs here.
struct Unit;
struct Record_1400670E0 { char data[0x1FC]; };
struct MonsterStats;
struct Record_14028E3A0 { char data[0x24]; };
Record_1400670E0* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
MonsterStats* sub_0000000140067150(unsigned char,int); // 0x0000000140067150
Record_14028E3A0* sub_000000014028E3A0(unsigned char,unsigned int); // 0x000000014028E3A0
int sub_000000014028EE00(Unit*,unsigned int,unsigned int,int,void*,int*,unsigned char); // 0x000000014028EE00
// iblis: differs Complete primary Composit.cpp returns weapon-class code, independently exact 289020 uses this int return; current owned calls store EAX through weapon. All seven input g_aDataTables unchanged.
int sub_000000014005FAE0(void*,void*,const char*,...); // 0x000000014005FAE0
struct Token { char name[32]; unsigned code; };
struct D2DataTablesStrc { char prefix[0x1A08]; unsigned long long playerCount; void* unused10; Token* playerType; Token* playerMode; char gap28[0x30]; unsigned long long objectCount; void* unused60; Token* objectType; Token* objectMode; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* table; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
struct Override { unsigned code; int mode; };
Override playerOverrides[2]={{0x20206867,18},{0x20206867,19}}; // 0x0000000141C3A2C8
Override monsterOverrides[1]={{0x20206867,13}}; // 0x0000000141C3A2D8
static __forceinline D2DataTablesStrc* GetD2DataTablesStrc(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
static __forceinline Token* PlayerToken(unsigned char v,unsigned index,bool mode){auto t=GetD2DataTablesStrc(v);if(index>=t->playerCount)return nullptr;return &(mode?t->playerMode:t->playerType)[index];}
static __forceinline Token* ObjectToken(unsigned char v,unsigned index,bool mode){auto t=GetD2DataTablesStrc(v);if(index>=t->objectCount)return nullptr;return &(mode?t->objectMode:t->objectType)[index];}
#define TOKEN_CHAR(c) ((char)(c)==0x20?0:(char)(c))
static __forceinline void Format(char* path,unsigned long long capacity,unsigned cls,unsigned mode,int* weapon,const char* prefix,int full,char* w,char* c,char* m){
 w[0]=TOKEN_CHAR(((char*)weapon)[0]);w[1]=TOKEN_CHAR(((char*)weapon)[1]);w[2]=TOKEN_CHAR(((char*)weapon)[2]);w[3]=0;
 c[0]=TOKEN_CHAR(((char*)&cls)[0]);c[1]=TOKEN_CHAR(((char*)&cls)[1]);c[2]=TOKEN_CHAR(((char*)&cls)[2]);c[3]=0;
 m[0]=TOKEN_CHAR(((char*)&mode)[0]);m[1]=TOKEN_CHAR(((char*)&mode)[1]);m[2]=TOKEN_CHAR(((char*)&mode)[2]);m[3]=0;
 if(full)sub_000000014005FAE0(path,(void*)capacity,"%s\\%s\\COF\\%s%s%s.COF",prefix,c,c,m,w);
 else sub_000000014005FAE0(path,(void*)capacity,"%s%s%s",c,m,w);
}
// 0x000000014028E6A0
void sub_000000014028E6A0(Unit* unit,int cls,int mode,int type,void* inv,char* path,unsigned long long capacity,int* weapon,int full,int determine,unsigned char version){
 unsigned clsCode,modeCode;char wo[4],co[4],mo[4];
 switch(type){
 case 0:{char w[4],c[4],m[4];
 auto clsRecord=PlayerToken(version,cls,false);D2_ASSERT(clsRecord);clsCode=clsRecord->code;
 auto modeRecord=PlayerToken(version,mode,true);D2_ASSERT(modeRecord);modeCode=modeRecord->code;
 if(determine){if(mode&&mode!=17){int weaponId;*weapon=sub_000000014028EE00(unit,0,cls,mode,inv,&weaponId,version);}else *weapon=0x20687468;}
 for(unsigned i=0;i<2;++i)if(mode==playerOverrides[i].mode)modeCode=playerOverrides[i].code;
 if(mode==11&&*weapon!=0x20736831&&*weapon!=0x20746831&&*weapon!=0x20736A31&&*weapon!=0x20746A31&&*weapon!=0x20737331&&*weapon!=0x20747331)*weapon=0x20687468;
 Format(path,capacity,clsCode,modeCode,weapon,"data\\global\\CHARS",full,w,c,m);return;}
 case 1:{char w[4],c[4],m[4];auto record=sub_00000001400670E0(version,cls);if(!record)return;
 clsCode=*(unsigned*)(record->data+0x44);auto modeRecord=sub_000000014028E3A0(version,mode);D2_ASSERT(modeRecord);modeCode=((Token*)modeRecord)->code;
 if(mode&&mode!=12){int weaponId;*weapon=sub_000000014028EE00(unit,1,cls,mode,inv,&weaponId,version);}
 else{auto flags=sub_0000000140067150(version,cls);if(flags&&(*((unsigned char*)flags+6)&1)){int weaponId;*weapon=sub_000000014028EE00(unit,1,cls,mode,inv,&weaponId,version);}else *weapon=0x20687468;}
 for(unsigned i=0;i<1;++i)if(mode==monsterOverrides[i].mode)modeCode=monsterOverrides[i].code;
 Format(path,capacity,clsCode,modeCode,weapon,"data\\global\\monsters",full,w,c,m);return;}
 case 2:{clsCode=ObjectToken(version,cls,false)->code;modeCode=ObjectToken(version,mode,true)->code;int weaponId;*weapon=sub_000000014028EE00(unit,2,cls,mode,inv,&weaponId,version);break;}
 default:return;
 }
 Format(path,capacity,clsCode,modeCode,weapon,"data\\global\\objects",full,wo,co,mo);
}
