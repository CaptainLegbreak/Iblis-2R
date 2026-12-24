// Complete primary MonsterTbls.cpp1750 TreasureClassEx parse/postprocess.
// Current36-column schema/772B rows individually corroborated; benign current condition/season/quest metadata.
// ConditionParser role independently established by exact Items/Sets consumers, kept address-only opaque.
using Size=unsigned long long;
struct Field{const char*name;int type,length;Size offset;void*link;};
struct Row{char name[48];int picks;short group,level,quality[6];int noDrop;char items[10][64];int probability[10];short firstSeason,lastSeason;int questFlag,questFlagEx,condition;unsigned char noAlwaysSpawn;};
static_assert(sizeof(Row)==0x304,"actual parsed treasure row extent");
struct Allocator;struct VTable{void*slots[4];void(*Free)(Allocator*,void*);};struct Allocator{VTable*vtable;};
Allocator* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// iblis: differs identical physical noarg allocator accessor and Free slot20.
struct Rows{Row*data;Size size;Size capacity;__forceinline Rows():data(nullptr),size(0),capacity(0){}
 Rows(Rows&&); // 0x0000000140277170
 // Real move constructor: its source-known body initializes all three destination members, then owns/steals or copies772B rows.
 __forceinline ~Rows(){if(!(capacity&0x8000000000000000ull)){auto memory=data;auto a=sub_0000000140B3AC60();a->vtable->Free(a,memory);}}
};
struct Callback{struct Functor{void*vtable;Rows*rows;Functor(){}};union{Functor object;void*words[5];};__forceinline Callback(void*v,Rows*r):object(){object.rows=r;object.vtable=v;}};
extern void* g_TreasureRowsVtbl[]; // 0x0000000141640160
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,Field*,Size,Callback*); // 0x0000000140203F60
// iblis: differs actual typed schema32/inline-functor40 and all seven actual arguments.
void ConditionParser(); // 0x000000014028DA80
// Address-only callback; no ABI, implementation or clobber assumptions.
struct Treasure{unsigned short group,level;short firstSeason,lastSeason;int questFlag,questFlagEx;void*info;int picks,noDrop,condition;unsigned char flags,conditions;short quality[6];};
struct Info{char prefix[12];unsigned char flags;};
Treasure* sub_000000014026A680(unsigned char,const char*); // 0x000000014026A680
// Actual primary MonsterTbls.cpp639 one-pointer aggregate; Win64 passes its pointer bits in RDX.
struct D2TCExRecordArgStrc{Treasure*pRecord;};
Info* sub_000000014026ACA0(unsigned char,D2TCExRecordArgStrc,char*,int); // 0x000000014026ACA0
extern unsigned g_TreasureClassItemTypes; // 0x0000000141D70680
__forceinline Rows Load(unsigned char version,Field*fields){Rows input;{Callback callback(g_TreasureRowsVtbl,&input);DATATBLS_CompileTxt(version,"TreasureClassEx","TreasureClassEx","TreasureClassEx",fields,sizeof(Row),&callback);}Rows result(static_cast<Rows&&>(input));return result;}
// 0x000000014026B3F0
void DATATBLS_CompileTreasureClassExTxt(unsigned char version){
 Field fields[]={
  {"treasure class",1,48,0x0,nullptr},
  {"group",3,0,0x34,nullptr},
  {"level",3,0,0x36,nullptr},
  {"picks",2,0,0x30,nullptr},
  {"unique",3,0,0x3E,nullptr},
  {"set",3,0,0x3C,nullptr},
  {"rare",3,0,0x3A,nullptr},
  {"magic",3,0,0x38,nullptr},
  {"nodrop",2,0,0x44,nullptr},
  {"item1",1,64,0x48,nullptr},
  {"prob1",2,0,0x2C8,nullptr},
  {"item2",1,64,0x88,nullptr},
  {"prob2",2,0,0x2CC,nullptr},
  {"item3",1,64,0xC8,nullptr},
  {"prob3",2,0,0x2D0,nullptr},
  {"item4",1,64,0x108,nullptr},
  {"prob4",2,0,0x2D4,nullptr},
  {"item5",1,64,0x148,nullptr},
  {"prob5",2,0,0x2D8,nullptr},
  {"item6",1,64,0x188,nullptr},
  {"prob6",2,0,0x2DC,nullptr},
  {"item7",1,64,0x1C8,nullptr},
  {"prob7",2,0,0x2E0,nullptr},
  {"item8",1,64,0x208,nullptr},
  {"prob8",2,0,0x2E4,nullptr},
  {"item9",1,64,0x248,nullptr},
  {"prob9",2,0,0x2E8,nullptr},
  {"item10",1,64,0x288,nullptr},
  {"prob10",2,0,0x2EC,nullptr},
  {"ConditionCalc",28,0,0x2FC,reinterpret_cast<void*>(ConditionParser)},
  {"firstLadderSeason",3,0,0x2F0,nullptr},
  {"lastLadderSeason",3,0,0x2F2,nullptr},
  {"noAlwaysSpawn",4,0,0x300,nullptr},
  {"QuestFlag",2,0,0x2F4,nullptr},
  {"QuestFlagEx",2,0,0x2F8,nullptr},
  {"end",0,0,0x0,nullptr},
 };
 auto records=Load(version,fields);auto base=records.data;
 for(int i=0;i<records.size;++i){if(!base[i].name[0])break;
  auto record=sub_000000014026A680(version,base[i].name);if(record){
  if(base[i].group)record->group=base[i].group+g_TreasureClassItemTypes;
  record->level=base[i].level;record->picks=base[i].picks;if(!record->picks)record->picks=1;record->noDrop=base[i].noDrop;
  if(base[i].condition!=-1){record->flags|=0x40;record->conditions|=4;record->condition=base[i].condition;}
  if(base[i].firstSeason>0||base[i].lastSeason>0){record->flags|=0x40;record->conditions|=1;record->firstSeason=base[i].firstSeason;record->lastSeason=base[i].lastSeason;}
  if(base[i].questFlag>0||base[i].questFlagEx>0){record->flags|=0x40;record->conditions|=2;record->questFlag=base[i].questFlag;record->questFlagEx=base[i].questFlagEx;}
  if(base[i].noAlwaysSpawn)record->flags|=0x20;
  for(int quality=0;quality<6;++quality)record->quality[quality]=base[i].quality[quality];
  for(int item=0;item<10;++item){if(!base[i].items[item][0])break;D2TCExRecordArgStrc arg={record};auto info=sub_000000014026ACA0(version,arg,base[i].items[item],base[i].probability[item]);if(info&&(info->flags&0x40))record->flags|=0x80;}
  }
 }
}
