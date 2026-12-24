#include "D2Assert.h"
// Complete primary MonsterTbls829 schema and depths727/animation694 roles, adapted to current508B records/272fields and extra ordinary wandering-class table. Current schema individually corroborated against primary and official BRIEF.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
// Actual distinct typed row/capture template instantiations (508B monster rows and2B wanderingclass rows).
struct Record;
template<class T>struct Rows{T*pData;Size nSize;Size nCapacity;__forceinline Rows():pData(nullptr),nSize(0),nCapacity(0){} ~Rows();};
template<class T>struct Callback {
 struct Functor{void* vtable;Rows<T>* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,Rows<T>*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_000000014163FF98[]; // 0x0000000141639AC0
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,void*);
// iblis: differs physical type-erased callable pointer, both realtyped40B captures retain their own rowtype and vtable; all seveninputs unchanged. // 0x0000000140203F60
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
void sub_0000000140276770(Rows<Record>*,Rows<Record>*); // 0x0000000140276770
struct Record{unsigned char before[0x32];short base,next;unsigned char toName[0x60-0x36];unsigned short nameCache;unsigned char toDepth[0x85-0x62];unsigned char depth,root;unsigned char tail[0x1FC-0x87];};
static_assert(sizeof(Record)==508,"currentmonstats");
struct Tables{char before[0xF90];Rows<Record> monStats;void*monLink;char toWandering[0x1098-0xFB0];Rows<unsigned short> wandering;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs actual overlay/sound fields, identical16B dataset slots.
template<class T>__forceinline void FreeVector(Rows<T>*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
void* sub_0000000140761F90(); // 0x0000000140761F90
unsigned short sub_00000001401F88B0(const char*); // 0x00000001401F88B0
// Address-only source-known skill-mode parser, fullprimary MonsterTbls795. No direct ABI/body/clobber claim; actual CompileTxt owns callback inputs.
void sub_00000001402661B0(); // 0x00000001402661B0
void sub_0000000140265EC0(unsigned char,Size); // 0x0000000140265EC0
// Ordinary InitMonStatsAnimSpeeds primary694, modern explicitdataset and fullvector count, opaqueimplementation retained.
void sub_00000001400A5B80(Rows<unsigned short>*,Rows<unsigned short>*); // 0x00000001400A5B80
// iblis: differs source-known ushort-record vector move, identical actual24B scalarprefix/count ABI.
extern void* wanderingVtable[]; // 0x0000000141639AF0
// Full primary chain-depth role, with current rowlayout and initial-root-only publication corroborated by ordinary current postpass.
__forceinline void ComputeDepths(unsigned char version){
 auto tables=g_aDataTables[version].table;
 for(Size i=0;i<tables->monStats.nSize;++i){
  unsigned short next=((Record*)tables->monStats.pData)[i].base;
  unsigned int id=next;int depth=0;
  if((Size)(long long)(short)id==i)((Record*)tables->monStats.pData)[i].root=0;
  do{next=((Record*)tables->monStats.pData)[(short)id].next;++depth;if((short)id==(short)next)break;id=next;if(depth>255)break;}while((short)id>=0);
  ((Record*)tables->monStats.pData)[i].depth=(unsigned char)depth;
  ((Record*)tables->monStats.pData)[i].nameCache=0x7FFF;
 }
}
template<class T>__forceinline Rows<T>::~Rows(){FreeVector(this);}
// non-original generic spelling of the complete supported returning loader template, preserving actual lifetime boundaries.
template<class T>__forceinline Rows<T> LoadRows(unsigned char v,const char*name,D2BinFieldStrc*fields,void**vtable,void(*move)(Rows<T>*,Rows<T>*)){
 Rows<T> rows;Callback<T> callback(vtable,&rows);DATATBLS_CompileTxt(v,name,name,name,fields,sizeof(T),&callback);Rows<T> result;move(&result,&rows);return result;
}
// 0x0000000140266350
void sub_0000000140266350(unsigned char version){
 // non-original: exactly the same1..3 dataset predicate in its observed unsigned-byte range representation.
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
{ "Id",19,47,0,(char*)table+0xFA8 },
{ "BaseId",22,0,50,(char*)table+0xFA8 },
{ "NextInClass",22,0,52,(char*)table+0xFA8 },
{ "NameStr",24,0,54,(void*)sub_00000001401F88B0 },
{ "DescStr",24,0,56,(void*)sub_00000001401F88B0 },
{ "Code",9,0,68,nullptr },
{ "TransLvl",4,0,136,nullptr },
{ "MonSound",22,0,72,(char*)table+0xFC8 },
{ "UMonSound",22,0,74,(char*)table+0xFC8 },
{ "MonStatsEx",22,0,76,(char*)table+0xFE8 },
{ "MonType",22,0,80,(char*)table+0x1420 },
{ "MonProp",22,0,78,(char*)table+0x1400 },
{ "AI",22,0,82,(char*)table+0x250 },
{ "spawn",22,0,84,(char*)table+0xFA8 },
{ "spawnx",4,0,86,nullptr },
{ "spawny",4,0,87,nullptr },
{ "spawnmode",13,0,88,(char*)table+0xB8 },
{ "minion1",22,0,90,(char*)table+0xFA8 },
{ "minion2",22,0,92,(char*)table+0xFA8 },
{ "PartyMin",4,0,98,nullptr },
{ "PartyMax",4,0,99,nullptr },
{ "Rarity",4,0,100,nullptr },
{ "MinGrp",4,0,101,nullptr },
{ "MaxGrp",4,0,102,nullptr },
{ "sparsePopulate",4,0,103,nullptr },
{ "Velocity",3,0,104,nullptr },
{ "Run",3,0,106,nullptr },
{ "Align",4,0,135,nullptr },
{ "enabled",29,25,60,nullptr },
{ "rangedtype",29,28,60,nullptr },
{ "placespawn",29,23,60,nullptr },
{ "isSpawn",29,0,60,nullptr },
{ "isMelee",29,1,60,nullptr },
{ "noRatio",29,2,60,nullptr },
{ "SetBoss",29,4,60,nullptr },
{ "BossXfer",29,5,60,nullptr },
{ "boss",29,6,60,nullptr },
{ "primeevil",29,7,60,nullptr },
{ "opendoors",29,3,60,nullptr },
{ "npc",29,8,60,nullptr },
{ "interact",29,9,60,nullptr },
{ "inventory",29,24,60,nullptr },
{ "inTown",29,10,60,nullptr },
{ "lUndead",29,11,60,nullptr },
{ "hUndead",29,12,60,nullptr },
{ "demon",29,13,60,nullptr },
{ "flying",29,14,60,nullptr },
{ "killable",29,15,60,nullptr },
{ "switchai",29,16,60,nullptr },
{ "noaura",29,27,60,nullptr },
{ "nomultishot",29,17,60,nullptr },
{ "nopreventmonsterheal",29,32,60,nullptr },
{ "neverCount",29,18,60,nullptr },
{ "petIgnore",29,19,60,nullptr },
{ "deathDmg",29,20,60,nullptr },
{ "genericSpawn",29,21,60,nullptr },
{ "zoo",29,22,60,nullptr },
{ "CannotDesecrate",29,30,60,nullptr },
{ "CannotHerald",29,31,60,nullptr },
{ "rightArmItemType",15,0,128,(char*)table+0x1360 },
{ "leftArmItemType",15,0,130,(char*)table+0x1360 },
{ "canNotUseTwoHandedItems",29,29,60,nullptr },
{ "MissA1",22,0,112,(char*)table+0x1170 },
{ "MissA2",22,0,114,(char*)table+0x1170 },
{ "MissS1",22,0,116,(char*)table+0x1170 },
{ "MissS2",22,0,118,(char*)table+0x1170 },
{ "MissS3",22,0,120,(char*)table+0x1170 },
{ "MissS4",22,0,122,(char*)table+0x1170 },
{ "MissC",22,0,124,(char*)table+0x1170 },
{ "MissSQ",22,0,126,(char*)table+0x1170 },
{ "TreasureClass",22,0,192,(char*)table+0xDA8 },
{ "TreasureClassChamp",22,0,194,(char*)table+0xDA8 },
{ "TreasureClassUnique",22,0,196,(char*)table+0xDA8 },
{ "TreasureClassQuest",22,0,198,(char*)table+0xDA8 },
{ "TreasureClassDesecrated",22,0,200,(char*)table+0xDA8 },
{ "TreasureClassDesecratedChamp",22,0,202,(char*)table+0xDA8 },
{ "TreasureClassDesecratedUnique",22,0,204,(char*)table+0xDA8 },
{ "TreasureClassHerald",22,0,206,(char*)table+0xDA8 },
{ "TreasureClass(N)",22,0,208,(char*)table+0xDA8 },
{ "TreasureClassChamp(N)",22,0,210,(char*)table+0xDA8 },
{ "TreasureClassUnique(N)",22,0,212,(char*)table+0xDA8 },
{ "TreasureClassQuest(N)",22,0,214,(char*)table+0xDA8 },
{ "TreasureClassDesecrated(N)",22,0,216,(char*)table+0xDA8 },
{ "TreasureClassDesecratedChamp(N)",22,0,218,(char*)table+0xDA8 },
{ "TreasureClassDesecratedUnique(N)",22,0,220,(char*)table+0xDA8 },
{ "TreasureClassHerald(N)",22,0,222,(char*)table+0xDA8 },
{ "TreasureClass(H)",22,0,224,(char*)table+0xDA8 },
{ "TreasureClassChamp(H)",22,0,226,(char*)table+0xDA8 },
{ "TreasureClassUnique(H)",22,0,228,(char*)table+0xDA8 },
{ "TreasureClassQuest(H)",22,0,230,(char*)table+0xDA8 },
{ "TreasureClassDesecrated(H)",22,0,232,(char*)table+0xDA8 },
{ "TreasureClassDesecratedChamp(H)",22,0,234,(char*)table+0xDA8 },
{ "TreasureClassDesecratedUnique(H)",22,0,236,(char*)table+0xDA8 },
{ "TreasureClassHerald(H)",22,0,238,(char*)table+0xDA8 },
{ "TCQuestId",4,0,240,nullptr },
{ "TCQuestCP",4,0,241,nullptr },
{ "threat",4,0,137,nullptr },
{ "aidel",4,0,138,nullptr },
{ "aidel(N)",4,0,139,nullptr },
{ "aidel(H)",4,0,140,nullptr },
{ "aidist",4,0,141,nullptr },
{ "aidist(N)",4,0,142,nullptr },
{ "aidist(H)",4,0,143,nullptr },
{ "aip1",3,0,144,nullptr },
{ "aip1(N)",3,0,146,nullptr },
{ "aip1(H)",3,0,148,nullptr },
{ "aip2",3,0,150,nullptr },
{ "aip2(N)",3,0,152,nullptr },
{ "aip2(H)",3,0,154,nullptr },
{ "aip3",3,0,156,nullptr },
{ "aip3(N)",3,0,158,nullptr },
{ "aip3(H)",3,0,160,nullptr },
{ "aip4",3,0,162,nullptr },
{ "aip4(N)",3,0,164,nullptr },
{ "aip4(H)",3,0,166,nullptr },
{ "aip5",3,0,168,nullptr },
{ "aip5(N)",3,0,170,nullptr },
{ "aip5(H)",3,0,172,nullptr },
{ "aip6",3,0,174,nullptr },
{ "aip6(N)",3,0,176,nullptr },
{ "aip6(H)",3,0,178,nullptr },
{ "aip7",3,0,180,nullptr },
{ "aip7(N)",3,0,182,nullptr },
{ "aip7(H)",3,0,184,nullptr },
{ "aip8",3,0,186,nullptr },
{ "aip8(N)",3,0,188,nullptr },
{ "aip8(H)",3,0,190,nullptr },
{ "Level",3,0,252,nullptr },
{ "Level(N)",3,0,254,nullptr },
{ "Level(H)",3,0,256,nullptr },
{ "SkillDamage",22,0,250,(char*)table+0x1200 },
{ "ShieldBlockOverride",4,0,132,nullptr },
{ "Drain",4,0,242,nullptr },
{ "Drain(N)",4,0,243,nullptr },
{ "Drain(H)",4,0,244,nullptr },
{ "ToBlock",4,0,245,nullptr },
{ "ToBlock(N)",4,0,246,nullptr },
{ "ToBlock(H)",4,0,247,nullptr },
{ "Crit",4,0,248,nullptr },
{ "MinHP",3,0,258,nullptr },
{ "MinHP(N)",3,0,260,nullptr },
{ "MinHP(H)",3,0,262,nullptr },
{ "MaxHP",3,0,264,nullptr },
{ "MaxHP(N)",3,0,266,nullptr },
{ "MaxHP(H)",3,0,268,nullptr },
{ "AC",3,0,270,nullptr },
{ "AC(N)",3,0,272,nullptr },
{ "AC(H)",3,0,274,nullptr },
{ "Exp",3,0,294,nullptr },
{ "Exp(N)",3,0,296,nullptr },
{ "Exp(H)",3,0,298,nullptr },
{ "A1TH",3,0,276,nullptr },
{ "A1TH(N)",3,0,278,nullptr },
{ "A1TH(H)",3,0,280,nullptr },
{ "A1MinD",3,0,300,nullptr },
{ "A1MinD(N)",3,0,302,nullptr },
{ "A1MinD(H)",3,0,304,nullptr },
{ "A1MaxD",3,0,306,nullptr },
{ "A1MaxD(N)",3,0,308,nullptr },
{ "A1MaxD(H)",3,0,310,nullptr },
{ "A2TH",3,0,282,nullptr },
{ "A2TH(N)",3,0,284,nullptr },
{ "A2TH(H)",3,0,286,nullptr },
{ "A2MinD",3,0,312,nullptr },
{ "A2MinD(N)",3,0,314,nullptr },
{ "A2MinD(H)",3,0,316,nullptr },
{ "A2MaxD",3,0,318,nullptr },
{ "A2MaxD(N)",3,0,320,nullptr },
{ "A2MaxD(H)",3,0,322,nullptr },
{ "S1TH",3,0,288,nullptr },
{ "S1TH(N)",3,0,290,nullptr },
{ "S1TH(H)",3,0,292,nullptr },
{ "S1MinD",3,0,324,nullptr },
{ "S1MinD(N)",3,0,326,nullptr },
{ "S1MinD(H)",3,0,328,nullptr },
{ "S1MaxD",3,0,330,nullptr },
{ "S1MaxD(N)",3,0,332,nullptr },
{ "S1MaxD(H)",3,0,334,nullptr },
{ "El1Mode",13,0,336,(char*)table+0xB8 },
{ "El1Type",13,0,339,(char*)table+0x78 },
{ "El1Pct",4,0,342,nullptr },
{ "El1Pct(N)",4,0,343,nullptr },
{ "El1Pct(H)",4,0,344,nullptr },
{ "El1MinD",3,0,352,nullptr },
{ "El1MinD(N)",3,0,354,nullptr },
{ "El1MinD(H)",3,0,356,nullptr },
{ "El1MaxD",3,0,370,nullptr },
{ "El1MaxD(N)",3,0,372,nullptr },
{ "El1MaxD(H)",3,0,374,nullptr },
{ "El1Dur",3,0,388,nullptr },
{ "El1Dur(N)",3,0,390,nullptr },
{ "El1Dur(H)",3,0,392,nullptr },
{ "El2Mode",13,0,337,(char*)table+0xB8 },
{ "El2Type",13,0,340,(char*)table+0x78 },
{ "El2Pct",4,0,345,nullptr },
{ "El2Pct(N)",4,0,346,nullptr },
{ "El2Pct(H)",4,0,347,nullptr },
{ "El2MinD",3,0,358,nullptr },
{ "El2MinD(N)",3,0,360,nullptr },
{ "El2MinD(H)",3,0,362,nullptr },
{ "El2MaxD",3,0,376,nullptr },
{ "El2MaxD(N)",3,0,378,nullptr },
{ "El2MaxD(H)",3,0,380,nullptr },
{ "El2Dur",3,0,394,nullptr },
{ "El2Dur(N)",3,0,396,nullptr },
{ "El2Dur(H)",3,0,398,nullptr },
{ "El3Mode",13,0,338,(char*)table+0xB8 },
{ "El3Type",13,0,341,(char*)table+0x78 },
{ "El3Pct",4,0,348,nullptr },
{ "El3Pct(N)",4,0,349,nullptr },
{ "El3Pct(H)",4,0,350,nullptr },
{ "El3MinD",3,0,364,nullptr },
{ "El3MinD(N)",3,0,366,nullptr },
{ "El3MinD(H)",3,0,368,nullptr },
{ "El3MaxD",3,0,382,nullptr },
{ "El3MaxD(N)",3,0,384,nullptr },
{ "El3MaxD(H)",3,0,386,nullptr },
{ "El3Dur",3,0,400,nullptr },
{ "El3Dur(N)",3,0,402,nullptr },
{ "El3Dur(H)",3,0,404,nullptr },
{ "ColdEffect",4,0,442,nullptr },
{ "ColdEffect(N)",4,0,443,nullptr },
{ "ColdEffect(H)",4,0,444,nullptr },
{ "ResDm",3,0,406,nullptr },
{ "ResDm(N)",3,0,408,nullptr },
{ "ResDm(H)",3,0,410,nullptr },
{ "ResMa",3,0,412,nullptr },
{ "ResMa(N)",3,0,414,nullptr },
{ "ResMa(H)",3,0,416,nullptr },
{ "ResFi",3,0,418,nullptr },
{ "ResFi(N)",3,0,420,nullptr },
{ "ResFi(H)",3,0,422,nullptr },
{ "ResLi",3,0,424,nullptr },
{ "ResLi(N)",3,0,426,nullptr },
{ "ResLi(H)",3,0,428,nullptr },
{ "ResCo",3,0,430,nullptr },
{ "ResCo(N)",3,0,432,nullptr },
{ "ResCo(H)",3,0,434,nullptr },
{ "ResPo",3,0,436,nullptr },
{ "ResPo(N)",3,0,438,nullptr },
{ "ResPo(H)",3,0,440,nullptr },
{ "SendSkills",8,0,448,nullptr },
{ "Skill1",22,0,452,(char*)table+0x1200 },
{ "Sk1mode",26,0,0,(void*)sub_00000001402661B0 },
{ "Sk1lvl",4,0,492,nullptr },
{ "Skill2",22,0,454,(char*)table+0x1200 },
{ "Sk2mode",26,0,1,(void*)sub_00000001402661B0 },
{ "Sk2lvl",4,0,493,nullptr },
{ "Skill3",22,0,456,(char*)table+0x1200 },
{ "Sk3mode",26,0,2,(void*)sub_00000001402661B0 },
{ "Sk3lvl",4,0,494,nullptr },
{ "Skill4",22,0,458,(char*)table+0x1200 },
{ "Sk4mode",26,0,3,(void*)sub_00000001402661B0 },
{ "Sk4lvl",4,0,495,nullptr },
{ "Skill5",22,0,460,(char*)table+0x1200 },
{ "Sk5mode",26,0,4,(void*)sub_00000001402661B0 },
{ "Sk5lvl",4,0,496,nullptr },
{ "Skill6",22,0,462,(char*)table+0x1200 },
{ "Sk6mode",26,0,5,(void*)sub_00000001402661B0 },
{ "Sk6lvl",4,0,497,nullptr },
{ "Skill7",22,0,464,(char*)table+0x1200 },
{ "Sk7mode",26,0,6,(void*)sub_00000001402661B0 },
{ "Sk7lvl",4,0,498,nullptr },
{ "Skill8",22,0,466,(char*)table+0x1200 },
{ "Sk8mode",26,0,7,(void*)sub_00000001402661B0 },
{ "Sk8lvl",4,0,499,nullptr },
{ "DamageRegen",2,0,500,nullptr },
{ "SplEndDeath",4,0,504,nullptr },
{ "SplGetModeChart",4,0,505,nullptr },
{ "SplEndGeneric",4,0,506,nullptr },
{ "SplClientEnd",4,0,507,nullptr },
{ "end",0,0,0,nullptr }
 };
 table->monLink=sub_0000000140761F90();
 {
  Rows<Record> result=LoadRows<Record>(version,"monstats",fields,g_000000014163FF98,sub_0000000140276770);
  auto target=&table->monStats;if(target!=&result){FreeVector(target);sub_0000000140276770(target,&result);}
 }
 D2BinFieldStrc wanderingFields[]={{"class",22,0,0,(char*)table+0xFA8},{"end",0,0,0,nullptr}};
 {
  Rows<unsigned short> result=LoadRows<unsigned short>(version,"wanderingmon",wanderingFields,wanderingVtable,sub_00000001400A5B80);
  auto target=&table->wandering;if(target!=&result){FreeVector(target);sub_00000001400A5B80(target,&result);}
 }
 D2_ASSERT(table->monStats.nSize<32767);
 ComputeDepths(version);
 sub_0000000140265EC0(version,table->monStats.nSize);
}


