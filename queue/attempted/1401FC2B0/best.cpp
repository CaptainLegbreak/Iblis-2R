#include "D2Assert.h"
using Size = unsigned long long;

struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVtbl;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

// Actual plain32B schema from supported93847 source, no qualifiers or packed kind model.
struct D2BinFieldStrc {const char*szFieldName;int nFieldType,nFieldLength;Size nFieldOffset;void*pLinkField;};

struct D2TxtRowVector
{
    void* pData;
    Size nSize;
    long long nCapacity;

    __forceinline D2TxtRowVector()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern "C" void* memset(void*,int,Size);
extern "C" void* memcpy(void*,const void*,Size);
// Address-only primary formula-parser callbacks; no bodies or callable ABIs inferred.
extern char SkillCalcParser; // 0x000000014028D110
extern char SkillDescCalcParser; // 0x000000014028D170
unsigned short ParseString(const char*); // 0x00000001401F88B0
struct HashTable {Size buckets;void*nodes;};
struct Linker {D2TxtRowVector rows;HashTable hash;};
extern Linker* rangeLink; // 0x0000000141E9DE00
extern Linker* monLink; // 0x0000000141E9DE08
extern Linker* descLink; // 0x0000000141E9DDF8
Linker* CreateLinker(); // 0x0000000140761F90
int AddCode(Linker*,unsigned); // 0x0000000140762060
void* InitLinkerHeap(); // 0x000000014075F1C0
void ClearHash(HashTable*); // 0x0000000140063F50
extern IAllocator_415AEB00 linkerHeap; // 0x0000000141C1BEE0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,D2TxtRowCallback*); // 0x0000000140203F60
void MoveShorts(D2TxtRowVector*,D2TxtRowVector*); // 0x00000001400A5B80
void MoveSkills(D2TxtRowVector*,D2TxtRowVector*); // 0x00000001402078D0
void MoveDesc(D2TxtRowVector*,D2TxtRowVector*); // 0x0000000140207B90
void ReadCodes(unsigned char,const char*,D2TxtRowVector*); // 0x00000001401FC080
void ReserveInts(D2TxtRowVector*,Size); // 0x00000001400D60E0
int* EraseInts(D2TxtRowVector*,int*,int*); // 0x0000000140207D40
void ResizeShorts(D2TxtRowVector*,Size); // 0x0000000140206AC0
void ReserveShorts(D2TxtRowVector*,Size); // 0x00000001402069C0
extern void* shortCallback[]; // 0x0000000141639AF0
extern void* skillsCallback[]; // 0x0000000141725EB0
extern void* descCallback[]; // 0x0000000141639CA0
extern const char emptyName[]; // 0x0000000141568C30
// Partial current record metadata. Unknown payload bytes are retained, never executable data.
struct SkillRow {char beforeClass[0x2C];signed char charClass;char toServer[0x66-0x2D];unsigned short server[4];char toPassive[0xB4-0x6E];short passive;char toClient[0x13E-0xB6];unsigned short client[4];short companion;char toFlag[0x2E4-0x148];unsigned char sameMissiles;char tail[7];};
static_assert(sizeof(SkillRow)==0x2EC,"skill row extent");
struct Tables {
 char pad_0[0x18];
 void* link_18;
 char pad_20[0x58];
 void* link_78;
 char pad_80[0x38];
 void* link_B8;
 char pad_C0[0x18];
 void* link_D8;
 char pad_E0[0x58];
 D2TxtRowVector skillCodes;
 D2TxtRowVector descCodes;
 char pad_168[0xA8];
 void* link_210;
 char pad_218[0xC8];
 void* link_2E0;
 char pad_2E8[0x248];
 void* link_530;
 char pad_538[0xC38];
 void* link_1170;
 char pad_1178[0x50];
 D2TxtRowVector descriptions;
 void* link_11E0;
 D2TxtRowVector skills;
 void* link_1200;
 D2TxtRowVector classCounts;
 int maxClassCount;
 char pad_1224[0x4];
 D2TxtRowVector classSkills;
 D2TxtRowVector passiveSkills;
 void* link_1258;
 char pad_1260[0x48];
 void* link_12A8;
 char pad_12B0[0x60];
 void* link_1310;
 char pad_1318[0x48];
 void* link_1360;
};
struct TableSlot {Tables*tables;void*other;};
extern TableSlot tableSlots[]; // 0x0000000141D259C0
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return tableSlots[v].tables;}
__forceinline void FreeRows(D2TxtRowVector&r){if(r.nCapacity>=0){auto old=r.pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,old);r.pData=nullptr;}}
// The ordinary source-owned linker destructor inlined into this loader. Heap init
// and the already verified hash cleanup stay opaque; neither body is duplicated.
__forceinline void DeleteLinker(Linker*p){if(p){InitLinkerHeap();if(p){ClearHash(&p->hash);FreeRows(p->rows);linkerHeap.pVtbl->pfFree(&linkerHeap,p);}}}
__forceinline void ResizeInts(D2TxtRowVector*a,Size n){auto data=(int*)a->pData;if(n<a->nSize)EraseInts(a,data+n,data+a->nSize);else if(n>a->nSize){ReserveInts(a,n);memset((int*)a->pData+a->nSize,0,(n-a->nSize)*4);a->nSize=n;}}
// Complete primary DataTbls.cpp1353..1855 schema/source family. Modern retail
// always builds the temporary range/monster/description linkers; class count is8.
// Full current metadata and postprocessing are ordinary offline skill data only.
// 0x00000001401FC2B0
void DATATBLS_LoadSkills_SkillDescTxt(unsigned char version){
 auto tables=GetTables(version);
 D2BinFieldStrc descFields[]={
  {"skilldesc",17,0,0x0,&tables->link_11E0},
  {"skillpage",4,0,0x2,nullptr},
  {"skillrow",4,0,0x3,nullptr},
  {"skillcolumn",4,0,0x4,nullptr},
  {"ListRow",4,0,0x5,nullptr},
  {"iconcel",4,0,0x6,nullptr},
  {"hireableiconcel",4,0,0x7,nullptr},
  {"str name",24,0,0x8,reinterpret_cast<void*>(ParseString)},
  {"str short",24,0,0xA,reinterpret_cast<void*>(ParseString)},
  {"str long",24,0,0xC,reinterpret_cast<void*>(ParseString)},
  {"str alt",24,0,0xE,reinterpret_cast<void*>(ParseString)},
  {"descdam",3,0,0x10,nullptr},
  {"descatt",3,0,0x12,nullptr},
  {"ddam calc1",28,0,0x14,&SkillDescCalcParser},
  {"ddam calc2",28,0,0x18,&SkillDescCalcParser},
  {"p1dmelem",13,0,0x1C,&tables->link_78},
  {"p1dmmin",28,0,0x20,&SkillDescCalcParser},
  {"p1dmmax",28,0,0x2C,&SkillDescCalcParser},
  {"p2dmelem",13,0,0x1D,&tables->link_78},
  {"p2dmmin",28,0,0x24,&SkillDescCalcParser},
  {"p2dmmax",28,0,0x30,&SkillDescCalcParser},
  {"p3dmelem",13,0,0x1E,&tables->link_78},
  {"p3dmmin",28,0,0x28,&SkillDescCalcParser},
  {"p3dmmax",28,0,0x34,&SkillDescCalcParser},
  {"descmissile1",22,0,0x38,&tables->link_1170},
  {"descmissile2",22,0,0x3A,&tables->link_1170},
  {"descmissile3",22,0,0x3C,&tables->link_1170},
  {"descline1",4,0,0x3E,nullptr},
  {"desctexta1",24,0,0x50,reinterpret_cast<void*>(ParseString)},
  {"desctextb1",24,0,0x74,reinterpret_cast<void*>(ParseString)},
  {"desccalca1",28,0,0x98,&SkillDescCalcParser},
  {"desccalcb1",28,0,0xE0,&SkillDescCalcParser},
  {"descline2",4,0,0x3F,nullptr},
  {"desctexta2",24,0,0x52,reinterpret_cast<void*>(ParseString)},
  {"desctextb2",24,0,0x76,reinterpret_cast<void*>(ParseString)},
  {"desccalca2",28,0,0x9C,&SkillDescCalcParser},
  {"desccalcb2",28,0,0xE4,&SkillDescCalcParser},
  {"descline3",4,0,0x40,nullptr},
  {"desctexta3",24,0,0x54,reinterpret_cast<void*>(ParseString)},
  {"desctextb3",24,0,0x78,reinterpret_cast<void*>(ParseString)},
  {"desccalca3",28,0,0xA0,&SkillDescCalcParser},
  {"desccalcb3",28,0,0xE8,&SkillDescCalcParser},
  {"descline4",4,0,0x41,nullptr},
  {"desctexta4",24,0,0x56,reinterpret_cast<void*>(ParseString)},
  {"desctextb4",24,0,0x7A,reinterpret_cast<void*>(ParseString)},
  {"desccalca4",28,0,0xA4,&SkillDescCalcParser},
  {"desccalcb4",28,0,0xEC,&SkillDescCalcParser},
  {"descline5",4,0,0x42,nullptr},
  {"desctexta5",24,0,0x58,reinterpret_cast<void*>(ParseString)},
  {"desctextb5",24,0,0x7C,reinterpret_cast<void*>(ParseString)},
  {"desccalca5",28,0,0xA8,&SkillDescCalcParser},
  {"desccalcb5",28,0,0xF0,&SkillDescCalcParser},
  {"descline6",4,0,0x43,nullptr},
  {"desctexta6",24,0,0x5A,reinterpret_cast<void*>(ParseString)},
  {"desctextb6",24,0,0x7E,reinterpret_cast<void*>(ParseString)},
  {"desccalca6",28,0,0xAC,&SkillDescCalcParser},
  {"desccalcb6",28,0,0xF4,&SkillDescCalcParser},
  {"dsc2line1",4,0,0x44,nullptr},
  {"dsc2texta1",24,0,0x5C,reinterpret_cast<void*>(ParseString)},
  {"dsc2textb1",24,0,0x80,reinterpret_cast<void*>(ParseString)},
  {"dsc2calca1",28,0,0xB0,&SkillDescCalcParser},
  {"dsc2calcb1",28,0,0xF8,&SkillDescCalcParser},
  {"dsc2line2",4,0,0x45,nullptr},
  {"dsc2texta2",24,0,0x5E,reinterpret_cast<void*>(ParseString)},
  {"dsc2textb2",24,0,0x82,reinterpret_cast<void*>(ParseString)},
  {"dsc2calca2",28,0,0xB4,&SkillDescCalcParser},
  {"dsc2calcb2",28,0,0xFC,&SkillDescCalcParser},
  {"dsc2line3",4,0,0x46,nullptr},
  {"dsc2texta3",24,0,0x60,reinterpret_cast<void*>(ParseString)},
  {"dsc2textb3",24,0,0x84,reinterpret_cast<void*>(ParseString)},
  {"dsc2calca3",28,0,0xB8,&SkillDescCalcParser},
  {"dsc2calcb3",28,0,0x100,&SkillDescCalcParser},
  {"dsc2line4",4,0,0x47,nullptr},
  {"dsc2texta4",24,0,0x62,reinterpret_cast<void*>(ParseString)},
  {"dsc2textb4",24,0,0x86,reinterpret_cast<void*>(ParseString)},
  {"dsc2calca4",28,0,0xBC,&SkillDescCalcParser},
  {"dsc2calcb4",28,0,0x104,&SkillDescCalcParser},
  {"dsc2line5",4,0,0x48,nullptr},
  {"dsc2texta5",24,0,0x64,reinterpret_cast<void*>(ParseString)},
  {"dsc2textb5",24,0,0x88,reinterpret_cast<void*>(ParseString)},
  {"dsc2calca5",28,0,0xC0,&SkillDescCalcParser},
  {"dsc2calcb5",28,0,0x108,&SkillDescCalcParser},
  {"dsc3line1",4,0,0x49,nullptr},
  {"dsc3texta1",24,0,0x66,reinterpret_cast<void*>(ParseString)},
  {"dsc3textb1",24,0,0x8A,reinterpret_cast<void*>(ParseString)},
  {"dsc3calca1",28,0,0xC4,&SkillDescCalcParser},
  {"dsc3calcb1",28,0,0x10C,&SkillDescCalcParser},
  {"dsc3line2",4,0,0x4A,nullptr},
  {"dsc3texta2",24,0,0x68,reinterpret_cast<void*>(ParseString)},
  {"dsc3textb2",24,0,0x8C,reinterpret_cast<void*>(ParseString)},
  {"dsc3calca2",28,0,0xC8,&SkillDescCalcParser},
  {"dsc3calcb2",28,0,0x110,&SkillDescCalcParser},
  {"dsc3line3",4,0,0x4B,nullptr},
  {"dsc3texta3",24,0,0x6A,reinterpret_cast<void*>(ParseString)},
  {"dsc3textb3",24,0,0x8E,reinterpret_cast<void*>(ParseString)},
  {"dsc3calca3",28,0,0xCC,&SkillDescCalcParser},
  {"dsc3calcb3",28,0,0x114,&SkillDescCalcParser},
  {"dsc3line4",4,0,0x4C,nullptr},
  {"dsc3texta4",24,0,0x6C,reinterpret_cast<void*>(ParseString)},
  {"dsc3textb4",24,0,0x90,reinterpret_cast<void*>(ParseString)},
  {"dsc3calca4",28,0,0xD0,&SkillDescCalcParser},
  {"dsc3calcb4",28,0,0x118,&SkillDescCalcParser},
  {"dsc3line5",4,0,0x4D,nullptr},
  {"dsc3texta5",24,0,0x6E,reinterpret_cast<void*>(ParseString)},
  {"dsc3textb5",24,0,0x92,reinterpret_cast<void*>(ParseString)},
  {"dsc3calca5",28,0,0xD4,&SkillDescCalcParser},
  {"dsc3calcb5",28,0,0x11C,&SkillDescCalcParser},
  {"dsc3line6",4,0,0x4E,nullptr},
  {"dsc3texta6",24,0,0x70,reinterpret_cast<void*>(ParseString)},
  {"dsc3textb6",24,0,0x94,reinterpret_cast<void*>(ParseString)},
  {"dsc3calca6",28,0,0xD8,&SkillDescCalcParser},
  {"dsc3calcb6",28,0,0x120,&SkillDescCalcParser},
  {"dsc3line7",4,0,0x4F,nullptr},
  {"dsc3texta7",24,0,0x72,reinterpret_cast<void*>(ParseString)},
  {"dsc3textb7",24,0,0x96,reinterpret_cast<void*>(ParseString)},
  {"dsc3calca7",28,0,0xDC,&SkillDescCalcParser},
  {"dsc3calcb7",28,0,0x124,&SkillDescCalcParser},
  {"item proc text",24,0,0x128,reinterpret_cast<void*>(ParseString)},
  {"item proc descline count",4,0,0x12A,nullptr},
  {"end",0,0,0x0,nullptr},
 };
 D2BinFieldStrc skillFields[]={
  {"skill",19,31,0x0,&tables->link_1200},
  {"charclass",13,0,0x2C,&tables->link_18},
  {"skilldesc",22,0,0x23C,&descLink},
  {"srvstfunc",3,0,0x4C,nullptr},
  {"srvdofunc",3,0,0x4E,nullptr},
  {"srvprgfunc1",3,0,0x50,nullptr},
  {"srvprgfunc2",3,0,0x52,nullptr},
  {"srvprgfunc3",3,0,0x54,nullptr},
  {"prgcalc1",28,0,0x58,&SkillCalcParser},
  {"prgcalc2",28,0,0x5C,&SkillCalcParser},
  {"prgcalc3",28,0,0x60,&SkillCalcParser},
  {"prgdam",4,0,0x64,nullptr},
  {"srvmissile",22,0,0x66,&tables->link_1170},
  {"srvmissilea",22,0,0x68,&tables->link_1170},
  {"srvmissileb",22,0,0x6A,&tables->link_1170},
  {"srvmissilec",22,0,0x6C,&tables->link_1170},
  {"srvoverlay",22,0,0x6E,&tables->link_1258},
  {"lob",29,1,0x24,nullptr},
  {"decquant",29,0,0x24,nullptr},
  {"immediate",29,15,0x24,nullptr},
  {"aurafilter",2,0,0x70,nullptr},
  {"aurastate",22,0,0xA0,&tables->link_2E0},
  {"auratargetstate",22,0,0xA2,&tables->link_2E0},
  {"auralencalc",28,0,0x80,&SkillCalcParser},
  {"aurarangecalc",28,0,0x84,&SkillCalcParser},
  {"aurastat1",22,0,0x74,&tables->link_12A8},
  {"aurastatcalc1",28,0,0x88,&SkillCalcParser},
  {"aurastat2",22,0,0x76,&tables->link_12A8},
  {"aurastatcalc2",28,0,0x8C,&SkillCalcParser},
  {"aurastat3",22,0,0x78,&tables->link_12A8},
  {"aurastatcalc3",28,0,0x90,&SkillCalcParser},
  {"aurastat4",22,0,0x7A,&tables->link_12A8},
  {"aurastatcalc4",28,0,0x94,&SkillCalcParser},
  {"aurastat5",22,0,0x7C,&tables->link_12A8},
  {"aurastatcalc5",28,0,0x98,&SkillCalcParser},
  {"aurastat6",22,0,0x7E,&tables->link_12A8},
  {"aurastatcalc6",28,0,0x9C,&SkillCalcParser},
  {"auraevent1",22,0,0xA4,&tables->link_210},
  {"auraeventfunc1",3,0,0xAC,nullptr},
  {"auraevent2",22,0,0xA6,&tables->link_210},
  {"auraeventfunc2",3,0,0xAE,nullptr},
  {"auraevent3",22,0,0xA8,&tables->link_210},
  {"auraevent4",22,0,0xAA,&tables->link_210},
  {"auraeventfunc4",3,0,0xB2,nullptr},
  {"auraeventfunc3",3,0,0xB0,nullptr},
  {"passivestate",22,0,0xB4,&tables->link_2E0},
  {"passiveitype",15,0,0xB6,&tables->link_1360},
  {"passivereqweaponcount",4,0,0xB8,nullptr},
  {"passivestat1",22,0,0xBA,&tables->link_12A8},
  {"passivecalc1",28,0,0xD8,&SkillCalcParser},
  {"passivestat2",22,0,0xBC,&tables->link_12A8},
  {"passivecalc2",28,0,0xDC,&SkillCalcParser},
  {"passivestat3",22,0,0xBE,&tables->link_12A8},
  {"passivecalc3",28,0,0xE0,&SkillCalcParser},
  {"passivestat4",22,0,0xC0,&tables->link_12A8},
  {"passivecalc4",28,0,0xE4,&SkillCalcParser},
  {"passivestat5",22,0,0xC2,&tables->link_12A8},
  {"passivecalc5",28,0,0xE8,&SkillCalcParser},
  {"passivestat6",22,0,0xC4,&tables->link_12A8},
  {"passivecalc6",28,0,0xEC,&SkillCalcParser},
  {"passivestat7",22,0,0xC6,&tables->link_12A8},
  {"passivecalc7",28,0,0xF0,&SkillCalcParser},
  {"passivestat8",22,0,0xC8,&tables->link_12A8},
  {"passivecalc8",28,0,0xF4,&SkillCalcParser},
  {"passivestat9",22,0,0xCA,&tables->link_12A8},
  {"passivecalc9",28,0,0xF8,&SkillCalcParser},
  {"passivestat10",22,0,0xCC,&tables->link_12A8},
  {"passivecalc10",28,0,0xFC,&SkillCalcParser},
  {"passivestat11",22,0,0xCE,&tables->link_12A8},
  {"passivecalc11",28,0,0x100,&SkillCalcParser},
  {"passivestat12",22,0,0xD0,&tables->link_12A8},
  {"passivecalc12",28,0,0x104,&SkillCalcParser},
  {"passivestat13",22,0,0xD2,&tables->link_12A8},
  {"passivecalc13",28,0,0x108,&SkillCalcParser},
  {"passivestat14",22,0,0xD4,&tables->link_12A8},
  {"passivecalc14",28,0,0x10C,&SkillCalcParser},
  {"summon",22,0,0x110,&monLink},
  {"pettype",23,0,0x112,&tables->link_1310},
  {"summode",13,0,0x113,&tables->link_B8},
  {"petmax",28,0,0x114,&SkillCalcParser},
  {"requirespettype",29,44,0x24,nullptr},
  {"sumskill1",22,0,0x118,&tables->link_1200},
  {"sumsk1calc",28,0,0x124,&SkillCalcParser},
  {"sumskill2",22,0,0x11A,&tables->link_1200},
  {"sumsk2calc",28,0,0x128,&SkillCalcParser},
  {"sumskill3",22,0,0x11C,&tables->link_1200},
  {"sumsk3calc",28,0,0x12C,&SkillCalcParser},
  {"sumskill4",22,0,0x11E,&tables->link_1200},
  {"sumsk4calc",28,0,0x130,&SkillCalcParser},
  {"sumskill5",22,0,0x120,&tables->link_1200},
  {"sumsk5calc",28,0,0x134,&SkillCalcParser},
  {"sumumod",28,0,0x138,&SkillCalcParser},
  {"sumoverlay",22,0,0x13C,&tables->link_1258},
  {"cltmissile",22,0,0x13E,&tables->link_1170},
  {"cltmissilea",22,0,0x140,&tables->link_1170},
  {"cltmissileb",22,0,0x142,&tables->link_1170},
  {"cltmissilec",22,0,0x144,&tables->link_1170},
  {"cltmissiled",22,0,0x146,&tables->link_1170},
  {"cltstfunc",3,0,0x148,nullptr},
  {"cltdofunc",3,0,0x14A,nullptr},
  {"cltprgfunc1",3,0,0x14C,nullptr},
  {"cltprgfunc2",3,0,0x14E,nullptr},
  {"cltprgfunc3",3,0,0x150,nullptr},
  {"stsuccessonly",29,12,0x24,nullptr},
  {"stsound",22,0,0x152,&tables->link_530},
  {"stsoundclass",22,0,0x154,&tables->link_530},
  {"stsounddelay",29,13,0x24,nullptr},
  {"weaponsnd",29,14,0x24,nullptr},
  {"dosound",22,0,0x156,&tables->link_530},
  {"dosound a",22,0,0x158,&tables->link_530},
  {"dosound b",22,0,0x15A,&tables->link_530},
  {"tgtsound",22,0,0x160,&tables->link_530},
  {"tgtoverlay",22,0,0x15E,&tables->link_1258},
  {"castoverlay",22,0,0x15C,&tables->link_1258},
  {"cltoverlaya",22,0,0x166,&tables->link_1258},
  {"cltoverlayb",22,0,0x168,&tables->link_1258},
  {"prgsound",22,0,0x164,&tables->link_530},
  {"prgoverlay",22,0,0x162,&tables->link_1258},
  {"cltcalc1",28,0,0x16C,&SkillCalcParser},
  {"cltcalc2",28,0,0x170,&SkillCalcParser},
  {"cltcalc3",28,0,0x174,&SkillCalcParser},
  {"warp",29,38,0x24,nullptr},
  {"anim",13,0,0x30,&tables->link_D8},
  {"seqtrans",13,0,0x32,&tables->link_D8},
  {"monanim",13,0,0x31,&tables->link_B8},
  {"seqnum",4,0,0x33,nullptr},
  {"seqinput",4,0,0x36,nullptr},
  {"range",13,0,0x34,&rangeLink},
  {"weapsel",4,0,0x208,nullptr},
  {"requiresweapon",29,45,0x24,nullptr},
  {"itypea1",15,0,0x38,&tables->link_1360},
  {"itypea2",15,0,0x3A,&tables->link_1360},
  {"itypea3",15,0,0x3C,&tables->link_1360},
  {"etypea1",15,0,0x44,&tables->link_1360},
  {"etypea2",15,0,0x46,&tables->link_1360},
  {"itypeb1",15,0,0x3E,&tables->link_1360},
  {"itypeb2",15,0,0x40,&tables->link_1360},
  {"itypeb3",15,0,0x42,&tables->link_1360},
  {"etypeb1",15,0,0x48,&tables->link_1360},
  {"etypeb2",15,0,0x4A,&tables->link_1360},
  {"maxlvl",3,0,0x184,nullptr},
  {"progressive",29,2,0x24,nullptr},
  {"finishing",29,3,0x24,nullptr},
  {"prgstack",29,7,0x24,nullptr},
  {"InTown",29,8,0x24,nullptr},
  {"ResultFlags",3,0,0x186,nullptr},
  {"HitFlags",8,0,0x188,nullptr},
  {"HitClass",8,0,0x18C,nullptr},
  {"Kick",29,9,0x24,nullptr},
  {"passive",29,4,0x24,nullptr},
  {"aura",29,5,0x24,nullptr},
  {"periodic",29,6,0x24,nullptr},
  {"perdelay",28,0,0x180,&SkillCalcParser},
  {"periodicClearAura",29,46,0x24,nullptr},
  {"scroll",29,36,0x24,nullptr},
  {"ItemEffect",3,0,0x20A,nullptr},
  {"ItemCltEffect",3,0,0x20C,nullptr},
  {"ItemTgtDo",29,29,0x24,nullptr},
  {"ItemUseRestrict",29,33,0x24,nullptr},
  {"ItemCheckStart",29,34,0x24,nullptr},
  {"ItemCltCheckStart",29,35,0x24,nullptr},
  {"ItemTarget",4,0,0x178,nullptr},
  {"ItemCastSound",22,0,0x17A,&tables->link_530},
  {"ItemCastOverlay",22,0,0x17C,&tables->link_1258},
  {"InGame",29,10,0x24,nullptr},
  {"lineofsight",4,0,0x231,nullptr},
  {"attackrank",4,0,0x230,nullptr},
  {"noammo",29,16,0x24,nullptr},
  {"enhanceable",29,17,0x24,nullptr},
  {"durability",29,18,0x24,nullptr},
  {"UseAttackRate",29,19,0x24,nullptr},
  {"SelectProc",4,0,0x35,nullptr},
  {"TargetableOnly",29,20,0x24,nullptr},
  {"SearchEnemyXY",29,21,0x24,nullptr},
  {"SearchEnemyNear",29,22,0x24,nullptr},
  {"SearchOpenXY",29,23,0x24,nullptr},
  {"TargetCorpse",29,24,0x24,nullptr},
  {"TargetPet",29,25,0x24,nullptr},
  {"TargetAlly",29,26,0x24,nullptr},
  {"TargetItem",29,27,0x24,nullptr},
  {"AttackNoMana",29,28,0x24,nullptr},
  {"leftskill",29,30,0x24,nullptr},
  {"rightskill",29,39,0x24,nullptr},
  {"interrupt",29,31,0x24,nullptr},
  {"alwayshit",29,40,0x24,nullptr},
  {"TgtPlaceCheck",29,32,0x24,nullptr},
  {"repeat",29,11,0x24,nullptr},
  {"KeepCursorStateOnKill",29,41,0x24,nullptr},
  {"ContinueCastUnselected",29,42,0x24,nullptr},
  {"ClearSelectedOnHold",29,43,0x24,nullptr},
  {"skpoints",28,0,0x210,&SkillCalcParser},
  {"reqlevel",3,0,0x214,nullptr},
  {"reqstr",3,0,0x216,nullptr},
  {"reqdex",3,0,0x218,nullptr},
  {"reqint",3,0,0x21A,nullptr},
  {"reqvit",3,0,0x21C,nullptr},
  {"reqskill1",22,0,0x21E,&tables->link_1200},
  {"reqskill2",22,0,0x220,&tables->link_1200},
  {"reqskill3",22,0,0x222,&tables->link_1200},
  {"globaldelay",28,0,0x234,&SkillCalcParser},
  {"localdelay",28,0,0x238,&SkillCalcParser},
  {"usemanaondo",29,37,0x24,nullptr},
  {"startmana",3,0,0x224,nullptr},
  {"minmana",3,0,0x226,nullptr},
  {"manashift",3,0,0x228,nullptr},
  {"mana",3,0,0x22A,nullptr},
  {"lvlmana",3,0,0x22C,nullptr},
  {"prgchargestocast",4,0,0x22E,nullptr},
  {"prgchargesconsumed",4,0,0x22F,nullptr},
  {"Param1",2,0,0x1B8,nullptr},
  {"Param2",2,0,0x1BC,nullptr},
  {"Param3",2,0,0x1C0,nullptr},
  {"Param4",2,0,0x1C4,nullptr},
  {"Param5",2,0,0x1C8,nullptr},
  {"Param6",2,0,0x1CC,nullptr},
  {"Param7",2,0,0x1D0,nullptr},
  {"Param8",2,0,0x1D4,nullptr},
  {"Param9",2,0,0x1D8,nullptr},
  {"Param10",2,0,0x1DC,nullptr},
  {"Param11",2,0,0x1E0,nullptr},
  {"Param12",2,0,0x1E4,nullptr},
  {"Param13",2,0,0x1E8,nullptr},
  {"Param14",2,0,0x1EC,nullptr},
  {"Param15",2,0,0x1F0,nullptr},
  {"Param16",2,0,0x1F4,nullptr},
  {"Param17",2,0,0x1F8,nullptr},
  {"Param18",2,0,0x1FC,nullptr},
  {"Param19",2,0,0x200,nullptr},
  {"Param20",2,0,0x204,nullptr},
  {"calc1",28,0,0x190,&SkillCalcParser},
  {"calc2",28,0,0x194,&SkillCalcParser},
  {"calc3",28,0,0x198,&SkillCalcParser},
  {"calc4",28,0,0x19C,&SkillCalcParser},
  {"calc5",28,0,0x1A0,&SkillCalcParser},
  {"calc6",28,0,0x1A4,&SkillCalcParser},
  {"calc7",28,0,0x1A8,&SkillCalcParser},
  {"calc8",28,0,0x1AC,&SkillCalcParser},
  {"calc9",28,0,0x1B0,&SkillCalcParser},
  {"calc10",28,0,0x1B4,&SkillCalcParser},
  {"ToHit",2,0,0x240,nullptr},
  {"LevToHit",2,0,0x244,nullptr},
  {"ToHitCalc",28,0,0x248,&SkillCalcParser},
  {"HitShift",4,0,0x24C,nullptr},
  {"SrcDam",4,0,0x24D,nullptr},
  {"MinDam",2,0,0x250,nullptr},
  {"MinLevDam1",2,0,0x258,nullptr},
  {"MinLevDam2",2,0,0x25C,nullptr},
  {"MinLevDam3",2,0,0x260,nullptr},
  {"MinLevDam4",2,0,0x264,nullptr},
  {"MinLevDam5",2,0,0x268,nullptr},
  {"MaxDam",2,0,0x254,nullptr},
  {"MaxLevDam1",2,0,0x26C,nullptr},
  {"MaxLevDam2",2,0,0x270,nullptr},
  {"MaxLevDam3",2,0,0x274,nullptr},
  {"MaxLevDam4",2,0,0x278,nullptr},
  {"MaxLevDam5",2,0,0x27C,nullptr},
  {"DmgSymPerCalc",28,0,0x280,&SkillCalcParser},
  {"EType",13,0,0x284,&tables->link_78},
  {"EMin",2,0,0x288,nullptr},
  {"EMinLev1",2,0,0x290,nullptr},
  {"EMinLev2",2,0,0x294,nullptr},
  {"EMinLev3",2,0,0x298,nullptr},
  {"EMinLev4",2,0,0x29C,nullptr},
  {"EMinLev5",2,0,0x2A0,nullptr},
  {"EMax",2,0,0x28C,nullptr},
  {"EMaxLev1",2,0,0x2A4,nullptr},
  {"EMaxLev2",2,0,0x2A8,nullptr},
  {"EMaxLev3",2,0,0x2AC,nullptr},
  {"EMaxLev4",2,0,0x2B0,nullptr},
  {"EMaxLev5",2,0,0x2B4,nullptr},
  {"EDmgSymPerCalc",28,0,0x2B8,&SkillCalcParser},
  {"ELen",2,0,0x2BC,nullptr},
  {"ELevLen1",2,0,0x2C0,nullptr},
  {"ELevLen2",2,0,0x2C4,nullptr},
  {"ELevLen3",2,0,0x2C8,nullptr},
  {"ELenSymPerCalc",28,0,0x2CC,&SkillCalcParser},
  {"restrict",4,0,0x2D0,nullptr},
  {"state1",22,0,0x2D2,&tables->link_2E0},
  {"state2",22,0,0x2D4,&tables->link_2E0},
  {"state3",22,0,0x2D6,&tables->link_2E0},
  {"aitype",4,0,0x2D8,nullptr},
  {"aibonus",3,0,0x2DA,nullptr},
  {"cost mult",2,0,0x2DC,nullptr},
  {"cost add",2,0,0x2E0,nullptr},
  {"useServerMissilesOnRemoteClients",4,0,0x2E4,nullptr},
  {"srvstopfunc",3,0,0x2E6,nullptr},
  {"cltstopfunc",3,0,0x2E8,nullptr},
  {"end",0,0,0x0,nullptr},
 };
 D2TxtRowVector monRows,descRows;
 rangeLink=CreateLinker();AddCode(rangeLink,0x656E6F6E);AddCode(rangeLink,0x20683268);AddCode(rangeLink,0x20676E72);AddCode(rangeLink,0x68746F62);AddCode(rangeLink,0x20636F6C);
 D2BinFieldStrc monFields[]={{"Id",17,0,0,&monLink},{"end",0,0,0,nullptr}};
 monLink=CreateLinker();
 {
 D2TxtRowVector rows;D2TxtRowCallback cb(shortCallback,&rows);DATATBLS_CompileTxt(version,"monstats",emptyName,emptyName,monFields,2,&cb);
 D2TxtRowVector result;MoveShorts(&result,&rows);FreeRows(rows);FreeRows(monRows);MoveShorts(&monRows,&result);FreeRows(result);
 }
 D2BinFieldStrc descLinkFields[]={{"skilldesc",17,0,0,&descLink},{"end",0,0,0,nullptr}};
 descLink=CreateLinker();
 {
 D2TxtRowVector rows;D2TxtRowCallback cb(shortCallback,&rows);DATATBLS_CompileTxt(version,"skilldesc",emptyName,emptyName,descLinkFields,2,&cb);
 D2TxtRowVector result;MoveShorts(&result,&rows);FreeRows(rows);FreeRows(descRows);MoveShorts(&descRows,&result);FreeRows(result);
 }
 tables->link_1200=CreateLinker();
 D2TxtRowVector*skills;
 {
 D2TxtRowVector rows;D2TxtRowCallback cb(skillsCallback,&rows);DATATBLS_CompileTxt(version,"skills","skills","skills",skillFields,sizeof(SkillRow),&cb);
 D2TxtRowVector result;MoveSkills(&result,&rows);FreeRows(rows);skills=&tables->skills;if(skills!=&result){FreeRows(*skills);MoveSkills(skills,&result);}FreeRows(result);
 }
 D2_ASSERT(tables->skills.nSize<32767);
 tables->link_11E0=CreateLinker();
 {
 D2TxtRowVector rows;D2TxtRowCallback cb(descCallback,&rows);DATATBLS_CompileTxt(version,"skilldesc","skilldesc","skilldesc",descFields,300,&cb);
 D2TxtRowVector result;MoveDesc(&result,&rows);FreeRows(rows);auto target=&tables->descriptions;if(target!=&result){FreeRows(*target);MoveDesc(target,&result);}FreeRows(result);
 }
 D2_ASSERT(tables->descriptions.nSize<32767);
 DeleteLinker(rangeLink);DeleteLinker(monLink);DeleteLinker(descLink);
 ReadCodes(version,"skillscode",&tables->skillCodes);ReadCodes(version,"skilldesccode",&tables->descCodes);
 auto counts=&tables->classCounts;ResizeInts(counts,8);int passiveCount=0;
 for(auto p=(SkillRow*)skills->pData,end=p+skills->nSize;p!=end;++p){if(static_cast<unsigned char>(p->charClass)<=7)++((int*)counts->pData)[p->charClass];if(p->passive>=0)++passiveCount;}
 tables->maxClassCount=0;
 for(auto p=(int*)counts->pData,end=p+counts->nSize;p!=end;++p){if(*p>tables->maxClassCount)tables->maxClassCount=*p;}
 ResizeShorts(&tables->classSkills,static_cast<Size>(8*tables->maxClassCount));
 memset(counts->pData,0,counts->nSize*4);
 auto passive=&tables->passiveSkills;ReserveShorts(passive,static_cast<Size>(passiveCount));
 for(Size i=0;i<tables->skills.nSize;++i){auto p=&((SkillRow*)skills->pData)[i];if(static_cast<unsigned>(p->charClass)<=7){int index=p->charClass*tables->maxClassCount+((int*)counts->pData)[p->charClass];((unsigned short*)tables->classSkills.pData)[index]=static_cast<unsigned short>(i);++((int*)counts->pData)[p->charClass];}if(p->passive>=0){unsigned short value=static_cast<unsigned short>(i);auto data=(unsigned short*)passive->pData;auto index=static_cast<Size>((reinterpret_cast<long long>(&value)-reinterpret_cast<long long>(data))/2);if(passive->nSize==(static_cast<Size>(passive->nCapacity)&0x7FFFFFFFFFFFFFFFULL))ReserveShorts(passive,(static_cast<Size>(passive->nCapacity)&0x7FFFFFFFFFFFFFFFULL)+1);data=(unsigned short*)passive->pData;if(index<passive->nSize)data[passive->nSize]=data[index];else data[passive->nSize]=value;++passive->nSize;}}
 // Modern benign server/client missile consistency metadata postpass. No executable callbacks invoked.
 for(Size i=0;i<tables->skills.nSize;++i){auto p=&((SkillRow*)skills->pData)[i];if(!p->sameMissiles){if(p->companion==-1&&p->server[0]==p->client[0]&&p->server[1]==p->client[1]&&p->server[2]==p->client[2]&&p->server[3]==p->client[3])p->sameMissiles=1;}else if(p->sameMissiles>1)p->sameMissiles=0;}
 FreeRows(descRows);FreeRows(monRows);
}
