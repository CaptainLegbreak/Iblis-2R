#include "D2Assert.h"
// Complete primary ItemTbls360 loader, current202field schema/448B records corroborated individually.
// Actual out-of-line returning row-loader template is supported by93847 2FB1D0/2FB2D0; all five userinputs retained.
using Size=unsigned long long;
extern "C" void*memcpy(void*,const void*,Size);
#pragma intrinsic(memcpy)
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct IAllocator_415AEB00;struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Rows{void*data;Size size;long long capacity;__forceinline Rows():data(nullptr),size(0),capacity(0){} __forceinline ~Rows(){if(capacity>=0){void*memory=data;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,memory);}}};
Rows sub_0000000140221270(unsigned char,const char*,D2BinFieldStrc*,const char*,const char*); // 0x0000000140221270
void sub_000000014021F480(Rows*,Size); // 0x000000014021F480
// iblis: differs same actual24B prefix, matched concrete448B record resize and default initialization retained opaque.
void sub_000000014021F3E0(Rows*,Size); // 0x000000014021F3E0
// iblis: differs same actual24B prefix, matched ushort-vector resize retained opaque.
void sub_00000001401FC080(unsigned char,const char*,Rows*); // 0x00000001401FC080
// Actual ordinary GetBinFileHandle role from primaryItemTbls586, modernaggregate byte-vector output, no body/clobber claim.
void*sub_0000000140761F90(); // 0x0000000140761F90
int sub_0000000140762060(void*,unsigned int); // 0x0000000140762060
unsigned short sub_00000001401F88B0(const char*); // 0x00000001401F88B0
// Address-only ordinary ItemCalcLinker callback, complete primaryItemTbls formula fields; no direct ABI/body/clobber claim.
void sub_000000014028D920(); // 0x000000014028D920
// Address-only ordinary drop-expression parser role independently established by Items+Sets DropConditionCalc/type28 bindings and matched448B constructor's -1 index initialization. No callback body/ABI/clobber work.
void sub_000000014028DA80(); // 0x000000014028DA80
struct Record{char before[128];unsigned int code;char toVersion[254-132];unsigned short version;char tail[448-256];};
static_assert(sizeof(Record)==448,"actualitemrecord");
struct Linker{void*entries;Size count;};
struct Tables{char before[0x258];Linker*itemLink;Rows itemCode;char toItems[0x15C0-0x278];Rows items;Record*weapons,*armor,*misc;Rows oldIndex;char toCounts[0x1898-0x1608];Size weaponCount,armorCount,miscCount;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs actual16B dataset slots with source-proven item/code/count fields.
// 0x00000001402126D0
void DATATBLS_LoadItemsTxt(unsigned char version){
 // non-original exactly equivalent1..3 dataset predicate in unsigned-byte representation.
 D2_ASSERT((unsigned char)(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
{ "code",10,0,128,(char*)table+0x258 },
{ "namestr",24,0,252,(void*)sub_00000001401F88B0 },
{ "version",3,0,254,nullptr },
{ "compactsave",6,0,339,nullptr },
{ "type",15,0,302,(char*)table+0x1360 },
{ "type2",15,0,304,(char*)table+0x1360 },
{ "hit class",13,0,332,(char*)table+0x98 },
{ "gemapplytype",4,0,334,nullptr },
{ "levelreq",4,0,335,nullptr },
{ "magic lvl",4,0,336,nullptr },
{ "auto prefix",3,0,256,nullptr },
{ "gamble cost",2,0,220,nullptr },
{ "alternategfx",9,0,144,nullptr },
{ "spawnable",4,0,323,nullptr },
{ "DropConditionCalc",28,0,260,(void*)sub_000000014028DA80 },
{ "rarity",4,0,268,nullptr },
{ "level",4,0,269,nullptr },
{ "ShowLevel",4,0,270,nullptr },
{ "mindam",6,0,271,nullptr },
{ "maxdam",6,0,272,nullptr },
{ "2handmindam",6,0,275,nullptr },
{ "2handmaxdam",6,0,276,nullptr },
{ "minmisdam",4,0,273,nullptr },
{ "maxmisdam",4,0,274,nullptr },
{ "minac",2,0,212,nullptr },
{ "maxac",2,0,216,nullptr },
{ "block",6,0,288,nullptr },
{ "rangeadder",6,0,277,nullptr },
{ "speed",2,0,224,nullptr },
{ "strbonus",3,0,278,nullptr },
{ "dexbonus",3,0,280,nullptr },
{ "reqstr",3,0,282,nullptr },
{ "reqdex",3,0,284,nullptr },
{ "invwidth",4,0,286,nullptr },
{ "invheight",4,0,287,nullptr },
{ "stackable",4,0,322,nullptr },
{ "minstack",2,0,236,nullptr },
{ "maxstack",2,0,240,nullptr },
{ "spawnstack",2,0,244,nullptr },
{ "flippyfile",1,31,0,nullptr },
{ "invfile",1,31,32,nullptr },
{ "uniqueinvfile",1,31,64,nullptr },
{ "setinvfile",1,31,96,nullptr },
{ "durability",6,0,289,nullptr },
{ "nodurability",4,0,290,nullptr },
{ "missile",6,0,291,nullptr },
{ "component",4,0,292,nullptr },
{ "cost",2,0,232,nullptr },
{ "normcode",9,0,132,nullptr },
{ "ubercode",9,0,136,nullptr },
{ "ultracode",9,0,140,nullptr },
{ "wclass",9,0,200,nullptr },
{ "2handedwclass",9,0,204,nullptr },
{ "1or2handed",6,0,333,nullptr },
{ "BetterGem",9,0,196,nullptr },
{ "rArm",6,0,293,nullptr },
{ "lArm",6,0,294,nullptr },
{ "torso",6,0,295,nullptr },
{ "legs",6,0,296,nullptr },
{ "rspad",6,0,297,nullptr },
{ "lspad",6,0,298,nullptr },
{ "2handed",6,0,299,nullptr },
{ "useable",4,0,300,nullptr },
{ "subtype",6,0,306,nullptr },
{ "dropsound",22,0,308,(char*)table+0x530 },
{ "dropsfxframe",4,0,312,nullptr },
{ "usesound",22,0,310,(char*)table+0x530 },
{ "unique",4,0,313,nullptr },
{ "quest",4,0,314,nullptr },
{ "questdiffcheck",4,0,315,nullptr },
{ "transparent",4,0,316,nullptr },
{ "transtbl",4,0,317,nullptr },
{ "lightradius",4,0,319,nullptr },
{ "belt",4,0,320,nullptr },
{ "autobelt",4,0,321,nullptr },
{ "missiletype",3,0,258,nullptr },
{ "spellicon",6,0,324,nullptr },
{ "durwarning",4,0,325,nullptr },
{ "qntwarning",4,0,326,nullptr },
{ "hasinv",6,0,327,nullptr },
{ "gemsockets",6,0,328,nullptr },
{ "gemoffset",2,0,248,nullptr },
{ "pSpell",2,0,148,nullptr },
{ "state",22,0,152,(char*)table+0x2E0 },
{ "cstate1",22,0,154,(char*)table+0x2E0 },
{ "cstate2",22,0,156,(char*)table+0x2E0 },
{ "len",28,0,176,(void*)sub_000000014028D920 },
{ "stat1",22,0,158,(char*)table+0x12A8 },
{ "calc1",28,0,164,(void*)sub_000000014028D920 },
{ "stat2",22,0,160,(char*)table+0x12A8 },
{ "calc2",28,0,168,(void*)sub_000000014028D920 },
{ "stat3",22,0,162,(char*)table+0x12A8 },
{ "calc3",28,0,172,(void*)sub_000000014028D920 },
{ "spelldesc",4,0,180,nullptr },
{ "spelldescstr",24,0,182,(void*)sub_00000001401F88B0 },
{ "spelldescstr2",24,0,184,(void*)sub_00000001401F88B0 },
{ "spelldesccalc",28,0,188,(void*)sub_000000014028D920 },
{ "spelldesccolor",4,0,192,nullptr },
{ "SkipName",4,0,340,nullptr },
{ "bitfield1",2,0,228,nullptr },
{ "CharsiMin",4,0,345,nullptr },
{ "CharsiMax",4,0,362,nullptr },
{ "CharsiMagicMin",4,0,379,nullptr },
{ "CharsiMagicMax",4,0,396,nullptr },
{ "CharsiMagicLvl",4,0,413,nullptr },
{ "GheedMin",4,0,344,nullptr },
{ "GheedMax",4,0,361,nullptr },
{ "GheedMagicMin",4,0,378,nullptr },
{ "GheedMagicMax",4,0,395,nullptr },
{ "GheedMagicLvl",4,0,412,nullptr },
{ "AkaraMin",4,0,343,nullptr },
{ "AkaraMax",4,0,360,nullptr },
{ "AkaraMagicMin",4,0,377,nullptr },
{ "AkaraMagicMax",4,0,394,nullptr },
{ "AkaraMagicLvl",4,0,411,nullptr },
{ "FaraMin",4,0,346,nullptr },
{ "FaraMax",4,0,363,nullptr },
{ "FaraMagicMin",4,0,380,nullptr },
{ "FaraMagicMax",4,0,397,nullptr },
{ "FaraMagicLvl",4,0,414,nullptr },
{ "LysanderMin",4,0,347,nullptr },
{ "LysanderMax",4,0,364,nullptr },
{ "LysanderMagicMin",4,0,381,nullptr },
{ "LysanderMagicMax",4,0,398,nullptr },
{ "LysanderMagicLvl",4,0,415,nullptr },
{ "DrognanMin",4,0,348,nullptr },
{ "DrognanMax",4,0,365,nullptr },
{ "DrognanMagicMin",4,0,382,nullptr },
{ "DrognanMagicMax",4,0,399,nullptr },
{ "DrognanMagicLvl",4,0,416,nullptr },
{ "HratliMin",4,0,349,nullptr },
{ "HratliMax",4,0,366,nullptr },
{ "HratliMagicMin",4,0,383,nullptr },
{ "HratliMagicMax",4,0,400,nullptr },
{ "HratliMagicLvl",4,0,417,nullptr },
{ "AlkorMin",4,0,350,nullptr },
{ "AlkorMax",4,0,367,nullptr },
{ "AlkorMagicMin",4,0,384,nullptr },
{ "AlkorMagicMax",4,0,401,nullptr },
{ "AlkorMagicLvl",4,0,418,nullptr },
{ "OrmusMin",4,0,351,nullptr },
{ "OrmusMax",4,0,368,nullptr },
{ "OrmusMagicMin",4,0,385,nullptr },
{ "OrmusMagicMax",4,0,402,nullptr },
{ "OrmusMagicLvl",4,0,419,nullptr },
{ "ElzixMin",4,0,352,nullptr },
{ "ElzixMax",4,0,369,nullptr },
{ "ElzixMagicMin",4,0,386,nullptr },
{ "ElzixMagicMax",4,0,403,nullptr },
{ "ElzixMagicLvl",4,0,420,nullptr },
{ "AshearaMin",4,0,353,nullptr },
{ "AshearaMax",4,0,370,nullptr },
{ "AshearaMagicMin",4,0,387,nullptr },
{ "AshearaMagicMax",4,0,404,nullptr },
{ "AshearaMagicLvl",4,0,421,nullptr },
{ "CainMin",4,0,354,nullptr },
{ "CainMax",4,0,371,nullptr },
{ "CainMagicMin",4,0,388,nullptr },
{ "CainMagicMax",4,0,405,nullptr },
{ "CainMagicLvl",4,0,422,nullptr },
{ "HalbuMin",4,0,355,nullptr },
{ "HalbuMax",4,0,372,nullptr },
{ "HalbuMagicMin",4,0,389,nullptr },
{ "HalbuMagicMax",4,0,406,nullptr },
{ "HalbuMagicLvl",4,0,423,nullptr },
{ "JamellaMin",4,0,356,nullptr },
{ "JamellaMax",4,0,373,nullptr },
{ "JamellaMagicMin",4,0,390,nullptr },
{ "JamellaMagicMax",4,0,407,nullptr },
{ "JamellaMagicLvl",4,0,424,nullptr },
{ "MalahMin",4,0,357,nullptr },
{ "MalahMax",4,0,374,nullptr },
{ "MalahMagicMin",4,0,391,nullptr },
{ "MalahMagicMax",4,0,408,nullptr },
{ "MalahMagicLvl",4,0,425,nullptr },
{ "LarzukMin",4,0,358,nullptr },
{ "LarzukMax",4,0,375,nullptr },
{ "LarzukMagicMin",4,0,392,nullptr },
{ "LarzukMagicMax",4,0,409,nullptr },
{ "LarzukMagicLvl",4,0,426,nullptr },
{ "AnyaMin",4,0,359,nullptr },
{ "AnyaMax",4,0,376,nullptr },
{ "AnyaMagicMin",4,0,393,nullptr },
{ "AnyaMagicMax",4,0,410,nullptr },
{ "AnyaMagicLvl",4,0,427,nullptr },
{ "Transmogrify",6,0,329,nullptr },
{ "TMogType",9,0,208,nullptr },
{ "TMogMin",6,0,330,nullptr },
{ "TMogMax",6,0,331,nullptr },
{ "Transform",4,0,337,nullptr },
{ "InvTrans",4,0,338,nullptr },
{ "PermStoreItem",4,0,436,nullptr },
{ "multibuy",4,0,437,nullptr },
{ "NightmareUpgrade",9,0,428,nullptr },
{ "HellUpgrade",9,0,432,nullptr },
{ "Nameable",4,0,341,nullptr },
{ "EventItem",4,0,342,nullptr },
{ "diablocloneweight",2,0,440,nullptr },
{ "UICatOverride",23,0,444,(char*)table+0x1338 },
{ "AdvancedStashStackable",4,0,445,nullptr },
{ "UsageConditionCalc",28,0,264,(void*)sub_000000014028D920 },
{ "end",0,0,0,nullptr }
 };
 table->itemLink=(Linker*)sub_0000000140761F90();
 {
  Rows weapons=sub_0000000140221270(version,"weapons",fields,"weapons","weapons");
  Rows armor=sub_0000000140221270(version,"armor",fields,"armor","armor");
  Rows misc=sub_0000000140221270(version,"misc",fields,"misc","misc");
  Size wc=weapons.size,ac=armor.size,mc=misc.size;
  sub_000000014021F480(&table->items,wc+ac+mc);
  Record*out=(Record*)table->items.data;
  table->weaponCount=wc;table->armorCount=ac;table->miscCount=mc;
  table->weapons=out;memcpy(out,weapons.data,wc*sizeof(Record));out+=wc;
  table->armor=out;memcpy(out,armor.data,ac*sizeof(Record));out+=ac;
  table->misc=out;memcpy(out,misc.data,mc*sizeof(Record));
 }
 auto linker=table->itemLink;D2_ASSERT(linker);
 // Current ordinary empty-linker population gate, replacing the classic compile-mode global.
 if(linker->count==0){for(Record*p=(Record*)table->items.data,*end=p+table->items.size;p!=end;++p)sub_0000000140762060(linker,p->code);}
 sub_00000001401FC080(version,"itemscode",&table->itemCode);
 sub_000000014021F3E0(&table->oldIndex,table->items.size);
 Size oldIndex=0;
 for(Size i=0;i<table->items.size;++i)if(((Record*)table->items.data)[i].version==0)((unsigned short*)table->oldIndex.data)[oldIndex++]=(unsigned short)i;
}

