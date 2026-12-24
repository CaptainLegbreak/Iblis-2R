#include "D2Assert.h"
// Complete primary LvlTbls.cpp962 LoadLevels body and current ordinary145-field/404B record adaptation.
// Unicode-name buffers/postpass were removed; modern Name/LevelGroup linkers and group membership count are data-table fields.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct Rows{void*data;Size size,capacity;__forceinline Rows():data(nullptr),size(0),capacity(0){}};
struct Callback{struct Functor{void*vtable;Rows*rows;Functor(){}};union{Functor object;void*words[5];};__forceinline Callback(void*v,Rows*r):object(){object.rows=r;object.vtable=v;}};
struct IAllocator_415AEB00;struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x0000000140203F60
// iblis: differs actual concrete32B field/40B row-callback views, all seven inputs retained.
void* sub_0000000140761F90(); // 0x0000000140761F90
void sub_000000014025D040(Rows*,Rows*); // 0x000000014025D040
extern void*g_000000014163DE08[]; // 0x000000014163DE08
struct Record{char beforeGroup[8];int group;char toCounts[55];unsigned char normalCount,nightCount,uniqueCount;short normal[25],night[25],unique[25];char remainder[184];};
struct Group{int id,parent,threshold,effect;unsigned short name,pad;int levels;};
static_assert(sizeof(Record)==404&&sizeof(Group)==24,"source-proven current table extents");
struct Tables{char beforeMonsters[0xFA8];void*monsterLink;char toLevels[0x1480-0xFB0];Rows levels;void*levelNames;Rows groups;void*groupNames;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs actual16B dataset slots, source-proven level/monster/group table fields.
__forceinline void FreeVector(Rows*v){if(!(v->capacity&0x8000000000000000ull)){void*memory=v->data;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,memory);v->data=nullptr;}}
// non-original: pointer-range view of the primary's same25-entry signed-short scan, stopping at the first negative value.
inline short*FindNegative(short*first,short*last){while(first!=last&&*first>=0)++first;return first;}
inline Group*GetGroup(unsigned char version,int index){if(index<=0)return nullptr;auto t=g_aDataTables[version].table;if(index>=static_cast<int>(t->groups.size))return nullptr;return static_cast<Group*>(t->groups.data)+index;}
// non-original: equivalent version-checked dataset accessor, retaining the normal retail assertion.
__forceinline Tables*GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].table;}
// 0x0000000140256320
void sub_0000000140256320(unsigned char version){
 auto table=GetTables(version);
 Rows*levels;
 D2BinFieldStrc fields[]={
  {"Name",17,0,0,&table->levelNames},
  {"Id",4,0,4,nullptr},
  {"Pal",4,0,12,nullptr},
  {"Act",4,0,13,nullptr},
  {"CompletionTotalRoomsOverride",2,0,16,nullptr},
  {"Teleport",4,0,20,nullptr},
  {"Rain",4,0,21,nullptr},
  {"Mud",4,0,22,nullptr},
  {"NoPer",4,0,23,nullptr},
  {"DrawEdges",4,0,24,nullptr},
  {"WarpDist",2,0,28,nullptr},
  {"MonLvl",3,0,32,nullptr},
  {"MonLvl(N)",3,0,34,nullptr},
  {"MonLvl(H)",3,0,36,nullptr},
  {"MonLvlEx",3,0,38,nullptr},
  {"MonLvlEx(N)",3,0,40,nullptr},
  {"MonLvlEx(H)",3,0,42,nullptr},
  {"MonDen",2,0,44,nullptr},
  {"MonDen(N)",2,0,48,nullptr},
  {"MonDen(H)",2,0,52,nullptr},
  {"MonUMin",4,0,56,nullptr},
  {"MonUMax",4,0,59,nullptr},
  {"MonUMin(N)",4,0,57,nullptr},
  {"MonUMax(N)",4,0,60,nullptr},
  {"MonUMin(H)",4,0,58,nullptr},
  {"MonUMax(H)",4,0,61,nullptr},
  {"MonWndr",4,0,62,nullptr},
  {"MonSpcWalk",4,0,63,nullptr},
  {"ObjGrp0",4,0,245,nullptr},
  {"ObjGrp1",4,0,246,nullptr},
  {"ObjGrp2",4,0,247,nullptr},
  {"ObjGrp3",4,0,248,nullptr},
  {"ObjGrp4",4,0,249,nullptr},
  {"ObjGrp5",4,0,250,nullptr},
  {"ObjGrp6",4,0,251,nullptr},
  {"ObjGrp7",4,0,252,nullptr},
  {"ObjPrb0",4,0,253,nullptr},
  {"ObjPrb1",4,0,254,nullptr},
  {"ObjPrb2",4,0,255,nullptr},
  {"ObjPrb3",4,0,256,nullptr},
  {"ObjPrb4",4,0,257,nullptr},
  {"ObjPrb5",4,0,258,nullptr},
  {"ObjPrb6",4,0,259,nullptr},
  {"ObjPrb7",4,0,260,nullptr},
  {"Quest",4,0,64,nullptr},
  {"NumMon",4,0,66,nullptr},
  {"mon1",22,0,70,&table->monsterLink},
  {"mon2",22,0,72,&table->monsterLink},
  {"mon3",22,0,74,&table->monsterLink},
  {"mon4",22,0,76,&table->monsterLink},
  {"mon5",22,0,78,&table->monsterLink},
  {"mon6",22,0,80,&table->monsterLink},
  {"mon7",22,0,82,&table->monsterLink},
  {"mon8",22,0,84,&table->monsterLink},
  {"mon9",22,0,86,&table->monsterLink},
  {"mon10",22,0,88,&table->monsterLink},
  {"mon11",22,0,90,&table->monsterLink},
  {"mon12",22,0,92,&table->monsterLink},
  {"mon13",22,0,94,&table->monsterLink},
  {"mon14",22,0,96,&table->monsterLink},
  {"mon15",22,0,98,&table->monsterLink},
  {"mon16",22,0,100,&table->monsterLink},
  {"mon17",22,0,102,&table->monsterLink},
  {"mon18",22,0,104,&table->monsterLink},
  {"mon19",22,0,106,&table->monsterLink},
  {"mon20",22,0,108,&table->monsterLink},
  {"mon21",22,0,110,&table->monsterLink},
  {"mon22",22,0,112,&table->monsterLink},
  {"mon23",22,0,114,&table->monsterLink},
  {"mon24",22,0,116,&table->monsterLink},
  {"mon25",22,0,118,&table->monsterLink},
  {"rangedspawn",4,0,65,nullptr},
  {"nmon1",22,0,120,&table->monsterLink},
  {"nmon2",22,0,122,&table->monsterLink},
  {"nmon3",22,0,124,&table->monsterLink},
  {"nmon4",22,0,126,&table->monsterLink},
  {"nmon5",22,0,128,&table->monsterLink},
  {"nmon6",22,0,130,&table->monsterLink},
  {"nmon7",22,0,132,&table->monsterLink},
  {"nmon8",22,0,134,&table->monsterLink},
  {"nmon9",22,0,136,&table->monsterLink},
  {"nmon10",22,0,138,&table->monsterLink},
  {"nmon11",22,0,140,&table->monsterLink},
  {"nmon12",22,0,142,&table->monsterLink},
  {"nmon13",22,0,144,&table->monsterLink},
  {"nmon14",22,0,146,&table->monsterLink},
  {"nmon15",22,0,148,&table->monsterLink},
  {"nmon16",22,0,150,&table->monsterLink},
  {"nmon17",22,0,152,&table->monsterLink},
  {"nmon18",22,0,154,&table->monsterLink},
  {"nmon19",22,0,156,&table->monsterLink},
  {"nmon20",22,0,158,&table->monsterLink},
  {"nmon21",22,0,160,&table->monsterLink},
  {"nmon22",22,0,162,&table->monsterLink},
  {"nmon23",22,0,164,&table->monsterLink},
  {"nmon24",22,0,166,&table->monsterLink},
  {"nmon25",22,0,168,&table->monsterLink},
  {"umon1",22,0,170,&table->monsterLink},
  {"umon2",22,0,172,&table->monsterLink},
  {"umon3",22,0,174,&table->monsterLink},
  {"umon4",22,0,176,&table->monsterLink},
  {"umon5",22,0,178,&table->monsterLink},
  {"umon6",22,0,180,&table->monsterLink},
  {"umon7",22,0,182,&table->monsterLink},
  {"umon8",22,0,184,&table->monsterLink},
  {"umon9",22,0,186,&table->monsterLink},
  {"umon10",22,0,188,&table->monsterLink},
  {"umon11",22,0,190,&table->monsterLink},
  {"umon12",22,0,192,&table->monsterLink},
  {"umon13",22,0,194,&table->monsterLink},
  {"umon14",22,0,196,&table->monsterLink},
  {"umon15",22,0,198,&table->monsterLink},
  {"umon16",22,0,200,&table->monsterLink},
  {"umon17",22,0,202,&table->monsterLink},
  {"umon18",22,0,204,&table->monsterLink},
  {"umon19",22,0,206,&table->monsterLink},
  {"umon20",22,0,208,&table->monsterLink},
  {"umon21",22,0,210,&table->monsterLink},
  {"umon22",22,0,212,&table->monsterLink},
  {"umon23",22,0,214,&table->monsterLink},
  {"umon24",22,0,216,&table->monsterLink},
  {"umon25",22,0,218,&table->monsterLink},
  {"cmon1",22,0,220,&table->monsterLink},
  {"cmon2",22,0,222,&table->monsterLink},
  {"cmon3",22,0,224,&table->monsterLink},
  {"cmon4",22,0,226,&table->monsterLink},
  {"cpct1",3,0,228,nullptr},
  {"cpct2",3,0,230,nullptr},
  {"cpct3",3,0,232,nullptr},
  {"cpct4",3,0,234,nullptr},
  {"camt1",3,0,236,nullptr},
  {"camt2",3,0,238,nullptr},
  {"camt3",3,0,240,nullptr},
  {"camt4",3,0,242,nullptr},
  {"Themes",2,0,384,nullptr},
  {"FloorFilter",2,0,388,nullptr},
  {"BlankScreen",2,0,392,nullptr},
  {"SoundEnv",4,0,400,nullptr},
  {"Waypoint",4,0,244,nullptr},
  {"LevelName",1,39,261,nullptr},
  {"LevelWarp",1,39,301,nullptr},
  {"LevelEntry",1,39,341,nullptr},
  {"LevelGroup",21,0,8,&table->groupNames},
  {"PreventTownPortal",2,0,396,nullptr},
  {"end",0,0,0,nullptr},
 };
 table->levelNames=sub_0000000140761F90();
 {
 Rows rows;Callback callback(g_000000014163DE08,&rows);
 DATATBLS_CompileTxt(version,"Levels","Levels","Levels",fields,404,&callback);
 Rows result;sub_000000014025D040(&result,&rows);FreeVector(&rows);
 levels=&table->levels;
 if(levels!=&result){FreeVector(levels);sub_000000014025D040(levels,&result);}
 if(!(result.capacity&0x8000000000000000ull)){auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,result.data);}
 }
 D2_ASSERT(table->levels.size<1024);
 auto first=static_cast<Record*>(levels->data),last=first+levels->size;
 for(;first!=last;++first){
  first->normalCount=static_cast<unsigned char>(FindNegative(first->normal,first->normal+25)-first->normal);
  first->nightCount=static_cast<unsigned char>(FindNegative(first->night,first->night+25)-first->night);
  first->uniqueCount=static_cast<unsigned char>(FindNegative(first->unique,first->unique+25)-first->unique);
  if(auto group=GetGroup(version,first->group))++group->levels;
 }
}
